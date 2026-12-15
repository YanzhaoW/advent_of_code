#include <cxxopts.hpp>
#include <magic_enum/magic_enum.hpp>

import std;
import day1;
import day2;
import day3;
import day4;

enum class Day : std::int8_t
{
    day1,
    day2,
    day3,
    day4,
};

using DayApp = std::variant<day1::App, day2::App, day3::App, day4::App>;

namespace
{
    auto select_day(std::string_view day_str) -> std::expected<DayApp, std::string>
    {
        const auto enum_obj_res = magic_enum::enum_cast<Day>(day_str);
        if (not enum_obj_res)
        {
            return std::unexpected{ std::format("Cannot cast to Day enum with the string {:?}", day_str) };
        }
        const auto data_file = std::filesystem::path{ INPUT_DATA_PATH } / std::format("{}.txt", day_str);
        auto app = DayApp{};
        switch (enum_obj_res.value())
        {
            using enum Day;
            case day1:
            {
                app = day1::App{};
                break;
            }
            case day2:
            {
                app = day2::App{};
                break;
            }
            case day3:
            {
                app = day3::App{};
                break;
            }
            case day4:
            {
                app = day4::App{};
                break;
            }
        }
        if (not app.visit([&data_file](auto& app) -> bool { return app.init(data_file.string()); }))
        {
            return std::unexpected{ std::format("Cannot open the input file {}", data_file) };
        }
        return app;
    }

} // namespace

auto main(int argc, char* const* argv) -> int
{
    auto args = cxxopts::Options{ "AdventOfCode", "Solutions to the advent of code." };

    auto day_str = std::string{ "day1" };
    args.add_options()("h,help", "Print usage");
    args.add_options()("day", "Which day to run", cxxopts::value(day_str)->default_value("day1"));
    args.parse_positional({ "day" });

    const auto result = args.parse(argc, argv);

    if (result.contains("help"))
    {
        std::println("{}", args.help());
        return EXIT_SUCCESS;
    }

    if (not result.contains("day"))
    {
        std::println("Argument for the day has to be specified");
        return EXIT_FAILURE;
    }

    const auto res =
        select_day(day_str).transform([](auto app) -> void { app.visit([](auto& day) -> void { day.run(); }); });
    if (not res)
    {
        std::println("error occurred: {}", res.error());
    }
    return EXIT_SUCCESS;
}
