#include <opencv2/opencv.hpp>
#include "opencv2/highgui/highgui.hpp"
#include <gtest/gtest.h>
#include <iostream>
#include <exception>
#include "config.h"
#include "utils.h"

#ifdef _WIN32
#include <Windows.h>
#endif

class coreT : public ::testing::Test {
public:
    coreT() {
        if (!initFlag) {
            cv::utils::logging::setLogLevel(
                cv::utils::logging::LOG_LEVEL_ERROR
            );

            #ifdef _WIN32
                SetConsoleOutputCP(CP_UTF8);
                SetConsoleCP(CP_UTF8);
            #endif
        }
    }
    ~coreT() override {
    }
    void SetUp() override {
    }
    void TearDown() override {
    }

protected:
    bool initFlag = false;
};


TEST_F(coreT, imreadShow)
{
    std::cout << " RES_DIR: " << RES_DIR << std::endl;
    std::cout << " OUT_DIR: " << OUT_DIR << std::endl;
    std::string imgPath = RES_DIR + std::string("/4.jpg");
    cv::Mat img = cv::imread(imgPath);
    // std::cout << " data = " << img.data;
    
    std::cout << " img.size = " << img.size << std::endl;
    std::cout << " img cols = " << img.cols << " img.rows = " << img.rows << std::endl;
    Utils::dumpMatCSV(img, OUT_DIR + std::string("/helloOpenCv.csv"));

    cv::Mat mat2;
    EXPECT_TRUE(mat2.empty());
    // mat2.at<cv::Vec3b>(10, 10) = cv::Vec3b(255, 255, 255); //CV_DBG 
    cv::imshow("Test", img);
    cv::waitKey(0);
}

/* 生成颜色变化的 255 ~ 0 的 Mat */
void createAlphaMat(cv::Mat& mat)
{
    for (int i = 0; i < mat.rows; ++i) {
        for (int j = 0; j < mat.cols; ++j) {
            cv::Vec4b& rgba = mat.at<cv::Vec4b>(i, j);
            rgba[0] = 0; //蓝色通道
            //绿色通道
            rgba[1] = cv::saturate_cast<uchar>((float(mat.cols - j)) / ((float)mat.cols) * UCHAR_MAX);
            //红色
            rgba[2] = cv::saturate_cast<uchar>((float(mat.rows - i)) / ((float)mat.rows) * UCHAR_MAX);
            //透明度
            rgba[3] = cv::saturate_cast<uchar>(0.5 * (rgba[1] + rgba[2]));
        }
    }
}

/* 创建并显示Alpha通道图像 */
TEST_F(coreT, showAlphMat)
{
    //创建带alpha通道的Mat
    cv::Mat mat(480, 640, CV_8UC4);
    createAlphaMat(mat);

    Utils::dumpMatCSV(mat, OUT_DIR + std::string("/alphaMat2.csv"));

    std::vector<int> compression_params;
    compression_params.push_back(cv::IMWRITE_PNG_COMPRESSION);
    compression_params.push_back(0);

    //显示图片
    try {
        cv::imwrite(RES_DIR + std::string("/透明Alpha值图.png"), mat, compression_params); //最后一个参数表示压缩参数，9是最高压缩
        cv::imshow("alpha img", mat);
        std::cout << "PNG图片文件的alpha数据保存完毕~\n可以在工程目录下查看由imwrite函数生成的图片\n" << std::endl;
        cv::waitKey(0);
    } catch (std::runtime_error& ex) {
        std::cerr << "图像转换成PNG格式发生错误" << ex.what() << '\n';
        return;
    }
}

//混合图像
TEST_F(coreT, imgMix)
{
    cv::Mat image = cv::imread(RES_DIR + std::string("/dota.jpg"), 1); //1 表示以彩色图片读取
    cv::Mat logo = cv::imread(RES_DIR + std::string("/logo.jpg"));

    //载入后先显示
    cv::namedWindow("Original Image");
    cv::imshow("Original Image", image);

    cv::namedWindow("logo Image");
    cv::imshow("logo Image", logo);

    cv::Mat imageROI;
    imageROI = image(cv::Rect(800, 350, logo.cols, logo.rows));
    // result(x, y) = alpha * image(x, y) + beta * imageROI(x, y) + gamma
    //0.5 0.3 图像权重占比，0. 偏移量， 最后一个参数，保存位置
    cv::addWeighted(imageROI, 0.5, logo, 0.3, 0., imageROI);
    //显示结果
    cv::namedWindow("Original Image + logo Image");
    cv::imshow("Original Image + logo Image", image);

    cv::waitKey(0);
    cv::imwrite(OUT_DIR + std::string("/dota_logo.png"), image);
}

