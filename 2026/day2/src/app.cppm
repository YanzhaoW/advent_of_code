export module day2_app;

import std;

export import common_app;

export namespace day2
{
    class App : public common::App
    {
      public:
      private:
        friend common::App;
        App() = default;
    };

} // namespace day2
