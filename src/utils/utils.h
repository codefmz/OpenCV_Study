#ifndef _MY_UTILS_H_
#define _MY_UTILS_H_

#include <cstdlib>
#include <opencv2/opencv.hpp>

namespace Utils{

/* get current proc memory usage in KB */
size_t getCurrentRSSKB();

/* dump mat to csv file 
 one channel: [89], [126], [230],
 three channel : [89, 126, 230],
*/
void dumpMatCSV(const cv::Mat& mat, const std::string& filename);


};

#endif