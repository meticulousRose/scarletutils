module;

#include "includes.hpp"

export module Utils;

export constexpr std::array<float, 3> colorToFloat(cocos2d::ccColor3B color) {
    return {
        color.r / 255.0f,
        color.g / 255.0f,
        color.b / 255.0f
    };
}

export constexpr cocos2d::ccColor3B floatToColor(float* col) {
    return {
        static_cast<uint8_t>(col[0] * 255.0f),
        static_cast<uint8_t>(col[1] * 255.0f),
        static_cast<uint8_t>(col[2] * 255.0f)
    };
}

export template <size_t N, std::integral T>
constexpr bool bitsetContains(const std::bitset<N>& bits, T x) noexcept {
    if constexpr(std::signed_integral < T >)
        if(x < 0) return false;
    return static_cast<size_t>(x) < N && bits[static_cast<size_t>(x)];
}