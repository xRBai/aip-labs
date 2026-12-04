#pragma once

namespace NTemperatureConverter
{
enum class ETemperatureConversionType
{
    CelsiusToFahrenheit,
    FahrenheitToCelsius,
    CelsiusToKelvin,
    KelvinToCelsius,
    FahrenheitToKelvin
};

double Convert(double in, ETemperatureConversionType type);
}
