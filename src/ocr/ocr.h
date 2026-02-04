#ifndef _OPCV_OCR_H_
#define _OPCV_OCR_H_ 

#include <opencv2/opencv.hpp>
#include <string>

struct Pix;

class OCR {
public:
    OCR() {}
    ~OCR() {}

    int run(const std::string& strImage, std::string& result);

private:
    int resize(cv::Mat& src, cv::Mat& dst, int width = 0,  int height = 0, int interp = cv::INTER_LINEAR);

    std::vector<cv::Point> getMaxAreaContour(const std::vector<std::vector<cv::Point>> &contours);

    void orderPoints(std::vector<cv::Point>& vertices, std::vector<cv::Point2f>& order);

    void printVctor(const std::vector<cv::Point2f>& vct);

    cv::Mat perspectiveTransform(const cv::Mat& src, std::vector<cv::Point>& vertices);

    std::string ocr(const cv::Mat &img);

    struct Pix *cvMat2Pix(const cv::Mat& src);
private:
    float ratio;

    static const int MAX_SEARCH_CONTOUR; /* 搜索最大轮廓数 */
};

#endif