#define WINDOW_NAME "tackbar"

const int g_nMaxAlphaValue = 100;//Alpha值的最大值
int g_nAlphaValueSlider;//滑动条对应的变量
double g_dAlphaValue;
double g_dBetaValue;
//声明存储图像的变量
cv::Mat g_srcImage1;
cv::Mat g_srcImage2;
cv::Mat g_dstImage;

void on_Trackbar(int, void *) {
    //求出当前alpha值相对于最大值的比例
    g_dAlphaValue = (double) g_nAlphaValueSlider / g_nMaxAlphaValue;
    //则beta值为1减去alpha值
    g_dBetaValue = (1.0 - g_dAlphaValue);

    //根据alpha和beta值进行线性混合
    cv::addWeighted(g_srcImage1, g_dAlphaValue, g_srcImage2, g_dBetaValue, 0.0, g_dstImage);

    //显示效果图
    cv::imshow(WINDOW_NAME, g_dstImage);
}

TEST_F(coreT, trackbar)
{
    //加载图像 (两图像的尺寸需相同)
    g_srcImage1 = cv::imread(RES_DIR + std::string("/trackBar1.jpg"));
    g_srcImage2 = cv::imread(RES_DIR + std::string("/trackBar2.jpg"));

    //设置滑动条初值为70
    g_nAlphaValueSlider = 70;

    //创建窗体
    cv::namedWindow(WINDOW_NAME, 1);

    //在创建的窗体中创建一个滑动条控件
    char TrackbarName[50];
    sprintf(TrackbarName, "alpha value %d", g_nMaxAlphaValue);

    cv::createTrackbar(TrackbarName, WINDOW_NAME, &g_nAlphaValueSlider, g_nMaxAlphaValue, on_Trackbar);

    //结果在回调函数中显示
    on_Trackbar(g_nAlphaValueSlider, 0);

    // 获取当前轨迹条的位置
    int pos = cv::getTrackbarPos(TrackbarName, WINDOW_NAME);
    std::cout << pos << std::endl;

    //按任意键退出
    cv::waitKey(0);
}


/* mat 成员值 */
TEST_F(coreT, character)
{
    std::string filePath = std::string(RES_DIR) + "/core/4.jpg";
    cv::Mat img = cv::imread(filePath, cv::IMREAD_COLOR | cv::IMREAD_ANYDEPTH);
    ASSERT_FALSE(img.empty());
    ASSERT_EQ(img.type(), CV_8UC3);
    ASSERT_EQ(img.channels(), 3);
    ASSERT_EQ(img.dims, 2);
    ASSERT_EQ(img.rows, 439);
    ASSERT_EQ(img.cols, 658);

    ASSERT_EQ(img.isContinuous(), true);
    ASSERT_EQ(img.data, img.datastart);
    ASSERT_EQ(img.dataend, img.datalimit);

    // p[-1] = dims        维度个数
    // p[0]  = size[0]     第 0 维长度
    // p[1]  = size[1]
    // ...
    // p[dims-1]
    ASSERT_EQ(img.size.p[-1], img.dims);
    ASSERT_EQ(img.size.p[0], img.rows);
    ASSERT_EQ(img.size.p[1], img.cols);


    // step.buf[0] = 一行的字节数（row stride）
    // step.buf[1] = 一个像素的字节数（elemSize）
    ASSERT_EQ(img.step.buf[0], img.channels() * img.cols);
    ASSERT_EQ(img.step.buf[1], img.channels());

    // 二维时，buf的地址与p 的地址一致，高维时，buf 无用
    ASSERT_EQ(img.step.buf, img.step.p);

    // 开始地址 + 总长度 = 结束地址
    ASSERT_EQ((uintptr_t)(img.datastart) + img.rows * img.step.buf[0], (uintptr_t)img.dataend);

    std::cout << " img.step.p = " << img.step.p << std::endl;
    std::cout << " img.step.buf[0] " << img.step.buf[0] << std::endl;
    std::cout << " img.step.buf[1] " << img.step.buf[1] << std::endl;
    std::cout << " img.size.p[-1] = " << img.size.p[-1] << std::endl;
    std::cout << " img.size.p[0] = " << img.size.p[0] << std::endl;
    std::cout << " img.size.p[1] = " << img.size.p[1] << std::endl;

    std::cout << " img.isContinuous() " << img.isContinuous() << std::endl;
    std::cout << " img.data = " << static_cast<const void*>(img.data) << std::endl;
    std::cout << " img.datastart = " << static_cast<const void*>(img.datastart) << std::endl;
    std::cout << " img.dataend = " << static_cast<const void*>(img.dataend) << std::endl;
    std::cout << " img.datalimit = " << static_cast<const void*>(img.datalimit) << std::endl;
}

