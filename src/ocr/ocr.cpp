#include "ocr.h"
#include <memory>
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>

const std::string filePath = RES_DIR + std::string("/afterThreshold_130.png");
const int OCR::MAX_SEARCH_CONTOUR = 5;

int OCR::run(const std::string &strImage, std::string &result)
{
    cv::Mat src = cv::imread(strImage, cv::IMREAD_COLOR);
    if (src.empty()) {
        return -1;
    }

    cv::Mat dst;
    //1. 边缘检测获取最大轮廓
    resize(src, dst, 0, 500);
    cv::cvtColor(dst, dst, cv::COLOR_BGR2GRAY);
    cv::GaussianBlur(dst, dst, cv::Size(5, 5), 0); // 高斯滤波
    cv::Canny(dst, dst, 75, 100); // 边缘检测
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(dst, contours, cv::noArray(), cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE); // 查找轮廓
    std::sort(contours.begin(), contours.end(), [](const std::vector<cv::Point> &a, const std::vector<cv::Point> &b) {
        return cv::contourArea(a) > cv::contourArea(b);
    });
    std::vector<cv::Point> vertices = getMaxAreaContour(contours); // 获取最大轮廓四边形

    //2. 透视映射
    for (auto &v : vertices) {
        v.x = (int)(v.x * ratio);
        v.y = (int)(v.y * ratio);
    }
    cv::cvtColor(src, src, cv::COLOR_BGR2GRAY);
    cv::Mat transMat = perspectiveTransform(src, vertices);

    //3. 二值化
    cv::threshold(transMat, transMat, 100, 255, cv::THRESH_BINARY);

    result = ocr(transMat);
    return 0;
}

int OCR::resize(cv::Mat &src, cv::Mat &dst, int width, int height, int interp)
{
    if (src.empty()) {
        return -1;
    }

    int srcWidth = src.cols;
    int srcHeight = src.rows;
    if (width > 0) {
        ratio = (float)srcWidth / width;
        height = (int)(srcHeight / ratio);
        cv::resize(src, dst, cv::Size(width, height), 0, 0, interp);
        return 0;
    }

    if (height > 0) {
        ratio = (float)srcHeight / height;
        width = (int)(srcWidth / ratio);
        cv::resize(src, dst, cv::Size(width, height), 0, 0, interp);
        return 0;
    }

    return 0;
}

std::vector<cv::Point> OCR::getMaxAreaContour(const std::vector<std::vector<cv::Point>> &contours)
{
    size_t size = contours.size() > MAX_SEARCH_CONTOUR ? MAX_SEARCH_CONTOUR : contours.size();
    for (int i = 0; i < size; i++) {
        double peri = cv::arcLength(contours[i], true); // 计算轮廓周长
        std::vector<cv::Point> approx;
        cv::approxPolyDP(contours[i], approx, 0.02 * peri, true); // 轮廓多边形拟合, 0.02 * peri 精度值
        if (approx.size() == 4) { //如果多变
            return approx;
        }
    }

    return std::vector<cv::Point>();
}

/* 按照左上，右上，右下，左下顺序排序 */
void OCR::orderPoints(std::vector<cv::Point> &vertices, std::vector<cv::Point2f> &order)
{
    std::sort(vertices.begin(), vertices.end(), [](const cv::Point &a, const cv::Point &b) {
        return a.x + a.y < b.x + b.y;
    });
    order[0] = cv::Point2f(vertices[0]);
    order[2] = cv::Point2f(vertices[3]);

    std::sort(vertices.begin(), vertices.end(), [](const cv::Point &a, const cv::Point &b) {
        return a.x - a.y < b.x - b.y;
    });
    order[1] = cv::Point2f(vertices[3]);
    order[3] = cv::Point2f(vertices[0]);
}

void OCR::printVctor(const std::vector<cv::Point2f> &vct)
{
    std::cout << "vct.size() = " << vct.size() << std::endl;
    for (int i = 0; i < vct.size(); i++) {
        std::cout << "vct[" << i << "] = " << vct[i] << std::endl;
    }
}

cv::Mat OCR::perspectiveTransform(const cv::Mat &src, std::vector<cv::Point> &vertices)
{
    std::vector<cv::Point2f> orders(vertices.size());
    orderPoints(vertices, orders);

    float widthTop = (float)cv::norm(vertices[0] - vertices[1]);
    float widthBottom = (float)cv::norm(vertices[3] - vertices[2]);
    float width = std::max(widthTop, widthBottom);
    float heightLeft = (float)cv::norm(vertices[0] - vertices[3]);
    float heightRight = (float)cv::norm(vertices[1] - vertices[2]);
    float height = std::max(heightLeft, heightRight);


    std::vector<cv::Point2f> dstPoints = {
        cv::Point2f(0, 0),
        cv::Point2f(width - 1, 0),
        cv::Point2f(width - 1, height - 1),
        cv::Point2f(0, height - 1)
    };

    printVctor(orders);

    cv::Mat M = cv::getPerspectiveTransform(orders, dstPoints);
    cv::Mat dst;
    cv::warpPerspective(src, dst, M, cv::Size((int)width, (int)height));

    return dst;
}

std::string OCR::ocr(const cv::Mat &img)
{
    tesseract::TessBaseAPI tess;
    if (tess.Init(TESS_DATA_DIR, "eng")) {
        std::cout << "OCRTesseract: Could not initialize tesseract." << std::endl;
        return "";
    }

    // 设置 分页模式，影响识别效果
    tess.SetPageSegMode(tesseract::PageSegMode::PSM_AUTO);
    // // 设置保存最佳选项
    // tess.SetVariable("save_best_choices", "T");
    //设置只识别数字
    // tess.SetVariable("classify_bln_numeric_mode", "1");

    // read image
    auto pixs = cvMat2Pix(img);
    if (pixs == nullptr) {
        std::cout << " cvMat2Pix error nullptr!" << std::endl;
        return "";
    }

    // recognize
    tess.SetImage(pixs);
    tess.Recognize(0);

    // get result and delete[] returned char* string
    std::cout << std::unique_ptr<char[]>(tess.GetUTF8Text()).get() << std::endl;

    std::string result = tess.GetUTF8Text();
    // cleanup
    tess.Clear();
    pixDestroy(&pixs);

    return result;
}

struct Pix *OCR::cvMat2Pix(const cv::Mat &src)
{
    if (src.empty() || src.type() != CV_8UC1) {
        std::cout << "cvMat2Pix: invalid input" << src.type() << std::endl;
        return nullptr;
    }

    int cols = src.cols;
    int rows = src.rows;

    PIX* pixS = pixCreate(cols, rows, 8);  // 8 bpp 灰度图
    l_uint32* pixData = pixGetData(pixS);
    int wpl = pixGetWpl(pixS); // word per line (单位是 32bit)

    for (int y = 0; y < rows; ++y) {
        l_uint8* line = (l_uint8*)(pixData + y * wpl); // 行指针
        memcpy(line, src.ptr(y), cols); // 复制每行数据
    }

    return pixS;
}
