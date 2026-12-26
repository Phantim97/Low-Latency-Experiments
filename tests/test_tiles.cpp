#include <chrono>
#include <vector>

#include "test.h"
#include "tiles.h"

// The strips are computed once: generating them scans 2^30 bit patterns.
static const std::vector<int>& strips()
{
	static const std::vector<int> s = generate_strips();
	return s;
}

// Ways to fill a width with tiles of 2 and 3: f(n) = f(n - 2) + f(n - 3).
static long long compositions(const int width)
{
	std::vector<long long> f(width + 1, 0);
	f[0] = 1;
	for (int n = 1; n <= width; ++n)
	{
		f[n] = (n >= 2 ? f[n - 2] : 0) + (n >= 3 ? f[n - 3] : 0);
	}
	return f[width];
}

// A second way to count designs: build the wall row by row, keeping how many walls end in each strip.
static long long count_row_by_row(const std::vector<int>& s, const int height)
{
	const int first_bit = 1 << 29;
	std::vector<long long> ends_in(s.size(), 1);
	for (int row = 1; row < height; ++row)
	{
		std::vector<long long> next(s.size(), 0);
		for (std::size_t i = 0; i != s.size(); ++i)
		{
			for (std::size_t j = 0; j != s.size(); ++j)
			{
				if ((s[i] & s[j]) == first_bit) // no shared joint except the left edge
				{
					next[j] += ends_in[i];
				}
			}
		}
		ends_in = next;
	}

	long long total = 0;
	for (const long long n : ends_in)
	{
		total += n;
	}
	return total;
}

TEST(strip_count_matches_compositions_of_30)
{
	CHECK(static_cast<long long>(strips().size()) == compositions(30));
}

TEST(strips_are_sorted_and_unique)
{
	// The OpenMP threads finish in any order, so generate_strips sorts its result.
	for (std::size_t i = 1; i < strips().size(); ++i)
	{
		CHECK(strips()[i - 1] < strips()[i]);
	}
}

TEST(one_row_is_one_design_per_strip)
{
	TileLayout t(1, strips());
	CHECK(t.count() == static_cast<long long>(strips().size()));
}

TEST(memoized_count_matches_row_by_row_count)
{
	for (int height = 2; height <= 7; ++height)
	{
		TileLayout t(height, strips());
		CHECK(t.count() == count_row_by_row(strips(), height));
	}
}

TEST(seven_rows_gives_known_answer)
{
	TileLayout t(7, strips());
	CHECK(t.count() == 12197221792LL);
}

TEST(cache_makes_seven_rows_fast)
{
	// Without the cache this took about 1,800 ms; with it, well under 1 ms.
	TileLayout t(7, strips());
	const auto start = std::chrono::steady_clock::now();
	const long long n = t.count();
	const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count();
	CHECK(n == 12197221792LL);
	CHECK(ms < 200);
}

TEST(second_count_gives_same_answer)
{
	// The cache must not change the answer when it is read back.
	TileLayout t(7, strips());
	CHECK(t.count() == t.count());
}

int main()
{
	return run_all();
}
