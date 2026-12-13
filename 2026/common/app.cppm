export module common_app;

import std;

export namespace common
{
    class App
    {
      public:
        template <std::derived_from<App> AppType>
        static auto create(std::string_view input_filename) -> std::expected<AppType, std::string>
        {
            auto app = AppType{};

            if (not app.init(input_filename))
            {
                return std::unexpected{ std::format("Cannot open the input file {}", input_filename) };
            }

            return app;
        }

        auto is_init_ok() -> bool { return input_file_.is_open(); }
        auto get_line_buffer() -> const auto& { return line_buffer_; }

      protected:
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

        App() = default;

      private:
        std::string input_filename_;
        std::ifstream input_file_;
        std::string line_buffer_;

        auto init(std::string_view input_filename) -> bool
        {
            input_filename_ = input_filename;
            input_file_.open(input_filename_);
            return input_file_.is_open();
        }
    };

} // namespace common
