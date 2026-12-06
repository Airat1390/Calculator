#include "app.h"

#include <climits>
#include <string>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

namespace
{

std::string extractResultLine(const std::string& rawOutput)
{
    if (rawOutput.empty())
    {
        return "";
    }

    std::string trimmed = rawOutput;
    if (trimmed.back() == '\n')
    {
        trimmed.pop_back();
    }

    const std::size_t lastNewline = trimmed.rfind('\n');
    if (lastNewline == std::string::npos)
    {
        return trimmed;
    }

    return trimmed.substr(lastNewline + 1);
}

std::pair<int, std::string>
    runCalculatorCaptureOutput(const std::vector<std::string>& args)
{
    std::vector<char*> argv;
    argv.reserve(args.size());
    for (const auto& arg : args)
    {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-const-cast)
        argv.push_back(const_cast<char*>(arg.c_str()));
    }

    testing::internal::CaptureStdout();
    calculator::Application app;
    const int exitCode = app.run(static_cast<int>(argv.size()), argv.data());
    const std::string capturedOutput = testing::internal::GetCapturedStdout();

    return {exitCode, capturedOutput};
}

} // namespace

TEST(CalculatorSuccessTests, BasicArithmeticOperationsAndOutput)
{
    const auto addRes = runCalculatorCaptureOutput(
        {"calculator",
         R"({"firstValue": 10, "secondValue": 5, "operation": "+"})"});
    EXPECT_EQ(addRes.first, 0);
    EXPECT_EQ(extractResultLine(addRes.second), "10 + 5 = 15");

    const auto subRes = runCalculatorCaptureOutput(
        {"calculator",
         R"({"firstValue": 10, "secondValue": 5, "operation": "-"})"});
    EXPECT_EQ(subRes.first, 0);
    EXPECT_EQ(extractResultLine(subRes.second), "10 - 5 = 5");

    const auto mulRes = runCalculatorCaptureOutput(
        {"calculator",
         R"({"firstValue": 10, "secondValue": 5, "operation": "*"})"});
    EXPECT_EQ(mulRes.first, 0);
    EXPECT_EQ(extractResultLine(mulRes.second), "10 * 5 = 50");

    const auto divRes = runCalculatorCaptureOutput(
        {"calculator",
         R"({"firstValue": 10, "secondValue": 5, "operation": "/"})"});
    EXPECT_EQ(divRes.first, 0);
    EXPECT_EQ(extractResultLine(divRes.second), "10 / 5 = 2");

    const auto powRes = runCalculatorCaptureOutput(
        {"calculator",
         R"({"firstValue": 2, "secondValue": 10, "operation": "^"})"});
    EXPECT_EQ(powRes.first, 0);
    EXPECT_EQ(extractResultLine(powRes.second), "2 ^ 10 = 1024");
}

TEST(CalculatorSuccessTests, UnaryFactorialBoundaryValuesAndHelp)
{
    const auto factRes = runCalculatorCaptureOutput(
        {"calculator", R"({"firstValue": 5, "operation": "!"})"});
    EXPECT_EQ(factRes.first, 0);
    EXPECT_EQ(extractResultLine(factRes.second), "5! = 120");

    const auto maxFactRes = runCalculatorCaptureOutput(
        {"calculator", R"({"firstValue": 12, "operation": "!"})"});
    EXPECT_EQ(maxFactRes.first, 0);
    EXPECT_EQ(extractResultLine(maxFactRes.second), "12! = 479001600");

    const std::string maxIntJson = R"({"firstValue": )" +
                                   std::to_string(INT_MAX) +
                                   R"(, "secondValue": 0, "operation": "+"})";
    const auto maxIntRes =
        runCalculatorCaptureOutput({"calculator", maxIntJson});
    EXPECT_EQ(maxIntRes.first, 0);
    EXPECT_EQ(extractResultLine(maxIntRes.second),
              std::to_string(INT_MAX) + " + 0 = " + std::to_string(INT_MAX));

    const std::string minIntJson = R"({"firstValue": )" +
                                   std::to_string(INT_MIN) +
                                   R"(, "secondValue": 0, "operation": "+"})";
    const auto minIntRes =
        runCalculatorCaptureOutput({"calculator", minIntJson});
    EXPECT_EQ(minIntRes.first, 0);
    EXPECT_EQ(extractResultLine(minIntRes.second),
              std::to_string(INT_MIN) + " + 0 = " + std::to_string(INT_MIN));

    const auto helpLongRes =
        runCalculatorCaptureOutput({"calculator", "--help"});
    EXPECT_EQ(helpLongRes.first, 0);
    EXPECT_NE(helpLongRes.second.find("Пример запуска:"), std::string::npos);

    const auto helpShortRes = runCalculatorCaptureOutput({"calculator", "-h"});
    EXPECT_EQ(helpShortRes.first, 0);
    EXPECT_NE(helpShortRes.second.find("Пример запуска:"), std::string::npos);
}

TEST(CalculatorErrorTests, MathDomainAndOverflowErrors)
{
    EXPECT_EQ(runCalculatorCaptureOutput(
                  {"calculator",
                   R"({"firstValue": 10, "secondValue": 0, "operation": "/"})"})
                  .first,
              1);
    EXPECT_EQ(runCalculatorCaptureOutput(
                  {"calculator",
                   R"({"firstValue": 2, "secondValue": -3, "operation": "^"})"})
                  .first,
              1);
    EXPECT_EQ(runCalculatorCaptureOutput(
                  {"calculator", R"({"firstValue": -5, "operation": "!"})"})
                  .first,
              1);
    EXPECT_EQ(runCalculatorCaptureOutput(
                  {"calculator", R"({"firstValue": 13, "operation": "!"})"})
                  .first,
              1);
    EXPECT_EQ(
        runCalculatorCaptureOutput(
            {"calculator",
             R"({"firstValue": 2000000000, "secondValue": 2000000000, "operation": "+"})"})
            .first,
        1);
}

TEST(CalculatorErrorTests, InvalidJsonAndUnsignedOverflowRegression)
{
    EXPECT_EQ(
        runCalculatorCaptureOutput(
            {"calculator",
             R"({"firstValue": 18446744073709551615, "secondValue": 0, "operation": "+"})"})
            .first,
        1);
    EXPECT_EQ(
        runCalculatorCaptureOutput(
            {"calculator",
             R"({"firstValue": 0, "secondValue": 18446744073709551615, "operation": "+"})"})
            .first,
        1);
    EXPECT_EQ(
        runCalculatorCaptureOutput(
            {"calculator",
             R"({"firstValue": -3000000000, "secondValue": 0, "operation": "+"})"})
            .first,
        1);

    EXPECT_EQ(runCalculatorCaptureOutput({"calculator"}).first, 1);
    EXPECT_EQ(runCalculatorCaptureOutput({"calculator", "{broken_json"}).first,
              1);
    EXPECT_EQ(runCalculatorCaptureOutput(
                  {"calculator", R"({"firstValue": 5, "operation": "+"})"})
                  .first,
              1);
    EXPECT_EQ(
        runCalculatorCaptureOutput(
            {"calculator",
             R"({"firstValue": "abc", "secondValue": 2, "operation": "+"})"})
            .first,
        1);
    EXPECT_EQ(runCalculatorCaptureOutput(
                  {"calculator",
                   R"({"firstValue": 5, "secondValue": 2, "operation": "%"})"})
                  .first,
              1);
}