/* 转换颜色空间 同时测试内存变化*/
TEST_F(coreT, cvtColor)
{
    std::cout << "begin memory usage : " << Utils::getCurrentRSSKB() << std::endl;
    std::string filePath = std::string(RES_DIR) + "/core/4.jpg";
    std::cout << " after filePath = " << Utils::getCurrentRSSKB() << std::endl;
    cv::Mat img = cv::imread(filePath, cv::IMREAD_COLOR);
    std::cout << " after read img usage = " << Utils::getCurrentRSSKB() << std::endl;
    cv::Mat grayImage;  // 会有内存分
    std::cout << " after define garay img usage = " << Utils::getCurrentRSSKB() << std::endl;
    cv::cvtColor(img, grayImage, cv::COLOR_BGR2GRAY);
    std::cout << " after cvtColor usage = " << Utils::getCurrentRSSKB() << std::endl;
}

/* crop and resize */
TEST_F(coreT, cropResize)
{
    std::string filePath = std::string(RES_DIR) + "/core/4.jpg";
    cv::Mat img = cv::imread(filePath);
    std::cout << "begin memory usage : " << Utils::getCurrentRSSKB() << std::endl;
    cv::Rect roi(0, 0, 600, 400);
    cv::Mat cropImage = img(roi);
    // cv::Mat cropImage = img(roi).clone();
    ASSERT_EQ(cropImage.data, img.data); // img 不会分配新的内存，截取的原地址
    std::cout << "after crop usage : " << Utils::getCurrentRSSKB() << std::endl;
    cv::Mat resizeImg;
    cv::resize(img, resizeImg, cv::Size(300, 200));
    std::cout << "after resize usage : " << Utils::getCurrentRSSKB() << std::endl;
}

/* split and merge */
TEST_F(coreT, split)
{
    std::string filePath = std::string(RES_DIR) + "/core/4.jpg";
    cv::Mat img = cv::imread(filePath);
    std::vector<cv::Mat> splitMats;
    cv::split(img, splitMats);

    Utils::dumpMatCSV(img, std::string(OUT_DIR) + "/core/split_img.csv");
    Utils::dumpMatCSV(splitMats[0], std::string(OUT_DIR) + "/core/split_blue.csv");
    Utils::dumpMatCSV(splitMats[1], std::string(OUT_DIR) + "/core/split_green.csv");
    Utils::dumpMatCSV(splitMats[2], std::string(OUT_DIR) + "/core/split_red.csv");

    cv::Mat mergeMat;
    cv::merge(splitMats, mergeMat);
}

/* 修改亮度与对比度 */
int g_nContrastValue; //对比度值
int g_nBrightValue;  //亮度值
cv::Mat g_srcImage, g_dstImage2;

//-----------------------------【ContrastAndBright( )函数】------------------------------------
//	描述：改变图像对比度和亮度值的回调函数
//-----------------------------------------------------------------------------------------------
static void ContrastAndBright(int, void *) {
    // 创建窗口
    cv::namedWindow("Origin Window", 1);
    // 三个for循环，执行运算 g_dstImage(i,j) = a*g_srcImage(i,j) + b
    for( int y = 0; y < g_srcImage.rows; y++ ) {
        for( int x = 0; x < g_srcImage.cols; x++ ) {
            for( int c = 0; c < 3; c++ ) {
                // saturate_cast<uchar>() 防止数据溢出
                g_dstImage2.at<cv::Vec3b>(y, x)[c] = cv::saturate_cast<uchar>( (g_nContrastValue* 0.01)*( g_srcImage.at<cv::Vec3b>(y,x)[c] ) + g_nBrightValue);
            }
        }
    }

    // 显示图像
    cv::imshow("Origin Window", g_srcImage);
    cv::imshow("Result Window", g_dstImage2);
}

