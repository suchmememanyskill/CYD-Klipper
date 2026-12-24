#include <cstdint>
#include <cstdio>

#include "SPI.h"

SPIClass SPI(FSPI);

long map(long value, long in_min, long in_max, long out_min, long out_max)
{
    return (value - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

#define constrain(value, low, high) ((value) < (low) ? (low) : ((value) > (high) ? (high) : (value)))
#define CYD_BOARD_JC4827W543R_I
#include "../../src/core/device/ESP32-JC4827W543C_touch.h"

bool check_point(int x, int y, int expected_x, int expected_y)
{
    ts.point = {x, y, 500};
    ts.pressed = true;
    if (!touch_has_signal() || !touch_touched() ||
        touch_last_x != expected_x || touch_last_y != expected_y) {
        std::printf("FAIL: raw (%d,%d) -> (%d,%d), expected (%d,%d)\n",
                    x, y, touch_last_x, touch_last_y, expected_x, expected_y);
        return false;
    }
    return true;
}

int main()
{
    touch_init(480, 272, 0);
    if (!ts.used_spi || ts.used_spi->bus != HSPI || ts.used_spi->clock != 12 ||
        ts.used_spi->miso != 13 || ts.used_spi->mosi != 11 ||
        ts.used_spi->cs != 38 || ts.rotation != 0) {
        std::puts("FAIL: incorrect touch SPI configuration");
        return 1;
    }
    if (!check_point(230, 3750, 0, 0) ||
        !check_point(3860, 290, 479, 271) ||
        !check_point(0, 4095, 0, 0) ||
        !check_point(4095, 0, 479, 271)) return 1;

    touch_map_x1 = -1;
    touch_init(480, 272, 2);
    if (!check_point(230, 3750, 479, 271) ||
        !check_point(3860, 290, 0, 0) ||
        !check_point(0, 4095, 479, 271) ||
        !check_point(4095, 0, 0, 0)) return 1;

    ts.pressed = false;
    if (touch_has_signal() || touch_touched()) {
        std::puts("FAIL: released touch reported as pressed");
        return 1;
    }

    std::puts("PASS: JC4827W543R_I touch mapping and SPI");
}
