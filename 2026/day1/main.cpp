import std;
import day1_app;

auto main() -> int
{
    const auto res = common::App::create<day1::App>(INPUT_PATH).transform([](auto app) -> void { app.run(); });
    if (not res)
    {
        std::println("error occurred: {}", res.error());
    }
    return 0;
}
