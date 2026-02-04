
# 安装OpenCV

```shell
git clone https://github.com/opencv/opencv.git
git clone https://github.com/opencv/opencv_contrib.git

cmake -S opencv -B build -DOPENCV_EXTRA_MODULES_PATH=E:/3rd/opencvSrc/opencv_contrib/modules -DBUILD_opencv_ximgproc=ON -DBUILD_EXAMPLES=OFF -DBUILD_TESTS=OFF -DWITH_DIRECTX=OFF -DWITH_DSHOW=OFF -DBUILD_SHARED_LIBS=ON -DBUILD_opencv_world=ON
cmake --build build --config Debug --parallel 16


cmake -S opencv -B build -DBUILD_opencv_ximgproc=ON -DBUILD_EXAMPLES=OFF -DBUILD_TESTS=OFF -DWITH_DIRECTX=OFF -DWITH_DSHOW=OFF -DBUILD_SHARED_LIBS=ON -DBUILD_opencv_world=ON

cmake --build build --config Release --parallel 4

cmake -S opencv -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_EXAMPLES=OFF -DBUILD_TESTS=OFF -DBUILD_SHARED_LIBS=ON
opencv_version --verbose  
```

## 使用问题

1. 无法启动

![image-20251124172842570](./assets/image.png)

> 解决方式： 添加编译宏 add_definitions(-D_DISABLE_CONSTEXPR_MUTEX_CONSTRUCTOR)

# 模块介绍

## core

### **作用**

- OpenCV 的“地基”
- 基本数据结构与运算

### **包含**

- `cv::Mat / UMat`
- 标量、点、矩阵
- 内存管理
- SIMD / 并行框架

---

## imgproc

### **作用**

- 图像处理算法核心

### **包含**

- 滤波（blur / Gaussian / Sobel）
- 形态学（erode / dilate）
- 颜色空间转换
- resize / warp / threshold

---

## videoio

### **作用**

- 视频输入输出

### **包含**

- `VideoCapture`
- 摄像头 / 视频文件
- V4L2 / FFmpeg / GStreamer

---

## highgui

### **作用**

- GUI 显示与交互（你刚踩的坑）

### **包含**

- `imshow`
- `waitKey`
- trackbar
- 窗口管理

⚠️ **强平台依赖**

- Linux：GTK / Qt
- Server / Test / Embedded → **不建议用**

---

# core

## cv::mat

成员

```C++
    /*! includes several bit-fields:
         - the magic signature
         - continuity flag
         - depth
         - number of channels
     */
    int flags;
    //! the matrix dimensionality, >= 2
    int dims;
    //! the number of rows and columns or (-1, -1) when the matrix has more than 2 dimensions
    int rows, cols;
    //! pointer to the data
    uchar* data;

    //! helper fields used in locateROI and adjustROI
    const uchar* datastart;
    const uchar* dataend;
    const uchar* datalimit;

    //! custom allocator
    MatAllocator* allocator;
    //! interaction with UMat
    UMatData* u;
    MatSize size;
    MatStep step;

struct CV_EXPORTS UMatData {
   const MatAllocator* prevAllocator;
    const MatAllocator* currAllocator;
    int urefcount;
    int refcount;
    uchar* data;
    uchar* origdata;
    size_t size;

    int flags;
    void* handle;
    void* userdata;
    int allocatorFlags_;
    int mapcount;
    UMatData* originalUMatData; 
}
```

2×3×4 的 3D 矩阵：

内存: [dims=3] [size0=2]  [size1=3] [size2=4]
指针 p -> size0
[p-1](0) -> dims = 3

### depth（元素深度）

表示 **单通道的数据类型**：

| depth | 宏       |
| ----- | -------- |
| 0     | `CV_8U`  |
| 1     | `CV_8S`  |
| 2     | `CV_16U` |
| 3     | `CV_16S` |
| 4     | `CV_32S` |
| 5     | `CV_32F` |
| 6     | `CV_64F` |

### number of channels（通道数）

- 也是编码在 `flags` 中
- 最大支持 512 通道（理论）
- 实际常见：1 / 3 / 4

# 图像前处理

滤波=》边缘检测=》轮廓=》最大轮廓=》透视映射=》二值化

- 滤波可以减少边缘检测的干扰

# 使用tesseract

## 安装

1. 下载sw client

   ```shell
   https://software-network.org/client/
   ```

2. git 库

   ```shell
   git clone https://github.com/tesseract-ocr/tesseract tesseract
   cd tesseract
   #拷贝sw.exe 到目录
   ./sw.exe build .
   ```

## demo

```c++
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
```

## cmake

```cmake
cmake_minimum_required(VERSION 3.13)

project(tess_example CXX)

set(CMAKE_CXX_STANDARD 14)
set(SW_BUILD_SHARED_LIBS 1)
set(DEPENDENCIES
    org.sw.demo.google.tesseract.libtesseract-master
    org.sw.demo.intel.opencv.imgproc
    org.sw.demo.intel.opencv.highgui
)

find_package(SW REQUIRED)
sw_add_package(${DEPENDENCIES})
sw_execute()

add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} ${DEPENDENCIES})

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
```

# 面试题

1. InputArray、OutputArray、OutputArrayOfArrays、InputOutputArrayOfArrays 与 cv::Mat 有什么区别，为什么不统一使用 cv::mat
   - InputArray 是一个包装类，它内部定义了很多隐式构造函数， 比如 cv::mat、std::vector<_Tp>, std::vector\<cv::mat\>。 使用它作为函数入参，可以避免函数重载数量过多的问题。在函数实现的时候，InputArray 会先统一转化为 cv::mat 或者 cv::mat 的数组 进行处理。
   - InputArrayOfArrays 是InputArray 的一个重命名，同样的OutputArray 是 OutputArrayOfArrays
   - InputArray 与 OutputArray， InputArray 是输入，OutputArray 是输出可修改， OuputArray 在原有内存不满足时，会分配内存创建一个新的
2. 有那些模块，主要功能？
