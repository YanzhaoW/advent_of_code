import std;

import day2_app;

auto main() -> int
{
    const auto data_dir_path = std::string_view{ INPUT_DATA_PATH };
    const auto data_path = std::filesystem::path{ data_dir_path } / "day2.txt";

    const auto res = common::App::create<day2::App>(data_path.string()).transform([](auto app) -> void { app.run(); });
    if (not res)
    {
        std::println("error occurred: {}", res.error());
    }
    return 0;
    std::println("hello world");
    return 0;
}
