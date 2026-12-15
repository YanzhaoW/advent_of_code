export module common:functions;

import std;

export namespace common
{
    template <typename Key, typename Value, typename BinaryOp>
    auto to_ordered_vector(const std::flat_map<Key, Value>& map, BinaryOp opt) -> std::vector<std::pair<Key, Value>>
    {
        auto vector = map |
                      std::views::transform([](const auto& key_value) -> auto
                                            { return std::pair{ key_value.first, key_value.second }; }) |
                      std::ranges::to<std::vector<std::pair<Key, Value>>>();
        std::ranges::sort(vector, opt);
        return vector;
    }

    auto trim_trailing(std::string_view line_str, char trailing_char) -> std::string_view
    {
        const auto r_pos = std::ranges::find_if(
            line_str | std::views::reverse, [trailing_char](auto letter) -> bool { return letter != trailing_char; });
        if (r_pos == line_str.rend())
        {
            return {};
        }
        return line_str.subview(0, line_str.rend() - r_pos);
    };

    auto trim_leading(std::string_view line_str, char leading_char) -> std::string_view
    {
        const auto pos =
            std::ranges::find_if(line_str, [leading_char](auto letter) -> bool { return letter != leading_char; });
        if (pos == line_str.end())
        {
            return {};
        }
        return line_str.subview(pos - line_str.begin(), line_str.end() - pos);
    }

    const auto EqualTo = [](auto& left, const auto& right) -> bool { return left == right; };

    auto ToUpperFirstChar(std::string_view str) -> std::string
    {
        return std::views::zip_transform([](auto index, auto letter) -> char
                                         { return (index == 0) ? std::toupper(letter) : letter; },
                                         std::views::iota(0UZ),
                                         str) |
               std::ranges::to<std::string>();
    }

} // namespace common
