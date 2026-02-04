#include "utils.h"
#include <fstream>
#include <sstream>
#include <string>

size_t Utils::getCurrentRSSKB()
{
    std::ifstream ifs("/proc/self/status");
    std::string line;
    while (std::getline(ifs, line)) {
        std::istringstream iss(line);
        std::string key, unit;
        size_t value;
        if (!(iss >> key >> value >> unit)) {
            continue; // 这一行格式错误就跳过
        }

        if (key == "VmRSS:") {
            return value;
        }
    }

    return 0;
}