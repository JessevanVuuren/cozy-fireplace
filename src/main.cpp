#include <Arduino.h>
#include <SSD1351.h>

#define OLED_DC GPIO_NUM_16
#define OLED_CS GPIO_NUM_0
#define OLED_RST GPIO_NUM_4
#define FEED_BUTTON GPIO_NUM_13

#define CLOCK_SPEED 20000000
#define MICRO_IN_SEC 1000000
#define SEC_IN_MICRO 0.000001

constexpr int WIDTH = SSD1351_WIDTH;
constexpr int HEIGHT = SSD1351_HEIGHT;

#define SPRINT(s) \
    Serial.println(s);

#define SPRINT_V(s, x) \
    Serial.print(s);   \
    Serial.println(x);

SSD1351 driver(OLED_CS, OLED_DC, OLED_RST, CLOCK_SPEED, ColorLevel::BIT_18);


void setup() {
    Serial.begin(115200);

    driver.start();

    driver.render();
}

void loop() {
    SPRINT("Filling buffer with white color");
    driver.fill_buffer(1.0, 1.0, 1.0);
    driver.render();
}