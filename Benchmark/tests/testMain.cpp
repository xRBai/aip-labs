#include "Benchmark.h"
#include "Sorting.h"
#include "Timer.h"

#include <iostream>

using namespace NBenchmark;

template<class T>
bool CheckSorted(const char* name, const std::vector<T>& input, bool showTime = false)
{
    const char* names[] = {
        "BubbleSortClassic", "BubbleSortOptimized", "InsertionSort", "SelectionSort", "std::sort"
    };
    void (*sorts[])(std::vector<T>&) = {
        BubbleSortClassic<T>, BubbleSortOptimized<T>, InsertionSort<T>, SelectionSort<T>, StdSort<T>
    };

    bool passed = true;
    auto expected = input;
    std::sort(expected.begin(), expected.end());
    for (std::size_t i = 0; i < 5; ++i)
    {
        auto values = input;
        if (showTime)
        {
            CTimer timer(names[i]);
            sorts[i](values);
        }
        else
        {
            sorts[i](values);
        }
        if (!std::is_sorted(values.begin(), values.end()) || values != expected)
        {
            std::cout << "[FAIL] " << name << ": " << names[i] << '\n';
            passed = false;
        }
    }
    if (passed)
        std::cout << "[PASS] " << name << '\n';
    return passed;
}

int main()
{
    int failed = 0;
    failed += !CheckSorted("Empty vector", std::vector<int>{});
    failed += !CheckSorted("One element", std::vector<int>{42});
    failed += !CheckSorted("Two elements", std::vector<int>{2, 1});
    failed += !CheckSorted("Equal elements", std::vector<int>{7, 7, 7, 7});
    failed += !CheckSorted("Random int", GenerateIntVector(1000, 0, 1000));
    failed += !CheckSorted("Random double", GenerateDoubleVector(1000, -50, 50));
    failed += !CheckSorted("Random strings", GenerateStringVector(1000, 1, 10));
    std::cout << "Results: " << 7 - failed << " passed, " << failed << " failed\n";

#ifdef NDEBUG
    if (failed == 0)
    {
        std::cout << "\nExample with CTimer (one run, int, n=1000):\n";
        if (!CheckSorted("Timed int", GenerateIntVector(1000, 0, 1000), true))
            return 1;
    }
#endif
    return failed == 0 ? 0 : 1;
}
