#include <iostream>
#include <string>
#include <vector>

#include "ScopedTimer.h"
#include "percentile.h"

//Function to simulate insertion time one by one and then finding desired value
template <typename T>
static void add_and_find(MinMaxHeap<T>& heap, std::vector<T>& data)
{
	ScopedTimer<std::chrono::milliseconds> st;

	for (int i = 0; i < data.size(); i++)
	{
		heap.insert(data[i]);
	}

	std::cout << heap.get() << '\n';
}

template <typename T>
static void heap_populate_and_find(MinMaxHeap<T>& h)
{
	ScopedTimer<std::chrono::milliseconds> st;
	size_t i = 0;
	double n;

	while (std::cin >> n)
	{
		i++;
		h.insert(n);

		if (i % 2000000 == 0)
		{
			std::cout << "Smallest number > 95% of set [" << i <<"]: " << h.get() << '\n';
		}
	}

	std::cout << "Smallest number > 95% of set [final]: " << h.get() << '\n';
}

int main(const int argc, char* argv[])
{
	if (argc == 2) //stdin version
	{
		const double d = std::stod(argv[1]);
		MinMaxHeap<double> heap(d / 100);
		std::cout << "Inserting into list...\n";
		heap_populate_and_find(heap);
		std::cout << "Min-Heap ratio to total size (Shown to validate that correct percentile was obtained): " << heap.min_heap_ratio() << '\n'; //Shows percentage stored in min heap
	}
	else //Vector of uniform random values
	{
		MinMaxHeap<double> heap(95 / 100.0);
		std::cout << "Generating dataset...\n";
		std::vector<double> v = generate_sample_data<double>(128000000);
		std::cout << "Finding smallest value larger than 95% of set...\n";
		add_and_find(heap, v);
		std::cout << "Total Size: " << heap.size() <<'\n';
		std::cout << "Smallest number > 95% of set: " << heap.get() << '\n';
		std::cout << "Min-Heap ratio to total size (Shown to validate that correct percentile was obtained): " << heap.min_heap_ratio() << '\n'; //Shows percentage stored in min heap
	}

	return 0;
}