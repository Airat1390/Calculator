#include "logger.h"

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include <vector>

namespace calculator
{

struct Logger::Impl
{
  public:
    Impl()
    {
        auto consoleSink =
            std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        auto fileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(
            "calculator.log", false);

        std::vector<spdlog::sink_ptr> sinks{consoleSink, fileSink};
        logger_ = std::make_shared<spdlog::logger>("calculator_logger",
                                                   sinks.begin(), sinks.end());
        logger_->set_level(spdlog::level::info);
        logger_->flush_on(spdlog::level::info);
    }

    spdlog::logger& get()
    {
        return *logger_;
    }

  private:
    std::shared_ptr<spdlog::logger> logger_;
};

Logger::Logger() : impl_(std::make_unique<Impl>())
{}

Logger::~Logger() = default;

Logger& Logger::getInstance()
{
    static Logger instance;
    return instance;
}

void Logger::info(const std::string& message)
{
    impl_->get().info(message);
}

void Logger::warning(const std::string& message)
{
    impl_->get().warn(message);
}

void Logger::error(const std::string& message)
{
    impl_->get().error(message);
}

} // namespace calculator
