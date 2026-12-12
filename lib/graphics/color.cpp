#include "color.hpp"

Color::Color() : red(0.0f), green(0.0f), blue(0.0f), alpha(1.0f) {}

Color::Color(float value) : red(value), green(value), blue(value), alpha(1.0f) {}

Color::Color(float red, float green, float blue) : red(red), green(green), blue(blue), alpha(1.0f) {}

Color::Color(float red, float green, float blue, float alpha) : red(red), green(green), blue(blue), alpha(alpha) {}

const Color Color::Red = Color(1.0f, 0.0f, 0.0f);
const Color Color::Green = Color(0.0f, 1.0f, 0.0f);
const Color Color::Blue = Color(0.0f, 0.0f, 1.0f);
const Color Color::White = Color(1.0f, 1.0f, 1.0f);
const Color Color::Black = Color(0.0f, 0.0f, 0.0f);

const char *Color::to_string() const {
    std::string str = "RGB: " +
                      std::to_string(red) + ", " +
                      std::to_string(green) + ", " +
                      std::to_string(blue) + ", " +
                      std::to_string(alpha);

    return str.c_str();
}

Color &Color::to_8bit() {
    red = int(red * 7) / 7.0f;
    green = int(green * 7) / 7.0f;
    blue = int(blue * 3) / 3.0f;

    return *this;
}

Color &Color::to_16bit() {
    red = int(red * 31) / 31.0f;
    green = int(green * 63) / 63.0f;
    blue = int(blue * 31) / 31.0f;

    return *this;
}

Color &Color::to_18bit() {
    red = int(red * 63) / 63.0f;
    green = int(green * 63) / 63.0f;
    blue = int(blue * 63) / 63.0f;

    return *this;
}

Color &Color::to_gamma() {
    (*this).pow(1.0f / 2.2f);

    return *this;
}

float Color::_convert_sRGB(float value) const {
    if (value <= 0.0031308f) {
        return value * 12.92f;
    }
    return 1.055f * std::pow(value, 1.0f / 2.4f) - 0.055f;
}

Color &Color::to_sRGB() {

    red = _convert_sRGB(red);
    green = _convert_sRGB(green);
    blue = _convert_sRGB(blue);

    return *this;
}

Color Color::HSV_to_RGB(ColorHSV hsv) {
    float c = hsv.value * hsv.saturation;
    float h = hsv.hue / 60.0f;
    float x = c * (1.0f - fabsf(fmodf(h, 2.0f) - 1.0f));
    float m = hsv.value - c;

    Color color = _hsl_hsv_to_rgb(h, c, x);

    return color + m;
}

Color Color::HSL_to_RGB(ColorHSL hsl) {

    float c = (1.0f - fabsf(2.0f * hsl.lightness - 1.0f)) * hsl.saturation;
    float h = hsl.hue / 60.0f;
    float x = c * (1.0f - fabsf(fmodf(h, 2.0f) - 1.0f));
    float m = hsl.lightness - c / 2.0f;

    Color color = _hsl_hsv_to_rgb(h, c, x);

    return color + m;
}

Color Color::HEX_to_RGB(uint32_t hex) {
    float r = ((hex >> 24) & 0xFF) / 255.0;
    float g = ((hex >> 16) & 0xFF) / 255.0;
    float b = ((hex >> 8) & 0xFF) / 255.0;
    float a = (hex & 0xFF) / 255.0;

    return Color(r, g, b, a);
}

Color Color::BIT18_to_RGB(uint32_t hex) {

    float r = ((hex >> 12) & 0x3F) / 63.0;
    float g = ((hex >> 6) & 0x3F) / 63.0;
    float b = (hex & 0x3F) / 63.0;

    return Color(r, g, b);
}

Color Color::alpha_compositing(const Color &a, const Color &b) {
    float inv_alpha = 1.0f - a.alpha;
    float alpha = a.alpha + b.alpha * inv_alpha;

    float _r = (a.red * a.alpha + b.red * b.alpha * inv_alpha) / alpha;
    float _g = (a.green * a.alpha + b.green * b.alpha * inv_alpha) / alpha;
    float _b = (a.blue * a.alpha + b.blue * b.alpha * inv_alpha) / alpha;

    return Color(_r, _g, _b, alpha);
}

Color Color::_hsl_hsv_to_rgb(float h, float c, float x) {
    Color color;
    color.alpha = 1.0f;

    if (h >= 0.0f && h < 1.0f) {
        color.red = c;
        color.green = x;
    }
    if (h >= 1.0f && h < 2.0f) {
        color.red = x;
        color.green = c;
    }
    if (h >= 2.0f && h < 3.0f) {
        color.green = c;
        color.blue = x;
    }
    if (h >= 3.0f && h < 4.0f) {
        color.green = x;
        color.blue = c;
    }
    if (h >= 4.0f && h < 5.0f) {
        color.red = x;
        color.blue = c;
    }
    if (h >= 5.0f && h < 6.0f) {
        color.red = c;
        color.blue = x;
    }

    return color;
}

Color Color::operator+(const Color &c) const {
    return Color(red + c.red, green + c.green, blue + c.blue, alpha + c.alpha);
}

Color Color::operator-(const Color &c) const {
    return Color(red - c.red, green - c.green, blue - c.blue, alpha - c.alpha);
}

Color Color::operator*(const Color &c) const {
    return Color(red * c.red, green * c.green, blue * c.blue, alpha * c.alpha);
}

Color Color::operator/(const Color &c) const {
    return Color(red / c.red, green / c.green, blue / c.blue, alpha / c.alpha);
}

Color Color::operator+(const float v) const {
    return Color(red + v, green + v, blue + v, alpha + v);
}

Color Color::operator-(const float v) const {
    return Color(red - v, green - v, blue - v, alpha - v);
}

Color Color::operator*(const float v) const {
    return Color(red * v, green * v, blue * v, alpha * v);
}

Color Color::operator/(const float v) const {
    return Color(red / v, green / v, blue / v, alpha / v);
}

Color &Color::operator+=(const Color &c) {
    red += c.red;
    green += c.green;
    blue += c.blue;
    alpha += c.alpha;
    return *this;
}

Color &Color::operator-=(const Color &c) {
    red -= c.red;
    green -= c.green;
    blue -= c.blue;
    alpha += c.alpha;
    return *this;
}

Color &Color::operator*=(const Color &c) {
    red *= c.red;
    green *= c.green;
    blue *= c.blue;
    alpha += c.alpha;
    return *this;
}

Color &Color::operator/=(const Color &c) {
    red /= c.red;
    green /= c.green;
    blue /= c.blue;
    alpha += c.alpha;
    return *this;
}

Color &Color::operator+=(float v) {
    red += v;
    green += v;
    blue += v;
    alpha += v;
    return *this;
}

Color &Color::operator-=(float v) {
    red -= v;
    green -= v;
    blue -= v;
    alpha -= v;
    return *this;
}

Color &Color::operator*=(float v) {
    red *= v;
    green *= v;
    blue *= v;
    alpha *= v;
    return *this;
}

Color &Color::operator/=(float v) {
    red /= v;
    green /= v;
    blue /= v;
    alpha /= v;
    return *this;
}

Color Color::pow(float exponent) {
    return {std::pow(red, exponent),
            std::pow(green, exponent),
            std::pow(blue, exponent),
            std::pow(alpha, exponent)};
}

void Color::inplace_pow(float exponent) {
    red = std::pow(red, exponent);
    green = std::pow(green, exponent);
    blue = std::pow(blue, exponent);
    alpha = std::pow(alpha, exponent);
}