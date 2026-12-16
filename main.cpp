#include <fstream>
#include <iostream>
#include <map>
#include <string>

struct LogResult {
    bool opened = false;
    int successful = 0;
    int failed = 0;
    std::map<std::string, int> failuresByUser;
};

LogResult analyzeLog(const std::string& filename) {
    LogResult totals;
    std::ifstream log(filename);
    if (!log) {
        return totals;
    }
    totals.opened = true;

    std::string user, status;
    while (log >> user >> status) {
        if (status == "OK") {
            ++totals.successful;
        } else if (status == "FAIL") {
            ++totals.failed;
            ++totals.failuresByUser[user];
        }
    }

    return totals;
}

int main() {
    std::string filename;
    std::cout << "Enter the log filename: ";
    std::getline(std::cin, filename);

    LogResult totals = analyzeLog(filename);
    if (!totals.opened) {
        std::cerr << "Could not open: " << filename << '\n';
        return 1;
    }

    std::cout << "Successful logins: " << totals.successful << '\n';
    std::cout << "Failed logins: " << totals.failed << '\n';
    for (const auto& [name, count] : totals.failuresByUser) {
        if (count >= 3) {
            std::cout << "Alert: " << name << " failed " << count << " times\n";
        }
    }

    return 0;
}
