#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>

constexpr std::string_view kTestLogMsg = "Test log message";
constexpr std::string_view kTestLogFilepath = "log.txt";


class LogCommand {
public:
    virtual ~LogCommand() = default;
    virtual void Print(const std::string& message) = 0;
};

class LogToConsole : public LogCommand {
public:
    void Print(const std::string& message) override {
        std::cout << message << "\n";
    }
};

class LogToFile : public LogCommand {
public:
    explicit LogToFile(const std::filesystem::path& filepath) : filepath_(filepath) {}
    void Print(const std::string& message) override {
        std::ofstream file(filepath_, std::ios::app);
        if (file.is_open()) {
            file << message << "\n";
        }
    }
private:
    const std::filesystem::path filepath_;
};

void Print(LogCommand& log_cmd) {
    log_cmd.Print(std::string(kTestLogMsg));
}

int main() {
    auto console_logger = std::make_unique<LogToConsole>();
    auto file_logger = std::make_unique<LogToFile>(std::filesystem::path(kTestLogFilepath));
    Print(*console_logger);
    Print(*file_logger);
	return 0;
}