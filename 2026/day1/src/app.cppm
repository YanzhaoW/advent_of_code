export module day1_app;

import std;
export import common_app;

export namespace day1
{
    class App : public common::App
    {
      public:
        auto run() -> int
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
            return std::ranges::fold_left(counter_vector | std::views::take(3),
                                          1,
                                          [](int init, const auto& element) -> int
                                          {
                                              const auto& str = element.first;
                                              auto result = int{};
                                              std::from_chars(str.data(), str.data() + str.size(), result);

                                              return result * init;
                                          });
        }

      private:
        friend common::App;
        App() = default;

        std::flat_map<std::string, int> number_counter_map_;
    };
} // namespace day1
