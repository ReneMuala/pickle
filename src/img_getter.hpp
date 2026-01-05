#include "opencv2/core/mat.hpp"
struct img_getter {
    long x;
    long y;
    long w;
    long h;
    int red;
    int screenWidth;
    int screenHeight;
    int green;
    int blue;
    void* hwnd_;
    cv::Mat mat;
    bool sould_copy;
    // bool shift_pressed;
    img_getter();
    ~img_getter();
    void get();
};