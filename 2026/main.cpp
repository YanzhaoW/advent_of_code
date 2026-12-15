#include <cxxopts.hpp>
#include <magic_enum/magic_enum.hpp>

import std;
import aoc2026;

constexpr auto days_str = std::string_view{ DAYS_STR };

consteval auto get_day_classes()
{
    const auto all_classes = std::meta::members_of(^^aoc2026, std::meta::access_context::current());

    auto day_classes = std::vector<std::meta::info>();

    for (const auto& day_class : all_classes)
    {
        auto class_name = identifier_of(day_class);
        if (class_name.starts_with("Day"))
        {
            day_classes.push_back(day_class);
        }
    }
    return std::define_static_array(day_classes);
}

constexpr auto day_classes = get_day_classes();

using DayApp2 = [:std::meta::substitute(^^std::variant, day_classes):];

namespace
{
    auto select_day2(std::string_view day_str) -> std::expected<DayApp2, std::string>
    {

        auto chosen_class_name = common::ToUpperFirstChar(day_str);
        const auto data_file = std::filesystem::path{ INPUT_DATA_PATH } / std::format("{}.txt", day_str);
        auto app = DayApp2{};
        auto is_name_found = false;
        template for (constexpr auto class_info : day_classes)
        {
            if (chosen_class_name == std::meta::identifier_of(class_info))
            {
                app = typename[:class_info:]{};
                is_name_found = true;
                break;
            }
        }
        if (not is_name_found)
        {
            return std::unexpected{ std::format("No class with name {} found!", day_str) };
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
        select_day2(day_str).transform([](auto app) -> void { app.visit([](auto& day) -> void { day.run(); }); });
    if (not res)
    {
        std::println("error occurred: {}", res.error());
    }
    return EXIT_SUCCESS;
}