TEST_F(coreT, changeContrastAndBright)
{
    // 读入用户提供的图像
    g_srcImage = cv::imread(RES_DIR + std::string("/contrastAndBright.jpg"));
    GTEST_ASSERT_FALSE(g_srcImage.empty());
    g_dstImage2 = cv::Mat::zeros(g_srcImage.size(), g_srcImage.type());

    //设定对比度和亮度的初值
    g_nContrastValue = 80;
    g_nBrightValue = 80;

    //创建窗口
    cv::namedWindow("Result Window", 1);

    //创建轨迹条
    cv::createTrackbar("Contrast ", "Result Window", &g_nContrastValue, 300, ContrastAndBright);
    cv::createTrackbar("Bright ", "Result Window", &g_nBrightValue, 200, ContrastAndBright);

    //调用回调函数
    ContrastAndBright(g_nContrastValue,0);
    ContrastAndBright(g_nBrightValue,0);

    //按下“q”键时，程序退出
    while(char(cv::waitKey(1)) != 'q') {}
}

TEST_F(coreT, dft)
{
    //【1】以灰度模式读取原始图像并显示
    cv::Mat srcImage = cv::imread(RES_DIR + std::string("/dft.jpg"), 0);
    GTEST_ASSERT_FALSE(srcImage.empty());
    cv::imshow("Origin" , srcImage);

    //【2】将输入图像延扩到最佳的尺寸，边界用0补充
    int m = cv::getOptimalDFTSize(srcImage.rows);
    int n = cv::getOptimalDFTSize(srcImage.cols);

    //将添加的像素初始化为0.
    cv::Mat padded;
    // dst_size = (src.cols + left + right, src.rows + top + bottom)
    // top/bottom/left/right 各个方向需要的 pad
    cv::copyMakeBorder(srcImage, padded, 0, m - srcImage.rows, 0, n - srcImage.cols, cv::BORDER_CONSTANT, cv::Scalar::all(0));

    //【3】为傅立叶变换的结果(实部和虚部)分配存储空间。
    //将planes数组组合合并成一个多通道的数组complexI
    cv::Mat planes[] = {cv::Mat_<float>(padded), cv::Mat::zeros(padded.size(), CV_32F)};
    cv::Mat complexI;
    cv::merge(planes, 2, complexI);

    //【4】进行 inplace 离散傅里叶变换
    // dst = dft(src)
    cv::dft(complexI, complexI);

    //【5】将复数转换为幅值，即=> log(1 + sqrt(Re(DFT(I))^2 + Im(DFT(I))^2))
    // 将多通道数组complexI分离成几个单通道数组，planes[0] = Re(DFT(I), planes[1] = Im(DFT(I))
    cv::split(complexI, planes);
    // magnitude = sqrt(x^2 + y^2)
    cv::magnitude(planes[0], planes[1], planes[0]);// planes[0] = magnitude
    cv::Mat magnitudeImage = planes[0];

    //【6】进行对数尺度(logarithmic scale)缩放
    magnitudeImage += cv::Scalar::all(1); // +1 防止 log0 的无效值
    cv::log(magnitudeImage, magnitudeImage);//求自然对数

    //【7】剪切和重分布幅度图象限
    //若有奇数行或奇数列，进行频谱裁剪
    magnitudeImage = magnitudeImage(cv::Rect(0, 0, magnitudeImage.cols & -2, magnitudeImage.rows & -2));
    //重新排列傅立叶图像中的象限，使得原点位于图像中心
    int cx = magnitudeImage.cols/2;
    int cy = magnitudeImage.rows/2;
    cv::Mat q0(magnitudeImage, cv::Rect(0, 0, cx, cy));   // ROI区域的左上
    cv::Mat q1(magnitudeImage, cv::Rect(cx, 0, cx, cy));  // ROI区域的右上
    cv::Mat q2(magnitudeImage, cv::Rect(0, cy, cx, cy));  // ROI区域的左下
    cv::Mat q3(magnitudeImage, cv::Rect(cx, cy, cx, cy)); // ROI区域的右下

    //交换象限（左上与右下进行交换）
    cv::Mat tmp;
    q0.copyTo(tmp);
    q3.copyTo(q0);
    tmp.copyTo(q3);
    //交换象限（右上与左下进行交换）
    q1.copyTo(tmp);
    q2.copyTo(q1);
    tmp.copyTo(q2);

    //【8】归一化，用0到1之间的浮点值将矩阵变换为可视的图像格式
    // dst = norm(src) alpha: 归一化后的最小值，归一化后的最大值
    cv::normalize(magnitudeImage, magnitudeImage, 0, 1, cv::NORM_MINMAX);

    //【9】显示效果图
    cv::imshow("频谱幅值", magnitudeImage);
    cv::waitKey();
}
