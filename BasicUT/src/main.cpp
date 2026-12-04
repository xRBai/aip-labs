#include "Converter.h"
#include "TemperatureConverter.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[])
{
    const char* lengthNames[] = {
        "MillimeterToMeter", "CentimeterToMeter", "DecimeterToMeter", "MeterToKilometer"
    };
    const char* temperatureNames[] = {
        "CelsiusToFahrenheit", "FahrenheitToCelsius", "CelsiusToKelvin",
        "KelvinToCelsius", "FahrenheitToKelvin"
    };

    if (argc == 1 || (argc == 2 && std::string(argv[1]) == "--help"))
    {
        std::cout << "Usage: BasicUT --in <number> --ct <type> [--mode length|temperature]\n"
                  << "Length types: 0=mm to m, 1=cm to m, 2=dm to m, 3=m to km\n"
                  << "Temperature types: 0=C to F, 1=F to C, 2=C to K, 3=K to C, 4=F to K\n";
        return argc == 1 ? 1 : 0;
    }

    double input = 0;
    int type = -1;
    bool hasInput = false;
    std::string mode = "length";
    try
    {
        for (int i = 1; i < argc; i += 2)
        {
            const std::string option = argv[i];
            if (i + 1 == argc)
                throw std::invalid_argument("Missing value for " + option);

            const std::string value = argv[i + 1];
            std::size_t parsed = 0;
            if (option == "--in")
            {
                input = std::stod(value, &parsed);
                if (parsed != value.size() || !std::isfinite(input))
                    throw std::invalid_argument("Invalid input number");
                hasInput = true;
            }
            else if (option == "--ct")
            {
                type = std::stoi(value, &parsed);
                if (parsed != value.size())
                    throw std::invalid_argument("Invalid conversion type");
            }
            else if (option == "--mode")
            {
                mode = value;
            }
            else
            {
                throw std::invalid_argument("Unknown option " + option);
            }
        }

        if (!hasInput)
            throw std::invalid_argument("Specify --in");
        if (mode != "length" && mode != "temperature")
            throw std::invalid_argument("Mode must be length or temperature");

        const bool useTemperature = mode == "temperature";
        if (type < 0 || type > (useTemperature ? 4 : 3))
            throw std::invalid_argument("Use --help to see the available conversion types");

        double result;
        const char* name;
        if (useTemperature)
        {
            result = NTemperatureConverter::Convert(
                input, static_cast<NTemperatureConverter::ETemperatureConversionType>(type));
            name = temperatureNames[type];
        }
        else
        {
            result = NConverter::Convert(input, static_cast<NConverter::EConversionType>(type));
            name = lengthNames[type];
        }
        std::cout << std::setprecision(12) << input << ' ' << name << " equals " << result << '\n';
    }
    catch (const std::exception& error)
    {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
