export module day1_app;

import std;
export import common_app;

export namespace day1
{
    class App : public common::App
    {
      public:
        void run()
        {
            while (read_oneline())
            {
                ++number_counter_map_.try_emplace(get_line_buffer(), -1).first->second;
            }

            auto counter_vector = number_counter_map_ |
                                  std::views::transform([](const auto& key_value) -> auto
                                                        { return std::pair{ key_value.first, key_value.second }; }) |
                                  std::ranges::to<std::vector<std::pair<std::string, int>>>();
            std::ranges::sort(counter_vector,
                              [](const auto& left, const auto& right) -> bool { return left.second > right.second; });

            const auto multiply = [](int init, const auto& element) -> int
            {
                const auto& str = element.first;
                auto result = int{};
                std::from_chars(str.data(), str.data() + str.size(), result);

                return result * init;
            };

            const auto part1 = std::ranges::fold_left(counter_vector | std::views::take(3), 1, multiply);
            std::println("part1 answer: {}", part1);

            const auto part2 =
                std::ranges::fold_left(counter_vector | std::views::reverse | std::views::take(3), 1, multiply);
            std::println("part2 answer: {}", part2);
        }

      private:
        friend common::App;
        App() = default;

        std::flat_map<std::string, int> number_counter_map_;
    };
} // namespace day1
