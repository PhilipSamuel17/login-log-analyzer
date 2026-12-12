#include <fstream>
#include <iostream>
#include <map>
#include <string>

int main() {
    std::ifstream log("logins.txt");
    if (!log) {
        std::cerr << "Could not open logins.txt\n";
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
