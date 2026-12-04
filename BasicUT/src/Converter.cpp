#include "Converter.h"

#include <stdexcept>

namespace NConverter
{
double Convert(double in, EConversionType type)
{
    if (in < 0)
        throw std::invalid_argument("Length must be non-negative");

    switch (type)
    {
        case EConversionType::MillimeterToMeter: return in / 1000;
        case EConversionType::CentimeterToMeter: return in / 100;
        case EConversionType::DecimeterToMeter: return in / 10;
        case EConversionType::MeterToKilometer: return in / 1000;
        default: throw std::invalid_argument("Invalid length conversion type");
    }
}
}
