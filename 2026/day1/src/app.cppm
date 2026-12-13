export module day1_app;

import std;

export namespace day1
{
    class App
    {
      public:
        static auto create(std::string_view input_filename) -> std::expected<App, std::string>
        {
            auto app = App(input_filename);

            if (not app.is_init_ok())
            {
                return std::unexpected{ std::format("Cannot open the input file {}", input_filename) };
            }

            return app;
        }

        auto run() -> int
        {
            while (read_oneline())
            {
                ++number_counter_map_.try_emplace(line_buffer_, -1).first->second;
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

        auto is_init_ok() -> bool { return input_file_.is_open(); }

      private:
        std::string input_filename_;
        std::ifstream input_file_;
        std::string line_buffer_;
        std::flat_map<std::string, int> number_counter_map_;

        explicit App(std::string_view input_filename)
            : input_filename_{ input_filename }
            , input_file_{ input_filename_ }
        {
        }

        auto read_oneline() -> bool
        {
            std::getline(input_file_, line_buffer_);
            if (not input_file_)
            {
                std::println("reached the end of the line");
                return false;
            }
            return true;
        }
    };
} // namespace day1
