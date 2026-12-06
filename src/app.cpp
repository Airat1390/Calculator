#include "app.h"

#include "logger.h"

#include <libmath.h>

#include <nlohmann/json.hpp>

#include <climits>
#include <cstdint>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

namespace calculator
{

int Application::extractStrictInt(const nlohmann::json& jsonObj,
                                  const std::string& key)
{
    if (!jsonObj.contains(key))
    {
        throw std::invalid_argument("Missing required JSON field: '" + key +
                                    "'");
    }

    const auto& field = jsonObj.at(key);
    if (!field.is_number_integer() || field.is_boolean())
    {
        throw std::invalid_argument("Field '" + key +
                                    "' must be a valid integer");
    }

    if (field.is_number_unsigned())
    {
        const auto unsignedVal = field.get<uint64_t>();
        if (unsignedVal > static_cast<uint64_t>(INT_MAX))
        {
            throw std::out_of_range("Field '" + key +
                                    "' is out of 32-bit int range");
        }
        return static_cast<int>(unsignedVal);
    }

    const auto signedVal = field.get<int64_t>();
    if (signedVal < INT_MIN || signedVal > INT_MAX)
    {
        throw std::out_of_range("Field '" + key +
                                "' is out of 32-bit int range");
    }

    return static_cast<int>(signedVal);
}

int Application::run(int argc, char** argv)
{
    try
    {
        if (argc == kExpectedArgCount)
        {
            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
            const std::string arg{argv[1]};
            if (arg == "-h" || arg == "--help")
            {
                printHelp();
                return 0;
            }
        }

        getTask(argc, argv);
        makeCalculate();
        printResult();
        return 0;
    }
    catch (const std::exception& ex)
    {
        try
        {
            Logger::getInstance().error(ex.what());
        }
        catch (const std::exception& logEx)
        {
            std::cerr << "Logger error: " << logEx.what() << '\n';
        }
        catch (...)
        {
            std::cerr << "Unknown logger error\n";
        }

        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }
}

const Task& Application::getCurrentTask() const
{
    return task_;
}

void Application::printHelp()
{
    std::cout << "Калькулятор (JSON режим). Доступные аргументы:\n"
              << "  '<json_string>' : Строка в формате JSON с параметрами "
                 "вычисления\n"
              << "  -h, --help      : Показать эту справку\n\n"
              << "Пример запуска:\n"
              << "  calculator '{\"firstValue\": 5, \"secondValue\": 2, "
                 "\"operation\": \"+\"}'\n"
              << "  calculator '{\"firstValue\": 5, \"operation\": \"!\"}'\n";
}

void Application::getTask(int argc, char** argv)
{
    if (argc != kExpectedArgCount)
    {
        throw std::invalid_argument(
            "Invalid number of arguments. Use --help for usage info.");
    }

    // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
    const std::string jsonInput{argv[1]};
    parseJsonTask(jsonInput);
}

void Application::parseJsonTask(const std::string& jsonString)
{
    nlohmann::json parsedJson;
    try
    {
        parsedJson = nlohmann::json::parse(jsonString);
    }
    catch (const nlohmann::json::parse_error& e)
    {
        throw std::invalid_argument(std::string("JSON parse error: ") +
                                    e.what());
    }

    if (!parsedJson.is_object())
    {
        throw std::invalid_argument("Input JSON must be an object");
    }

    if (!parsedJson.contains("operation") ||
        !parsedJson.at("operation").is_string())
    {
        throw std::invalid_argument(
            "Missing or invalid 'operation' field in JSON");
    }

    const std::string opStr = parsedJson.at("operation").get<std::string>();
    if (opStr.size() != 1)
    {
        throw std::invalid_argument(
            "Field 'operation' must be a single character");
    }

    task_.operation = opStr[0];
    task_.firstValue = extractStrictInt(parsedJson, "firstValue");

    if (task_.operation != '!')
    {
        task_.secondValue = extractStrictInt(parsedJson, "secondValue");
    }
    else
    {
        task_.secondValue = 0;
    }

    task_.result = 0;
    task_.status = libmath::kSuccess;
}

void Application::makeCalculate()
{
    switch (task_.operation)
    {
        case '+':
            task_.status = libmath::addition(task_.firstValue,
                                             task_.secondValue, task_.result);
            break;
        case '-':
            task_.status = libmath::subtraction(
                task_.firstValue, task_.secondValue, task_.result);
            break;
        case '*':
            task_.status = libmath::multiplication(
                task_.firstValue, task_.secondValue, task_.result);
            break;
        case '/':
            task_.status = libmath::division(task_.firstValue,
                                             task_.secondValue, task_.result);
            break;
        case '^':
            task_.status = libmath::power(task_.firstValue, task_.secondValue,
                                          task_.result);
            break;
        case '!':
            task_.status = libmath::factorial(task_.firstValue, task_.result);
            break;
        default:
            throw std::invalid_argument(std::string("Unknown operation: '") +
                                        task_.operation + "'");
    }

    if (task_.status == libmath::kDivisionByZero)
    {
        throw std::runtime_error("Division by zero!");
    }
    if (task_.status == libmath::kNegativeDegree)
    {
        throw std::invalid_argument("Degree must be non-negative!");
    }
    if (task_.status == libmath::kNegativeFactorial)
    {
        throw std::invalid_argument("Factorial number must be non-negative!");
    }
    if (task_.status == libmath::kOverflow)
    {
        throw std::overflow_error("Integer overflow occurred!");
    }
    if (task_.status != libmath::kSuccess)
    {
        throw std::runtime_error("Unknown math error!");
    }
}

void Application::printResult() const
{
    std::string outputMessage;
    if (task_.operation == '!')
    {
        outputMessage = std::to_string(task_.firstValue) +
                        "! = " + std::to_string(task_.result);
    }
    else
    {
        outputMessage = std::to_string(task_.firstValue) + " " +
                        task_.operation + " " +
                        std::to_string(task_.secondValue) + " = " +
                        std::to_string(task_.result);
    }

    Logger::getInstance().info("Calculation success: " + outputMessage);
    std::cout << outputMessage << '\n';
}

} // namespace calculator
