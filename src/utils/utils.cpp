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
        for (int j = 0; j < mat.cols; ++j) {
            if (mat.channels() == 1) {
                ofs << "[" << (int)mat.at<uchar>(i,j) << "], ";
            } else {
                const cv::Vec3b& pix = mat.at<cv::Vec3b>(i, j);
                ofs << "[" << (int)pix[0] << "," << (int)pix[1] << "," << (int)pix[2] << "], ";
            }
        }
        ofs << std::endl;
    }
}
