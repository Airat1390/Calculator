#include "app.h"

#include <string>
#include <vector>

#include <gtest/gtest.h>

namespace
{

int runCalculatorWithArgs(const std::vector<std::string>& args)
{
    std::vector<char*> argv;
    argv.reserve(args.size());
    for (const auto& arg : args)
    {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-const-cast)
        argv.push_back(const_cast<char*>(arg.c_str()));
    }

    calculator::Application app;
    return app.run(static_cast<int>(argv.size()), argv.data());
}

} // namespace

TEST(CalculatorSuccessTests, BasicArithmeticOperations)
{
    EXPECT_EQ(
        runCalculatorWithArgs(
            {"calculator",
             R"({"firstValue": 10, "secondValue": 5, "operation": "+"})"}),
        0);
    EXPECT_EQ(
        runCalculatorWithArgs(
            {"calculator",
             R"({"firstValue": 10, "secondValue": 5, "operation": "-"})"}),
        0);
    EXPECT_EQ(
        runCalculatorWithArgs(
            {"calculator",
             R"({"firstValue": 10, "secondValue": 5, "operation": "*"})"}),
        0);
    EXPECT_EQ(
        runCalculatorWithArgs(
            {"calculator",
             R"({"firstValue": 10, "secondValue": 5, "operation": "/"})"}),
        0);
    EXPECT_EQ(
        runCalculatorWithArgs(
            {"calculator",
             R"({"firstValue": 2, "secondValue": 10, "operation": "^"})"}),
        0);
}

TEST(CalculatorSuccessTests, UnaryFactorialAndHelp)
{
    EXPECT_EQ(runCalculatorWithArgs(
                  {"calculator", R"({"firstValue": 5, "operation": "!"})"}),
              0);
    EXPECT_EQ(runCalculatorWithArgs({"calculator", "--help"}), 0);
    EXPECT_EQ(runCalculatorWithArgs({"calculator", "-h"}), 0);
}

TEST(CalculatorErrorTests, MathDomainAndOverflowErrors)
{
    EXPECT_EQ(
        runCalculatorWithArgs(
            {"calculator",
             R"({"firstValue": 10, "secondValue": 0, "operation": "/"})"}),
        1);
    EXPECT_EQ(
        runCalculatorWithArgs(
            {"calculator",
             R"({"firstValue": 2, "secondValue": -3, "operation": "^"})"}),
        1);
    EXPECT_EQ(runCalculatorWithArgs(
                  {"calculator", R"({"firstValue": -5, "operation": "!"})"}),
              1);
    EXPECT_EQ(runCalculatorWithArgs(
                  {"calculator", R"({"firstValue": 13, "operation": "!"})"}),
              1);
    EXPECT_EQ(
        runCalculatorWithArgs(
            {"calculator",
             R"({"firstValue": 2000000000, "secondValue": 2000000000, "operation": "+"})"}),
        1);
}

TEST(CalculatorErrorTests, InvalidJsonAndArguments)
{
    EXPECT_EQ(runCalculatorWithArgs({"calculator"}), 1);
    EXPECT_EQ(runCalculatorWithArgs({"calculator", "{broken_json"}), 1);
    EXPECT_EQ(runCalculatorWithArgs(
                  {"calculator", R"({"firstValue": 5, "operation": "+"})"}),
              1);
    EXPECT_EQ(
        runCalculatorWithArgs(
            {"calculator",
             R"({"firstValue": "abc", "secondValue": 2, "operation": "+"})"}),
        1);
    EXPECT_EQ(runCalculatorWithArgs(
                  {"calculator",
                   R"({"firstValue": 5, "secondValue": 2, "operation": "%"})"}),
              1);
}
