#include <algorithm>
#include <cmath>
#include <random>
#include <vector>

#include "percentile.h"
#include "test.h"

// The heap splits the data at the percentile: get() is the smallest value in the upper part.
static void check_against_sort(const std::vector<double>& data, const double percentile)
{
	MinMaxHeap<double> heap(percentile);
	for (const double x : data)
	{
		heap.insert(x);
	}

	std::vector<double> sorted = data;
	std::sort(sorted.begin(), sorted.end());

	const std::size_t n = data.size();
	const std::size_t upper = static_cast<std::size_t>(std::llround(heap.min_heap_ratio() * n));
	const std::size_t lower = n - upper;

	CHECK(heap.size() == n);
	CHECK(upper >= 1);
	CHECK(heap.get() == sorted[lower]);
	// The split sits at the percentile, give or take one element.
	CHECK(std::abs(static_cast<double>(lower) - percentile * n) <= 1.0);
}

TEST(matches_sort_on_random_data)
{
	std::mt19937 rng(42);
	std::uniform_real_distribution<double> unif(0, 1000);
	for (const int n : {20, 101, 1000, 10007})
	{
		std::vector<double> v(n);
		for (double& x : v)
		{
			x = unif(rng);
		}
		for (const double p : {0.5, 0.9, 0.95})
		{
			check_against_sort(v, p);
		}
	}
}

TEST(matches_sort_on_sorted_and_reversed_data)
{
	std::vector<double> v(1000);
	for (int i = 0; i < 1000; ++i)
	{
		v[i] = i;
	}
	check_against_sort(v, 0.95);
	std::reverse(v.begin(), v.end());
	check_against_sort(v, 0.95);
}

TEST(matches_sort_with_repeated_values)
{
	std::vector<double> v;
	for (int i = 0; i < 500; ++i)
	{
		v.push_back(i % 7);
	}
	check_against_sort(v, 0.95);
}

TEST(sample_data_is_in_range)
{
	const std::vector<double> v = generate_sample_data<double>(100000);
	CHECK(v.size() == 100000);
	for (const double x : v)
	{
		CHECK(x >= 0 && x < 10000);
	}
}

TEST(sample_data_is_not_repeated_across_threads)
{
	// Each thread has its own engine and seed, so no two values should repeat.
	std::vector<double> v = generate_sample_data<double>(100000);
	std::sort(v.begin(), v.end());
	CHECK(std::adjacent_find(v.begin(), v.end()) == v.end());
}

int main()
{
	return run_all();
}
