module;

#include <magic_enum/magic_enum.hpp>

export module day4;

import common_app;
import std;

export namespace day4
{

    class Color
    {
      public:
        enum class Type : std::uint8_t
        {
            r,
            o,
            y,
            g,
            b,
            v,
        };

        Color() = default;
        explicit Color(Type value)
            : value_{ value }
            , is_wildcard_{ false }
        {
        }

        auto adapt(Color other) -> Color&
        {
            if (other.is_wildcard_)
            {
                return *this;
            }

            if (is_wildcard_)
            {
                is_wildcard_ = false;
                value_ = other.value_;
            }
            return *this;
        }

        auto operator==(Color other) const -> bool
        {
            if (other.is_wildcard_ or is_wildcard_)
            {
                return true;
            }
            return value_ == other.value_;
        }

        [[nodiscard]] auto value() const -> auto { return value_; }
        [[nodiscard]] auto is_wildcard() const -> bool { return is_wildcard_; }

      private:
        Type value_ = Type::r;
        bool is_wildcard_ = true;
    };

    void print_colors(const auto& colors)
    {
        std::println("{}",
                     colors |
                         std::views::transform(
                             [](auto color) -> std::string_view
                             {
                                 if (color.is_wildcard())
                                 {
                                     return "?";
                                 }
                                 return magic_enum::enum_name(color.value());
                             }) |
                         std::views::join);
    }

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
                const auto res = analyze_line(current_line);
                // std::println("res for {} is {}", current_line, res);
                count += res;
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
            const auto trim_line = trim_trailing(line_str);
            convert_to_colors(trim_line);
            const auto size = buffer_.size();
            if (size <= 1)
            {
                return 1;
            }
            for (const auto n_instruct : std::views::iota(1UZ, size))
            {
                if (can_repeat_with(buffer_, n_instruct))
                {
                    return n_instruct;
                }
            }
            return size;
        }

        auto can_repeat_with(std::vector<Color>& vec, std::size_t n_instruct) -> bool
        {
            const auto size = vec.size();
            const auto mod = size % n_instruct;

            if (mod != 0)
            {
                vec.resize(size + n_instruct - mod, Color{});
            }

            cursor_.clear();
            std::ranges::copy(vec | std::views::chunk(n_instruct) | std::views::take(1) | std::views::join,
                              std::back_inserter(cursor_));
            for (const auto chunk_view : vec | std::views::chunk(n_instruct))
            {
                for (auto [left, right] : std::views::zip(cursor_, chunk_view))
                {
                    if (left != right)
                    {
                        return false;
                    }
                    left.adapt(right);
                }
            }
            return true;
        }

        void convert_to_colors(std::string_view str)
        {
            buffer_.clear();
            std::ranges::copy(str | std::views::transform(
                                        [](auto letter_char) -> Color
                                        {
                                            const auto letter = std::string{ letter_char };
                                            if (letter == "?")
                                            {
                                                return Color{};
                                            }
                                            const auto color = magic_enum::enum_cast<Color::Type>(letter);
                                            if (not color)
                                            {
                                                std::println("Cannot recognize {}", letter);
                                                return Color{};
                                            }
                                            return Color{ color.value() };
                                        }),
                              std::back_inserter(buffer_));
        }

        static auto trim_trailing(std::string_view line_str) -> std::string_view
        {
            const auto r_pos =
                std::ranges::find_if(line_str | std::views::reverse, [](auto letter) -> bool { return letter != '?'; });
            if (r_pos == line_str.rend())
            {
                return "";
            }
            return line_str.subview(0, line_str.rend() - r_pos);
        };
    };

} // namespace day4
