import std;
import day1_app;

auto main() -> int
{
    const auto res = common::App::create<day1::App>(INPUT_PATH).transform([](auto app) -> auto { return app.run(); });
    if (res)
    {
        std::println("answer: {}", res.value());
    }
    else
    {
        std::println("error occurred: {}", res.error());
    }
    return 0;
}
