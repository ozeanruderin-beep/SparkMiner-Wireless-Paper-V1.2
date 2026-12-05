#ifndef __HT_E0213A367_H__
#define __HT_E0213A367_H__

// Heltec Wireless Paper V1.2 display driver.
// Controller/panel initialization and RAM transfer are based on Heltec's
// official HT_E0213A367.h example (SSD1682 / E0213A367-BW).

#include <HT_Display.h>
#include <SPI.h>

static SPIClass eInkV12SPI(HSPI);

class HT_E0213A367 : public ScreenDisplay {
private:
    uint8_t _rst;
    uint8_t _dc;
    int8_t _cs;
    int8_t _clk;
    int8_t _mosi;
    int8_t _miso;
    int8_t _busy;
    uint32_t _freq;
    uint8_t _buf[4096];
    SPISettings _spiSettings;
    bool _inverted = false;

public:
    HT_E0213A367(uint8_t rst, uint8_t dc, int8_t cs, int8_t busy,
                 int8_t sck, int8_t mosi, int8_t miso,
                 uint32_t freq = 6000000,
                 DISPLAY_GEOMETRY geometry = GEOMETRY_250_122) {
        setGeometry(geometry);
        _rst = rst;
        _dc = dc;
        _cs = cs;
        _busy = busy;
        _clk = sck;
        _mosi = mosi;
        _miso = miso;
        _freq = freq;
        displayType = E_INK;
    }

    bool connect() override {
        pinMode(_dc, OUTPUT);
        pinMode(_rst, OUTPUT);
        pinMode(_cs, OUTPUT);
        digitalWrite(_cs, HIGH);
        pinMode(_busy, INPUT_PULLUP);
        buffer = _buf;
        eInkV12SPI.begin(_clk, _miso, _mosi);
        _spiSettings = SPISettings(_freq, MSBFIRST, SPI_MODE0);
        digitalWrite(_rst, HIGH);
        delay(100);
        digitalWrite(_rst, LOW);
        delay(100);
        digitalWrite(_rst, HIGH);
        delay(100);
        return true;
    }

    void update(DISPLAY_BUFFER bufferType = BLACK_BUFFER) override {
        (void)bufferType;
        updateData(0x24);
    }

    // V1.2's published driver uses full refresh. Do not apply the V1.1 LUT.
    void setPartial() {}

    void setInverted(bool inverted) { _inverted = inverted; }

    void updateData(uint8_t address) {
        (void)address; // The official V1.2 example writes the black RAM at 0x24.
        sendCommand(0x3C);
        sendData(0x01); // White border waveform
        setRamArea();
        sendCommand(0x24);

        if (rotate_angle == ANGLE_180_DEGREE) {
            for (int x = 249; x >= 0; --x) {
                for (int y = 0; y < 16; ++y) {
                    uint8_t value;
                    if (y == 15) value = buffer[x + y * 256] >> 2;
                    else value = (buffer[x + y * 256] >> 2) |
                                 (buffer[x + (y + 1) * 256] << 6);
                    uint8_t reversed = 0;
                    for (int bit = 0; bit < 8; ++bit)
                        reversed |= ((value >> bit) & 1) << (7 - bit);
                    sendData(_inverted ? reversed : (uint8_t)~reversed);
                }
            }
        } else {
            for (int x = 0; x < 250; ++x) {
                for (int y = 15; y >= 0; --y) {
                    uint8_t value = (y == 0)
                        ? (uint8_t)(buffer[x + y * 256] << 6)
                        : (uint8_t)((buffer[x + y * 256] << 6) |
                                    (buffer[x + (y - 1) * 256] >> 2));
                    sendData(_inverted ? value : (uint8_t)~value);
                }
            }
        }
    }

    void display() override {
        sendCommand(0x22);
        sendData(0xF7);
        sendCommand(0x20);
        waitUntilIdle();
    }

private:
    int getBufferOffset() override { return 0; }
    void sendScreenRotateCommand() override {}

    void waitUntilIdle() {
        // Heltec's V1.2 example defines LOW as idle and HIGH as busy.
        while (digitalRead(_busy)) delay(10);
        delay(10);
    }

    void setRamArea() {
        sendCommand(0x11); // Data entry mode
        sendData(0x00);
        sendCommand(0x44);
        sendData(0x0F);
        sendData(0x00);
        sendCommand(0x45);
        sendData(0xF9);
        sendData(0x00);
        sendCommand(0x4E);
        sendData(0x0E);
        sendCommand(0x4F);
        sendData(0xF9);
    }

    void sendInitCommands() override {
        waitUntilIdle();
        sendCommand(0x12); // Software reset
        waitUntilIdle();
        sendCommand(0x01); // Driver output control
        sendData(0xF9);
        sendData(0x00);
        sendCommand(0x3C); // Border waveform
        sendData(0x01);
        sendCommand(0x18);
        sendData(0x80);
        sendCommand(0x37); // Waveform ID register
        sendData(0x40);
        sendData(0x80);
        sendData(0x03);
        sendData(0x0E);
        setRamArea();
        waitUntilIdle();
    }

    inline void sendCommand(uint8_t command) {
        digitalWrite(_dc, LOW);
        digitalWrite(_cs, LOW);
        eInkV12SPI.beginTransaction(_spiSettings);
        eInkV12SPI.transfer(command);
        eInkV12SPI.endTransaction();
        digitalWrite(_cs, HIGH);
        digitalWrite(_dc, HIGH);
    }

    void sendData(uint8_t data) {
        digitalWrite(_cs, LOW);
        eInkV12SPI.beginTransaction(_spiSettings);
        eInkV12SPI.transfer(data);
        eInkV12SPI.endTransaction();
        digitalWrite(_cs, HIGH);
    }
};

#endif // __HT_E0213A367_H__
