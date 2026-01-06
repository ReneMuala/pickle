#include "fmt/base.h"
#include "img_getter.hpp"
#include "opencv2/opencv.hpp"
#include "utils.hpp"
#include <fmt/core.h>
#include <iostream>
#include <raylib.h>

constexpr auto window_size = 60.0, preview_size = 48.0;
constexpr auto padding = (window_size - preview_size) / 2.0;

void setup() {
  SetTraceLogLevel(LOG_NONE);
  SetConfigFlags(FLAG_WINDOW_TRANSPARENT | FLAG_WINDOW_UNDECORATED |
                 FLAG_WINDOW_TOPMOST | FLAG_WINDOW_HIGHDPI | FLAG_VSYNC_HINT |
                 FLAG_MSAA_4X_HINT);
  InitWindow(window_size, window_size, "picle");
  // Path to a standard Windows font
  //   const char *fontPath = "C:/Windows/Fonts/verdana.ttf";
  // Load font with specific size and character count (e.g., 32px, first 255
  // chars)
  SetTargetFPS(60);
}

Texture2D matToTexture(cv::Mat mat) {
  cv::Mat rgbMat;
  cv::cvtColor(mat, rgbMat, cv::COLOR_BGR2RGB);

  Image image = {0};
  image.data = rgbMat.data; // Raw pointer to pixel data
  image.width = rgbMat.cols;
  image.height = rgbMat.rows;
  image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8; // 3-channel RGB
  image.mipmaps = 1;

  Texture2D texture = LoadTextureFromImage(image);

  return texture;
}

int main(int argc, char **argv) {
  // disable_terminal();
  setup();
  img_getter getter;
  getter.w = 7;
  getter.h = 7;
  Rectangle rect = {
      .x = 0, .y = 0, .width = window_size, .height = window_size};
  Rectangle rect2 = {.x = window_size - preview_size - (padding),
                     .y = padding,
                     .width = preview_size,
                     .height = preview_size};

  Rectangle rect3 = {.x = 0, .y = 0, .width = 48.0 / 7.0, .height = 48.0 / 7.0};
  Rectangle rect4;

  rect4.width = rect3.width + 1;
  rect4.height = rect3.height + 1;
  bool resized = false;
  Texture2D texture;
  while (not WindowShouldClose()) {
    PollInputEvents();
    
    BeginDrawing();
    ClearBackground(Color{0, 0, 0, 1});
    getter.get();
    // DrawRectangleRounded(rect, 0.2, 10,
    //                      getter.shift_pressed ? Color{255, 255, 255, 200}
    //                                           : Color{0, 0, 0, 200});
    DrawRectangleRounded(rect, 0.2, 10,Color{0, 0, 0, 200});
   
    texture = matToTexture(getter.mat);
    DrawTextureEx(texture, {padding, padding}, 0, 1, WHITE);
    rect3.x = (window_size - rect3.width) / 2.0;
    rect3.y = (window_size - rect3.height) / 2.0;
    rect4.x = (window_size - rect4.width) / 2.0;
    rect4.y = (window_size - rect4.height) / 2.0;
    DrawRectangleLinesEx(rect3, 1, WHITE);
    DrawRectangleLinesEx(rect4, 1, BLACK);
    if (!IsWindowFocused()) {
        getter.sould_copy = true;
        // getter.shift_pressed = false;
    }
    if (getter.sould_copy) {
      std::string color_str =
          fmt::format("#{:02X}{:02X}{:02X}", getter.red, getter.green, getter.blue);
      set_clipboard(color_str);
    //   if (not getter.shift_pressed)
        break;
    }

    int x = getter.x + 10;
    int y = getter.y + 10;

    if (x + window_size + 10 > getter.screenWidth) {
      x = getter.x - window_size - 10;
    }

    if (y + window_size + 10 > getter.screenHeight) {
      y = getter.y - window_size - 10;
    }

    SetWindowPosition(x, y);
    EndDrawing();
    UnloadTexture(texture);
  }
  CloseWindow();
  return 0;
}
