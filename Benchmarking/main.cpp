#include <fstream>
#include <memory>
#include <array>
#include <random>
#include <omp.h>

#include <benchmark/benchmark.h>

static void BM_generate_sample_data(benchmark::State& state)
{
	//	ScopedTimer<std::chrono::milliseconds> st;
	for (benchmark::State::StateIterator::Value _ : state)
	{
		const int sz = static_cast<int>(state.range(0));
		std::vector<double> a(sz);

		constexpr double lower_bound = 0;
		constexpr double upper_bound = 10000;
		std::uniform_real_distribution<double> unif(lower_bound, upper_bound);
		std::default_random_engine re;

		for (int i = 0; i < sz; i++)
		{
			a[i] = unif(re);
		}
	}
}

static void BM_generate_sample_data_parallel(benchmark::State& state)
{
	for (benchmark::State::StateIterator::Value _ : state)
	{
		omp_set_num_threads(8);
		const int sz = static_cast<int>(state.range(0));
		std::vector<double> a(sz);

		constexpr double lower_bound = 0;
		constexpr double upper_bound = 10000;

		#pragma omp parallel
		{
			std::uniform_real_distribution<double> unif(lower_bound, upper_bound);
			std::default_random_engine re(omp_get_thread_num() + 1); //one per thread, each with its own numbers

			#pragma omp for
			for (int i = 0; i < sz; i++)
			{
				a[i] = unif(re);
			}
		}
	}
}

BENCHMARK(BM_generate_sample_data)->Arg(128000000)->Unit(benchmark::kMicrosecond);
BENCHMARK(BM_generate_sample_data_parallel)->Arg(128000000)->Unit(benchmark::kMicrosecond);

BENCHMARK_MAIN();