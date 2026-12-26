#pragma once
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <random>
#include <vector>

#include "ScopedTimer.h"
#include "numeric_types.h"

//SFINAE out all non numeric types for this class
template<typename T, typename = numeric_t<T>>
std::vector<T> generate_sample_data(const int sz)
{
	ScopedTimer<std::chrono::milliseconds> st;
	std::vector<T> a(sz);

	constexpr double lower_bound = 0;
	constexpr double upper_bound = 10000;
	std::random_device rd;
	const int n = static_cast<int>(a.size());

	//One engine per thread: a shared engine is a data race, since every draw changes its state.
	#pragma omp parallel
	{
		std::uniform_real_distribution<T> unif(lower_bound, upper_bound);
		std::default_random_engine re;

		#pragma omp critical
		re.seed(rd());

		#pragma omp for
		for (int i = 0; i < n; i++)
		{
			a[i] = unif(re);
		}
	}

	return a;
}

//SFINAE out all non numeric types for this class
template <typename T, typename = numeric_t<T>>
class MinMaxHeap
{
private:
	std::priority_queue<T, std::vector<T>, std::greater<>> min_heap_; //All elements above percentile go here
	std::priority_queue<T> max_heap_; //All elements below percentile go here
	double percentile_ = 0;
public:
	explicit MinMaxHeap(const double percentile) : percentile_(percentile)
	{
	}

	void insert(T val)
	{
		min_heap_.push(val);
		const double total = min_heap_.size() + max_heap_.size();
		const double ratio = max_heap_.size() / total;

		//If ratio is less than percentile we move value out of the min heap
		if (ratio < percentile_)
		{
			const double downgraded = min_heap_.top();
			min_heap_.pop();
			max_heap_.push(downgraded);
		}

		if (min_heap_.empty() || max_heap_.empty())
		{
			return;
		}

		const T min_top = min_heap_.top();
		const T max_top = max_heap_.top();

		if (min_top < max_top)
		{
			min_heap_.pop();
			max_heap_.pop();
			min_heap_.push(max_top);
			max_heap_.push(min_top);
		}
	}

	T get()
	{
		if (!min_heap_.empty())
		{
			return min_heap_.top();
		}

		std::cout << "Min heap is empty\n";
		return std::numeric_limits<T>::quiet_NaN();
	}

	size_t size() const
	{
		return min_heap_.size() + max_heap_.size();
	}

	double min_heap_ratio() const
	{
		return 1.0 * min_heap_.size() / this->size();
	}
};
