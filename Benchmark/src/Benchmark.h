#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace NBenchmark
{
std::vector<int> GenerateIntVector(std::size_t size, int minValue, int maxValue);
std::vector<double> GenerateDoubleVector(std::size_t size, double minValue, double maxValue);
std::vector<std::string> GenerateStringVector(std::size_t size, int minLength, int maxLength);

int RunBenchmark();
}
