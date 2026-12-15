module;

#include <magic_enum/magic_enum.hpp>

export module aoc2026:day5;

import common;
import std;

enum class Status : std::uint8_t
{
    number,
    division,
    product,
    to_oct,
    transform,
    backspace,
    none,
};

struct Operation
{
    Status status{ Status::none };
    std::uint8_t value{};
    std::uint8_t additional{};
};

auto convert_to_oct(std::uint32_t value) -> std::uint32_t
{
    const auto str = std::format("{:o}", value);
    std::from_chars(str.data(), str.data() + str.size(), value);
    return value;
}

auto transform_with(std::uint32_t value, Operation op) -> std::uint32_t
{
    auto str = std::format("{}", value);
    std::ranges::replace(str, std::format("{}", op.value).front(), std::format("{}", op.additional).front());
    std::from_chars(str.data(), str.data() + str.size(), value);
    return value;
}

auto convert(std::uint32_t value, Operation operation) -> std::uint32_t
{

    switch (operation.status)
    {
        using enum Status;
        case number:
        {
            value = (value * 10) + operation.value;
            break;
        }
        case division:
        {
            value /= operation.value;
            break;
        }
        case product:
        {
            value *= operation.value;
            break;
        }
        case to_oct:
        {
            value = convert_to_oct(value);
            break;
        }
        case transform:
        {
            value = transform_with(value, operation);
            break;
        }
        case backspace:
        {
            value /= 10;
            break;
        }
        case none:
        default:
        {
        }
    }
    return value;
}

auto parse_to_one_op(std::string_view str) -> Operation
{
    auto oprt = Operation{};

    switch (str.size())
    {
        case 1:
        {
            std::from_chars(str.data(), str.data() + str.size(), oprt.value);
            oprt.status = Status::number;
            return oprt;
        }
        case 2:
        {
            std::from_chars(str.data() + 1, str.data() + str.size(), oprt.value);
            oprt.status = str.starts_with('/') ? Status::division : Status::product;
            return oprt;
        }
        case 3:
        {
            oprt.status = Status::to_oct;
            return oprt;
        }
        case 4:
        {
            if (str == "bksp")
            {
                oprt.status = Status::backspace;
                return oprt;
            }
            std::from_chars(str.data(), str.data() + 1, oprt.value);
            std::from_chars(str.data() + 3, str.data() + str.size(), oprt.additional);
            oprt.status = Status::transform;
            return oprt;
        }
        default:
        {
        }
    }
    return oprt;
}

void parse_to_op(std::string_view str, std::vector<Operation>& operations)
{
    operations.clear();

    std::ranges::copy(str | std::views::split(' ') |
                          std::views::transform(
                              [](auto op_str_view) -> Operation
                              {
                                  auto strip_str = common::trim_trailing(
                                      common::trim_leading(std::string_view{ op_str_view }, '['), ']');
                                  return parse_to_one_op(strip_str);
                              }),
                      std::back_inserter(operations));
}

export namespace aoc2026
{
    class Day5 : public common::App
    {
      public:
        Day5() = default;

        void run()
        {
            read_oneline();
            const auto& line_str = get_line_buffer();
            parse_to_op(line_str, operations_);

            // operations_.push_back(Operation{});

            for (const auto& op : operations_)
            {
                std::println(
                    "has: {} with value: {} and {}", magic_enum::enum_name(op.status), op.value, op.additional);
            }

            const auto count = analyze(operations_, 3);
            std::println("part 1 answer: {}", count);
            const auto count2 = analyze_inf(operations_);
            std::println("part 2 answer: {}", count2);
        }

      private:
        std::vector<Operation> operations_;
        std::flat_set<std::uint64_t> record_;
        std::flat_set<std::uint64_t> record_output_buffer_;

        auto analyze(const std::vector<Operation>& ops, std::size_t n_press) -> std::uint32_t
        {
            record_.clear();
            record_.emplace(0);

            for (const auto idx : std::views::iota(0UZ, n_press))
            {
                update(record_, record_output_buffer_, ops);
                record_ = record_output_buffer_;
            }

            return std::ranges::fold_left(record_, 0, std::plus{});
        }

        auto analyze_inf(const std::vector<Operation>& ops) -> std::uint32_t
        {
            record_.clear();
            record_.emplace(0);

            while (true)
            {
                update(record_, record_output_buffer_, ops);
                if (record_ == record_output_buffer_)
                {
                    break;
                }
                record_ = record_output_buffer_;
            }

            return std::ranges::fold_left(record_, 0, std::plus{});
        }

        static void update(const std::flat_set<std::uint64_t>& input_set,
                           std::flat_set<std::uint64_t>& output_set,
                           const std::vector<Operation>& ops)
        {
            output_set.clear();
            output_set = input_set;

            std::ranges::for_each(std::views::cartesian_product(input_set, ops),
                                  [&output_set](const auto& set_op) -> void
                                  {
                                      const auto [set, op] = set_op;
                                      if (auto output = convert(set, op); output < 10000)
                                      {
                                          output_set.emplace(convert(set, op));
                                      }
                                  });
        }
    };
} // namespace aoc2026
