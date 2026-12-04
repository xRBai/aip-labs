#include "Benchmark.h"
#include "Sorting.h"

#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>

namespace NBenchmark
{
std::vector<int> GenerateIntVector(std::size_t size, int minValue, int maxValue)
{
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(minValue, maxValue);
    std::vector<int> values(size);
    for (int& value : values)
        value = distribution(generator);
    return values;
}

std::vector<double> GenerateDoubleVector(std::size_t size, double minValue, double maxValue)
{
    std::mt19937 generator(42);
    std::uniform_real_distribution<double> distribution(minValue, maxValue);
    std::vector<double> values(size);
    for (double& value : values)
        value = distribution(generator);
    return values;
}

std::vector<std::string> GenerateStringVector(std::size_t size, int minLength, int maxLength)
{
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> length(minLength, maxLength);
    std::uniform_int_distribution<int> letter('a', 'z');
    std::vector<std::string> values(size);
    for (std::string& value : values)
    {
        value.resize(length(generator));
        for (char& character : value)
            character = static_cast<char>(letter(generator));
    }
    return values;
}

struct Counts
{
    std::uint64_t comparisons = 0;
    std::uint64_t swaps = 0;
    std::uint64_t moves = 0;
};

// The same algorithms run on this type to count operations outside timing.
struct CountedInt
{
    static inline Counts counts;
    int value;

    explicit CountedInt(int number) : value(number) {}
    CountedInt(const CountedInt&) = default;
    CountedInt& operator=(const CountedInt&) = default;

    CountedInt(CountedInt&& other) noexcept : value(other.value)
    {
        ++counts.moves;
    }

    CountedInt& operator=(CountedInt&& other) noexcept
    {
        value = other.value;
        ++counts.moves;
        return *this;
    }

    friend bool operator<(const CountedInt& left, const CountedInt& right)
    {
        ++counts.comparisons;
        return left.value < right.value;
    }

    friend void swap(CountedInt& left, CountedInt& right) noexcept
    {
        ++counts.swaps;
        std::swap(left.value, right.value);
    }
};

struct Algorithm
{
    const char* name;
    void (*sort)(std::vector<int>&);
    void (*count)(std::vector<CountedInt>&);
};

double Measure(const Algorithm& algorithm, const std::vector<int>& input,
               const std::vector<int>& expected)
{
    std::vector<double> times;
    for (int repeat = 0; repeat < 5; ++repeat)
    {
        auto values = input;
        const auto start = std::chrono::steady_clock::now();
        algorithm.sort(values);
        const auto end = std::chrono::steady_clock::now();

        if (!std::is_sorted(values.begin(), values.end()) || values != expected)
            throw std::runtime_error(std::string(algorithm.name) + " sorted incorrectly");
        times.push_back(std::chrono::duration<double, std::micro>(end - start).count());
    }
    std::sort(times.begin(), times.end());
    return times[times.size() / 2];
}

Counts CountOperations(const Algorithm& algorithm, const std::vector<int>& input)
{
    std::vector<CountedInt> values;
    values.reserve(input.size());
    for (int value : input)
        values.emplace_back(value);

    CountedInt::counts = {};
    algorithm.count(values);
    return CountedInt::counts;
}

void PrintResults(const char* inputName, const std::vector<int>& input)
{
    const Algorithm algorithms[] = {
        {"BubbleSortClassic", BubbleSortClassic<int>, BubbleSortClassic<CountedInt>},
        {"BubbleSortOptimized", BubbleSortOptimized<int>, BubbleSortOptimized<CountedInt>},
        {"InsertionSort", InsertionSort<int>, InsertionSort<CountedInt>},
        {"SelectionSort", SelectionSort<int>, SelectionSort<CountedInt>},
        {"std::sort", StdSort<int>, StdSort<CountedInt>}
    };

    auto expected = input;
    std::sort(expected.begin(), expected.end());
    for (const Algorithm& algorithm : algorithms)
    {
        const double time = Measure(algorithm, input, expected);
        const Counts counts = CountOperations(algorithm, input);
        std::cout << std::left << std::setw(10) << inputName << std::right
                  << std::setw(6) << input.size() << "  "
                  << std::left << std::setw(20) << algorithm.name << std::right
                  << std::fixed << std::setprecision(2) << std::setw(11) << time
                  << std::setw(15) << counts.comparisons
                  << std::setw(13) << counts.swaps << std::setw(12) << counts.moves << '\n';
    }
}

int RunBenchmark()
{
#ifndef NDEBUG
    std::cout << "Build in Release to measure performance.\n";
    return 0;
#else
    std::cout << "Input      Size  Algorithm             Median us    Comparisons"
                 "        Swaps       Moves\n";
    try
    {
        for (std::size_t size : {1000, 2000, 4000, 8000})
        {
            const auto random = GenerateIntVector(size, 0, 1'000'000);
            auto sorted = random;
            std::sort(sorted.begin(), sorted.end());
            auto reversed = sorted;
            std::reverse(reversed.begin(), reversed.end());

            auto almostSorted = sorted;
            std::mt19937 generator(43);
            std::uniform_int_distribution<std::size_t> index(0, size - 1);
            for (std::size_t i = 0; i < size / 100; ++i)
            {
                const auto first = index(generator);
                const auto second = index(generator);
                std::swap(almostSorted[first], almostSorted[second]);
            }

            PrintResults("random", random);
            PrintResults("sorted", sorted);
            PrintResults("reverse", reversed);
            PrintResults("almost", almostSorted);
        }
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
#endif
}
}
