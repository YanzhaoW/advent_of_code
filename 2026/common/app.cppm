export module common:app;

import std;

export namespace common
{
    class App
    {
      public:
        App() = default;
        auto init(std::string_view input_filename) -> bool
        {
            input_filename_ = input_filename;
            input_file_.open(input_filename_);
            return input_file_.is_open();
        }

        auto get_line_buffer() -> const auto& { return line_buffer_; }

      protected:
        auto read_oneline() -> bool
        {
            std::getline(input_file_, line_buffer_);
            if (not input_file_)
            {
                std::println("reached the end of the file");
                return false;
            }
            return true;
        }

      private:
        std::string input_filename_;
        std::ifstream input_file_;
        std::string line_buffer_;
    };

} // namespace common
