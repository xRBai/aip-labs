#include "Converter.h"
#include "TemperatureConverter.h"

#include <cmath>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <vector>

using Length = NConverter::EConversionType;
using Temperature = NTemperatureConverter::ETemperatureConversionType;

bool Equal(double actual, double expected)
{
    return std::abs(actual - expected) < 1e-9;
}

// An expected exception is a successful test.
template<class Exception>
bool Throws(const std::function<void()>& action)
{
    try
    {
        action();
    }
    catch (const Exception&)
    {
        return true;
    }
    return false;
}

struct Test
{
    const char* name;
    std::function<bool()> run;
};

class CFixture
{
public:
    int Run(const std::vector<Test>& tests) const
    {
        int passed = 0;
        int failed = 0;
        for (const Test& test : tests)
        {
            try
            {
                if (test.run())
                {
                    std::cout << "[PASS] " << test.name << '\n';
                    ++passed;
                    continue;
                }
                std::cout << "[FAIL] " << test.name << '\n';
            }
            catch (const std::exception& error)
            {
                std::cout << "[FAIL] " << test.name << ": " << error.what() << '\n';
            }
            ++failed;
        }
        std::cout << "Results: " << passed << " passed, " << failed << " failed\n";
        return failed == 0 ? 0 : 1;
    }
};

int main()
{
    const std::vector<Test> tests = {
        {"1000 mm and zero", [] {
            return Equal(NConverter::Convert(1000, Length::MillimeterToMeter), 1)
                && Equal(NConverter::Convert(0, Length::MillimeterToMeter), 0);
        }},
        {"250 cm and zero", [] {
            return Equal(NConverter::Convert(250, Length::CentimeterToMeter), 2.5)
                && Equal(NConverter::Convert(0, Length::CentimeterToMeter), 0);
        }},
        {"15 dm and zero", [] {
            return Equal(NConverter::Convert(15, Length::DecimeterToMeter), 1.5)
                && Equal(NConverter::Convert(0, Length::DecimeterToMeter), 0);
        }},
        {"2400 m and zero", [] {
            return Equal(NConverter::Convert(2400, Length::MeterToKilometer), 2.4)
                && Equal(NConverter::Convert(0, Length::MeterToKilometer), 0);
        }},
        {"Negative length", [] {
            return Throws<std::invalid_argument>([] { NConverter::Convert(-1, Length::MillimeterToMeter); });
        }},
        {"Unsupported length conversion", [] {
            return Throws<std::invalid_argument>([] { NConverter::Convert(12, Length::UnsupportedConversion); });
        }},
        {"0 C equals 32 F", [] {
            return Equal(NTemperatureConverter::Convert(0, Temperature::CelsiusToFahrenheit), 32);
        }},
        {"100 C equals 212 F", [] {
            return Equal(NTemperatureConverter::Convert(100, Temperature::CelsiusToFahrenheit), 212);
        }},
        {"-40 C equals -40 F", [] {
            return Equal(NTemperatureConverter::Convert(-40, Temperature::CelsiusToFahrenheit), -40);
        }},
        {"68 F equals 20 C", [] {
            return Equal(NTemperatureConverter::Convert(68, Temperature::FahrenheitToCelsius), 20);
        }},
        {"25 C equals 298.15 K", [] {
            return Equal(NTemperatureConverter::Convert(25, Temperature::CelsiusToKelvin), 298.15);
        }},
        {"300 K equals 26.85 C", [] {
            return Equal(NTemperatureConverter::Convert(300, Temperature::KelvinToCelsius), 26.85);
        }},
        {"32 F equals 273.15 K", [] {
            return Equal(NTemperatureConverter::Convert(32, Temperature::FahrenheitToKelvin), 273.15);
        }},
        {"Absolute zero in Celsius", [] {
            return Equal(NTemperatureConverter::Convert(-273.15, Temperature::CelsiusToKelvin), 0)
                && Equal(NTemperatureConverter::Convert(-273.15, Temperature::CelsiusToFahrenheit), -459.67);
        }},
        {"Absolute zero in Fahrenheit", [] {
            return Equal(NTemperatureConverter::Convert(-459.67, Temperature::FahrenheitToKelvin), 0)
                && Equal(NTemperatureConverter::Convert(-459.67, Temperature::FahrenheitToCelsius), -273.15);
        }},
        {"Absolute zero in Kelvin", [] {
            return Equal(NTemperatureConverter::Convert(0, Temperature::KelvinToCelsius), -273.15);
        }},
        {"Below absolute zero in Celsius", [] {
            return Throws<std::out_of_range>([] {
                NTemperatureConverter::Convert(-273.16, Temperature::CelsiusToKelvin);
            }) && Throws<std::out_of_range>([] {
                NTemperatureConverter::Convert(-273.16, Temperature::CelsiusToFahrenheit);
            });
        }},
        {"Below absolute zero in Fahrenheit", [] {
            return Throws<std::out_of_range>([] {
                NTemperatureConverter::Convert(-459.68, Temperature::FahrenheitToCelsius);
            }) && Throws<std::out_of_range>([] {
                NTemperatureConverter::Convert(-459.68, Temperature::FahrenheitToKelvin);
            });
        }},
        {"Below absolute zero in Kelvin", [] {
            return Throws<std::out_of_range>([] {
                NTemperatureConverter::Convert(-0.01, Temperature::KelvinToCelsius);
            });
        }},
        {"Celsius to Fahrenheit and back", [] {
            const double celsius = -12.34;
            const double fahrenheit = NTemperatureConverter::Convert(celsius, Temperature::CelsiusToFahrenheit);
            return Equal(NTemperatureConverter::Convert(fahrenheit, Temperature::FahrenheitToCelsius), celsius);
        }}
    };

    return CFixture{}.Run(tests);
}
