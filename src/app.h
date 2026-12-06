#pragma once

#include <nlohmann/json_fwd.hpp>

#include <string>

namespace calculator
{

struct Task
{
    int firstValue{0};
    int secondValue{0};
    char operation{'\0'};
    int result{0};
    int status{0};
};

class Application
{
  public:
    int run(int argc, char** argv);
    const Task& getCurrentTask() const;

  private:
    static constexpr int kExpectedArgCount = 2;

    static int extractStrictInt(const nlohmann::json& jsonObj,
                                const std::string& key);
    void getTask(int argc, char** argv);
    void parseJsonTask(const std::string& jsonString);
    void makeCalculate();
    void printResult() const;
    static void printHelp();

    Task task_{};
};

} // namespace calculator
