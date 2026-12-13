export module common_functions;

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
} // namespace common
