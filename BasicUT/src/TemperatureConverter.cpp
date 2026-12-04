#include "TemperatureConverter.h"

#include <stdexcept>

namespace NTemperatureConverter
{
double Convert(double in, ETemperatureConversionType type)
{
    const double celsiusZero = -273.15;
    const double fahrenheitZero = -459.67;

    switch (type)
    {
        case ETemperatureConversionType::CelsiusToFahrenheit:
            if (in >= celsiusZero)
                return in * 9.0 / 5.0 + 32.0;
            break;
        case ETemperatureConversionType::FahrenheitToCelsius:
            if (in >= fahrenheitZero)
                return (in - 32.0) * 5.0 / 9.0;
            break;
        case ETemperatureConversionType::CelsiusToKelvin:
            if (in >= celsiusZero)
                return in - celsiusZero;
            break;
        case ETemperatureConversionType::KelvinToCelsius:
            if (in >= 0.0)
                return in + celsiusZero;
            break;
        case ETemperatureConversionType::FahrenheitToKelvin:
            if (in >= fahrenheitZero)
                return (in - fahrenheitZero) * 5.0 / 9.0;
            break;
        default:
            throw std::invalid_argument("Invalid temperature conversion type");
    }
    throw std::out_of_range("Temperature is below absolute zero");
}
}
