module;

#include <magic_enum/magic_enum.hpp>

export module day4;

import common_app;
import common_functions;
import std;

export namespace day4
{
    class Color
    {
      public:
        Color() = default;
        explicit Color(char value)
            : value_{ value }
        {
        }

        auto operator==(Color other) -> bool
        {
            if (other.value_ == '?')
            {
                return true;
            }
            if (value_ == '?')
            {
                value_ = other.value_;
                return true;
            }
            return value_ == other.value_;
        }

      private:
        char value_ = '?';
    };

    class App : public common::App
    {
      public:
        App() = default;

        void run()
        {
            auto count = 0UZ;
            while (read_oneline())
            {
                const auto& current_line = get_line_buffer();
                whole_line_ += current_line;
                count += analyze_line(current_line);
            }
            std::println("task1: {}", count);
            const auto res = analyze_line(whole_line_);
            std::println("task2: {}", res);
        }

      private:
        std::vector<Color> buffer_;
        std::vector<Color> cursor_;
        std::string whole_line_;

        auto analyze_line(std::string_view line_str) -> std::size_t
        {
            convert_to_colors(line_str);
            const auto size = buffer_.size();
            if (size <= 1)
            {
                return 1;
            }

            return *std::ranges::find_if(std::views::iota(1UZ, size + 1),
                                         [this](auto n_instruct) -> bool
                                         { return can_repeat_with(buffer_, n_instruct); });
        }

        auto can_repeat_with(const std::vector<Color>& vec, std::size_t n_instruct) -> bool
        {
            if (n_instruct == vec.size())
            {
                return true;
            }
            cursor_.clear();
            std::ranges::copy(vec | std::views::take(n_instruct), std::back_inserter(cursor_));

            return std::ranges::all_of(vec | std::views::chunk(n_instruct) |
                                           std::views::transform(
                                               [this](auto chunk_view) -> bool
                                               {
                                                   return std::ranges::all_of(
                                                       std::views::zip_transform(common::EqualTo, cursor_, chunk_view),
                                                       std::identity{});
                                               }),
                                       std::identity{});
        }

        void convert_to_colors(std::string_view str)
        {
            buffer_.clear();
            std::ranges::copy(
                str | std::views::transform([](auto letter_char) -> Color { return Color{ letter_char }; }),
                std::back_inserter(buffer_));
        }
    };

} // namespace day4
