#include "img_getter.hpp"
#include "fmt/base.h"
#include "opencv2/opencv.hpp"
#include <Windows.h>
#include <stdexcept>
#include <windef.h>
#include <winuser.h>

img_getter::img_getter() {
  screenWidth = GetSystemMetrics(SM_CXSCREEN);
  screenHeight = GetSystemMetrics(SM_CYSCREEN);
  SetProcessDPIAware();
  hwnd_ = GetDesktopWindow();
  if (hwnd_ == NULL)
    throw std::runtime_error("failed to startd hwnd");
}

img_getter::~img_getter() {}

using namespace std;
using namespace cv;

inline Mat hwnd2mat(HWND hwnd, long x, long y, long w, long h) {
  HDC hwindowDC, hwindowCompatibleDC;

  int height, width, srcheight, srcwidth;
  HBITMAP hbwindow;
  Mat src;
  BITMAPINFOHEADER bi;

  hwindowDC = GetDC(hwnd);
  hwindowCompatibleDC = CreateCompatibleDC(hwindowDC);
  SetStretchBltMode(hwindowCompatibleDC, COLORONCOLOR);

  srcheight = h;
  srcwidth = w;
  height = h / 1; // change this to whatever size you want to resize to
  width = w / 1;

  src.create(h, w, CV_8UC4);

  // create a bitmap
  hbwindow = CreateCompatibleBitmap(hwindowDC, width, height);
  bi.biSize = sizeof(
      BITMAPINFOHEADER); // http://msdn.microsoft.com/en-us/library/windows/window/dd183402%28v=vs.85%29.aspx
  bi.biWidth = width;
  bi.biHeight =
      -height; // this is the line that makes it draw upside down or not
  bi.biPlanes = 1;
  bi.biBitCount = 32;
  bi.biCompression = BI_RGB;
  bi.biSizeImage = 0;
  bi.biXPelsPerMeter = 0;
  bi.biYPelsPerMeter = 0;
  bi.biClrUsed = 0;
  bi.biClrImportant = 0;

  // use the previously created device context with the bitmap
  SelectObject(hwindowCompatibleDC, hbwindow);
  // copy from the window device context to the bitmap device context
  StretchBlt(hwindowCompatibleDC, 0, 0, width, height, hwindowDC, x, y,
             srcwidth, srcheight,
             SRCCOPY); // change SRCCOPY to NOTSRCCOPY for wacky colors !
  GetDIBits(hwindowCompatibleDC, hbwindow, 0, height, src.data,
            (BITMAPINFO *)&bi,
            DIB_RGB_COLORS); // copy from hwindowCompatibleDC to hbwindow

  // avoid memory leak
  DeleteObject(hbwindow);
  DeleteDC(hwindowCompatibleDC);
  ReleaseDC(hwnd, hwindowDC);

  return src;
}

void img_getter::get() {
  POINT pt;
  GetCursorPos(&pt);
  x = pt.x;
  y = pt.y;

  HWND hwnd = (HWND)hwnd_;
  mat = hwnd2mat(hwnd, x, y, w, h);
  cv::Vec4b color = mat.at<cv::Vec4b>(h / 2, w / 2);
  blue = color[0];
  green = color[1];
  red = color[2];
  cv::resize(mat, mat, cv::Size(48, 48), 0, 0, INTER_NEAREST);
  sould_copy = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) or ((GetAsyncKeyState(VK_CONTROL) & 0x8000) and (GetAsyncKeyState('C') & 0x8000));
//   shift_pressed = (GetAsyncKeyState(VK_SHIFT) & 0x8000);
}
