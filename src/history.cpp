#include "../include/history.h"

#include <chrono>
#include <format>
#include <fstream>
#include <sstream>

HistoryManager::HistoryManager(std::string file) {
    this->historyFilePath = file;
    std::ifstream historyFile(this->historyFilePath);
    std::string line;

    while (std::getline(historyFile, line)) {
        this->history.push_back(line);
    }
}

bool HistoryManager::addMessage(std::string body, std::string author) {
    std::lock_guard lock(mtx);

    bool appropriate = false;
    for (int i = 0; i < body.length(); ++i) {
        if (body.at(i) == '\n') body.replace(i, 1, " ");
        if (body.at(i) != ' ' && body.at(i) != '\0') appropriate = true;
    }
    if (!appropriate) {
        return false;
    }

    auto curTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    char buffer[9];
    std::strftime(buffer, sizeof(buffer), "%H:%M:%S", std::localtime(&curTime));
    std::string timestamp(buffer);

    std::string line = std::format("[{}] - {} - {}", timestamp, author, body);

    std::ofstream historyFile(this->historyFilePath, std::ios::out | std::ios::app);
    if (!historyFile.is_open()) return false;
    historyFile << line << '\n';
    this->history.push_back(line);
    return true;
}

bool HistoryManager::addMessage(std::string body) {
    std::lock_guard lock(mtx);

    bool appropriate = false;
    for (int i = 0; i < body.length(); ++i) {
        if (body.at(i) != ' ' && body.at(i) != '\0') appropriate = true;
        if (body.at(i) == '\n') body.replace(i, 1, " ");
    }
    if (!appropriate) {
        return false;
    }

    auto curTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    char buffer[9];
    std::strftime(buffer, sizeof(buffer), "%H:%M:%S", std::localtime(&curTime));
    std::string timestamp(buffer);

    std::string line = std::format("[{}] - {}", timestamp, body);

    std::ofstream historyFile(this->historyFilePath, std::ios::out | std::ios::app);
    if (!historyFile.is_open()) return false;
    historyFile << line << '\n';
    this->history.push_back(line);
    return true;
}


std::string HistoryManager::getHistory() {
    std::lock_guard lock(mtx);

    std::stringstream out;
    for (auto message: this->history) {
        out << message << '\n';
    }

    return out.str();
}

void HistoryManager::clearHistory() {
    std::lock_guard lock(mtx);
    this->history.clear();
    std::ofstream historyFile(this->historyFilePath, std::ios::out | std::ios::trunc);
}
