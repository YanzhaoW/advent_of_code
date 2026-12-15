export module aoc2026:day3;

import std;
import common;

export namespace aoc2026
{
    class Day3 : public common::App
    {
      public:
        Day3() = default;

        void run()
        {
            while (read_oneline())
            {
                const auto& line_str = get_line_buffer();
                n_cols_ = line_str.size();
                ++n_rows_;
                parse_line(line_str);
            }

            const auto n_squares = count_square();
            std::println("Part1 answer: {}", n_squares);
            const auto n_skew_squares = count_skewed_square();
            std::println("Part2 answer: {}", n_squares + n_skew_squares);
        }

      private:
        std::vector<std::uint8_t> map_;
        std::vector<std::uint8_t> buffer_;
        std::size_t n_rows_ = 0;
        std::size_t n_cols_ = 0;

        void parse_line(std::string_view line_str)
        {

            std::ranges::copy(
                line_str | std::views::transform([](auto input_char) -> auto { return (input_char == '#') ? 1 : 0; }),
                std::back_inserter(map_));
        }

        static auto count_square_at_point(std::mdspan<std::uint8_t, std::dims<2>, std::layout_stride> sub_mat) -> int
        {

            auto count = 0;

            for (const auto idx : std::views::iota(1UZ, sub_mat.extent(0)))
            {
                if (sub_mat[0, idx] == 1 and sub_mat[idx, 0] == 1 and sub_mat[idx, idx] == 1)
                {
                    ++count;
                }
            }
            return count;
        }
        static auto count_rotate_square_at_point(std::mdspan<std::uint8_t, std::dims<2>, std::layout_stride> sub_mat,
                                                 std::size_t point_col_id) -> int
        {
            const auto n_col = sub_mat.extent(1);
            const auto n_row = sub_mat.extent(0);

            auto count = 0;

            // std::println("n_col: {}, col_id:{}", n_col, point_col_id);
            for (const auto [left_dist, right_dist] : std::views::cartesian_product(
                     std::views::iota(1UZ, point_col_id + 1), std::views::iota(1UZ, n_col - point_col_id)))
            {
                if (right_dist + left_dist >= n_col)
                {
                    continue;
                }
                if (sub_mat[right_dist, point_col_id - left_dist] == 1 and
                    sub_mat[left_dist, point_col_id + right_dist] == 1 and
                    sub_mat[right_dist + left_dist, point_col_id + right_dist - left_dist] == 1)
                {
                    ++count;
                }
            }
            // std::println("--------------- {}", count);
            return count;
        }

        auto count_skewed_square() -> std::size_t
        {
            const auto md_view = std::mdspan{ map_.data(), n_rows_, n_cols_ };

            std::println("mat row: {}, mat col: {}", md_view.extent(0), md_view.extent(1));
            auto count = 0;
            for (const auto [row_idx, col_idx] : std::views::cartesian_product(
                     std::views::iota(0UZ, md_view.extent(0) - 2), std::views::iota(0UZ, md_view.extent(1))))
            {
                if (md_view[row_idx, col_idx] == 1)
                {
                    const auto row_bottom = md_view.extent(0) - 1 - row_idx;
                    const auto col_begin = (col_idx > row_bottom) ? col_idx - row_bottom : 0;
                    const auto col_end = std::min(col_idx + row_bottom, md_view.extent(1));
                    // std::println("================ {}, {}", row_idx, col_idx);
                    count += count_rotate_square_at_point(
                        std::submdspan(md_view,
                                       std::range_slice{ .first = row_idx, .last = md_view.extent(0), .stride = 1 },
                                       std::range_slice{ .first = col_begin, .last = col_end, .stride = 1 }),
                        col_idx - col_begin);
                }
            }

            return count;
        }

        auto count_square() -> std::size_t
        {
            const auto md_view = std::mdspan{ map_.data(), n_rows_, n_cols_ };

            auto count = 0;

            for (const auto [row_idx, col_idx] : std::views::cartesian_product(
                     std::views::iota(0UZ, md_view.extent(0)), std::views::iota(0UZ, md_view.extent(1))))
            {
                if (md_view[row_idx, col_idx] == 1)
                {
                    const auto extent = std::min(md_view.extent(0) - row_idx, md_view.extent(1) - col_idx);
                    count += count_square_at_point(
                        std::submdspan(md_view,
                                       std::extent_slice{ .offset = row_idx, .extent = extent, .stride = 1 },
                                       std::extent_slice{ .offset = col_idx, .extent = extent, .stride = 1 }));
                }
            }

            return count;
        }
    };
}; // namespace aoc
