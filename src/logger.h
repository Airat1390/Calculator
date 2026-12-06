#pragma once

#include <memory>
#include <string>

namespace calculator
{

class Logger
{
  public:
    static Logger& getInstance();

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;

    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);

  private:
    Logger();
    ~Logger();

    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace calculator
