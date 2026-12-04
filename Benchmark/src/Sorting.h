#pragma once

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace NBenchmark
{
template<class T>
void BubbleSortClassic(std::vector<T>& values)
{
    const std::size_t size = values.size();
    if (size < 2)
        return;

    using std::swap;
    for (std::size_t i = 0; i < size - 1; ++i)
    {
        for (std::size_t j = 0; j < size - 1; ++j)
        {
            if (values[j + 1] < values[j])
                swap(values[j], values[j + 1]);
        }
    }
}

template<class T>
void BubbleSortOptimized(std::vector<T>& values)
{
    using std::swap;
    for (std::size_t end = values.size(); end > 1; --end)
    {
        bool swapped = false;
        for (std::size_t j = 1; j < end; ++j)
        {
            if (values[j] < values[j - 1])
            {
                swap(values[j], values[j - 1]);
                swapped = true;
            }
        }
        if (!swapped)
            break;
    }
}

template<class T>
void InsertionSort(std::vector<T>& values)
{
    using std::swap;
    for (std::size_t i = 1; i < values.size(); ++i)
    {
        std::size_t j = i;
        while (j > 0 && values[j] < values[j - 1])
        {
            swap(values[j], values[j - 1]);
            --j;
        }
    }
}

template<class T>
void SelectionSort(std::vector<T>& values)
{
    using std::swap;
    for (std::size_t i = 0; i < values.size(); ++i)
    {
        std::size_t minIndex = i;
        for (std::size_t j = i + 1; j < values.size(); ++j)
        {
            if (values[j] < values[minIndex])
                minIndex = j;
        }
        if (minIndex != i)
            swap(values[i], values[minIndex]);
    }
}

template<class T>
void StdSort(std::vector<T>& values)
{
    std::sort(values.begin(), values.end());
}
}
