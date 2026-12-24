#pragma once

#define FSPI 0
#define HSPI 1

class SPIClass {
public:
    explicit SPIClass(int bus) : bus(bus) {}

    void begin(int clock = -1, int miso = -1, int mosi = -1, int cs = -1)
    {
        if (started) return;
        this->clock = clock;
        this->miso = miso;
        this->mosi = mosi;
        this->cs = cs;
        started = true;
    }

    int bus;
    int clock = -1, miso = -1, mosi = -1, cs = -1;
    bool started = false;
};

extern SPIClass SPI;
