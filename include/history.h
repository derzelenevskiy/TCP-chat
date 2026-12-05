#pragma once
#include <mutex>
#include <vector>
#include <string>

class HistoryManager
{
    std::vector<std::string> history;
    std::string historyFilePath;
    std::mutex mtx;

public:
    HistoryManager(std::string file);

    bool addMessage(std::string body, std::string author);

    bool addMessage(std::string body);

    std::string getHistory();

    void clearHistory();
};
