export module day2_app;

import std;

import common_functions;

export import common_app;

const auto color_to_int_map = std::flat_map<char, std::uint8_t>{
    { 'r', 0 }, { 'o', 1 }, { 'y', 2 }, { 'g', 3 }, { 'b', 4 }, { 'v', 5 },
};
const auto modulus = static_cast<std::uint8_t>(color_to_int_map.size());

export namespace day2
{
    class App : public common::App
    {
      public:
        void run()
        {
            read_oneline();
            const auto& line_str = get_line_buffer();
            parse_programs(line_str);

            run_task1();
            run_task2();
        }

      private:
        friend common::App;
        App() = default;

        std::vector<std::uint8_t> program_;

        void parse_programs(const std::string& str)
        {
            const auto size = str.size();
            program_.clear();
            program_.reserve(size);

            std::ranges::copy(
                str | std::views::transform([](char color) -> std::uint8_t { return color_to_int_map.at(color); }),
                std::back_inserter(program_));
        }

        static auto use_programs(const std::vector<std::uint8_t>& program) -> std::uint32_t
        {
            auto current_pos = std::uint32_t{ 0 };
            for (const auto num : program)
            {
                const auto index = current_pos % modulus;
                const auto step = (num > index) ? num - index : num + modulus - index;

                current_pos += step;
            }
            return current_pos;
        }

        void run_task1() { std::println("Part 1 answer: {}", use_programs(program_)); }

        void run_task2()
        {
            auto new_program = program_;

            std::ranges::sort(new_program,
                              [](auto left, auto right) -> bool
                              {
                                  left = (left == 0) ? left + modulus : left;
                                  right = (right == 0) ? right + modulus : right;
                                  return left > right;
                              });
            std::println("Part 2 answer: {}", use_programs(new_program));
        }
    };

} // namespace day2
