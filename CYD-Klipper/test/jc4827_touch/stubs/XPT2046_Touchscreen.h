#pragma once

#include "SPI.h"

struct TS_Point {
    int x, y, z;
};

class XPT2046_Touchscreen {
public:
    XPT2046_Touchscreen(int, int) {}

    bool begin(SPIClass &spi = SPI)
    {
        used_spi = &spi;
        spi.begin();
        return true;
    }

    void setRotation(int rotation) { this->rotation = rotation; }
    bool tirqTouched() { return pressed; }
    bool touched() { return pressed; }
    TS_Point getPoint() { return point; }

    SPIClass *used_spi = nullptr;
    int rotation = -1;
    bool pressed = false;
    TS_Point point = {0, 0, 0};
};
