#pragma once

#include <cstdint>

constexpr std::size_t G_IMAGE_WIDTH = 1600;
constexpr std::size_t G_IMAGE_HEIGHT = 1200;

constexpr double G_X_BEGIN = -2.0;
constexpr double G_X_END = 2.0;

constexpr double G_X_PIXEL_STEP = (G_X_END - G_X_BEGIN)/G_IMAGE_WIDTH;

constexpr std::size_t G_IMAGE_SIZE = G_IMAGE_HEIGHT * G_IMAGE_WIDTH;

constexpr std::uint8_t G_RED_FILLING_VALUE = 20;
constexpr std::uint8_t G_GREEN_FILLING_VALUE = 20;
constexpr std::uint8_t G_BLUE_FILLING_VALUE = 255;



constexpr bool G_SET_Y_LIMITS = true;

constexpr double G_Y_END = 2.0;
constexpr double G_Y_BEGIN = -4;