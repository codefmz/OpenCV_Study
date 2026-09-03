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

void Utils::dumpMatCSV(const cv::Mat &mat, const std::string &filename)
{
    std::ofstream ofs(filename);
    if (!ofs) {
        return;
    }

    for (int i = 0; i < mat.rows; ++i) {
        const uchar *rowPtr = mat.ptr<uchar>(i);
        for (int j =0; j < mat.cols; ++j) {
            ofs << "[";
            for (int c = 0; c < mat.channels(); ++c) {
                ofs << (int)rowPtr[j * mat.channels() + c];
                if (c < mat.channels() - 1) {
                    ofs << ",";
                }
            }
            ofs << "]";
            if (j < mat.cols - 1) {
                ofs << ", ";
            }
        }

        ofs << std::endl;
    }
}
