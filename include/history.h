#pragma once
#include <mutex>
#include <vector>

class HistoryManager
{
    std::vector<std::string> history;
    std::string historyFilePath;
    std::mutex mtx;

public:
    HistoryManager(std::string file);

    int addMessage(std::string body, std::string author);

    int addMessage(std::string body);

    std::string getHistory();

    void clearHistory();
};
