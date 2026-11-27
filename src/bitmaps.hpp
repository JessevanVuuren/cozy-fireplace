#include <graphics.hpp>

Bitmap firewood_bitmap(Vec2 pos) {
    int firewood_size = 7;
    Bitmap firewood = Bitmap(pos, firewood_size, firewood_size, Color::Green);

    uint firewood_pixel[] PROGMEM = {
        0x00000000, 0x00000000, 0xcca18fff, 0xcca18fff, 0xcca18fff, 0x00000000, 0x00000000,
        0x00000000, 0x9c5a3cff, 0x9c5a3cff, 0xc78b71ff, 0xc78b71ff, 0xcca18fff, 0x00000000,
        0x804329ff, 0x9c5a3cff, 0x9c5a3cff, 0x9c5a3cff, 0xc78b71ff, 0xc78b71ff, 0xc78b71ff,
        0x804329ff, 0x9c5a3cff, 0x9c5a3cff, 0x9c5a3cff, 0x9c5a3cff, 0x9c5a3cff, 0xc78b71ff,
        0x804329ff, 0x804329ff, 0x9c5a3cff, 0x9c5a3cff, 0x9c5a3cff, 0x9c5a3cff, 0xc78b71ff,
        0x00000000, 0x592915ff, 0x804329ff, 0x804329ff, 0x9c5a3cff, 0x9c5a3cff, 0x00000000,
        0x00000000, 0x00000000, 0x592915ff, 0x804329ff, 0x804329ff, 0x00000000, 0x00000000};

    for (size_t y = 0; y < firewood_size; y++) {
        for (size_t x = 0; x < firewood_size; x++) {
            Color c = Color::HEX_to_RGB(firewood_pixel[y * firewood_size + x]);
            firewood.set_pixel(x, y, c);
        }
    }

    return firewood;
}
