#include "Logger.hpp"

#include <ctime>
#include <fstream>
#include <iostream>

// Varsayılan log dosyası adı
std::string Logger::logFilePath = "sis.log";

void Logger::setLogFile(const std::string& path) {
    if (!path.empty()) {
        logFilePath = path;
    }
}

std::string Logger::getCurrentTime() {
    // Sistem saatini alıp okunabilir metne çeviriyoruz
    std::time_t now = std::time(nullptr);
    std::tm localTime{};
    localtime_r(&now, &localTime); // Linux için güvenli yerel saat fonksiyonu

    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &localTime);
    return std::string(buffer);
}

void Logger::writeLog(const std::string& level, const std::string& message, bool printToStderr) {
    std::string line = "[" + getCurrentTime() + "] [" + level + "] " + message;

    // Log dosyasını sona ekleme (append) modunda açıp satırı yazıyoruz
    std::ofstream file(logFilePath, std::ios::app);
    if (file.is_open()) {
        file << line << "\n";
    }

    // Uyarı ve hata mesajlarını kullanıcının hemen görebilmesi için hata akışına (stderr) da yazıyoruz
    if (printToStderr) {
        std::cerr << line << "\n";
    }
}

void Logger::info(const std::string& message) {
    writeLog("INFO", message, false);
}

void Logger::warning(const std::string& message) {
    writeLog("WARNING", message, true);
}

void Logger::error(const std::string& message) {
    writeLog("ERROR", message, true);
}
