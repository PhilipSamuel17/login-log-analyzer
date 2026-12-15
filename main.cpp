#include <fstream>
#include <iostream>
#include <map>
#include <string>

int analyzeLog(const std::string& filename) {
        std::ifstream log(filename);
    if (!log) {
        std::cerr << "Could not open: " << filename << '\n';
        return 1;
    }

    std::string user, result;
    int successes = 0, failures = 0;
    std::map<std::string, int> failuresByUser;

    while (log >> user >> result) {
        if (result == "OK") {
            ++successes;
        } else if (result == "FAIL") {
            ++failures;
            ++failuresByUser[user];
        }
    }

    std::cout << "Successful logins: " << successes << '\n';
    std::cout << "Failed logins: " << failures << '\n';

    for (const auto& [name, count] : failuresByUser) {
        if (count >= 3) {
            std::cout << "Alert: " << name << " failed "
                      << count << " times\n";
        }
    }

    return 0;
}
int main() {
    std::string filename;
    std::cout << "Enter the log filename: ";
    std::getline(std::cin, filename);
    return analyzeLog(filename);
}
