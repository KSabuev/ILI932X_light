#ifndef ILI932X_light_H_
#define ILI932X_light_H_

#include "GFX_light.h"

class ILI932X_light : public GFX_light {
public:
    ILI932X_light();

    void     reset(void);
    void     begin();
    void     writeCmdData(uint16_t cmd, uint16_t dat);
	int16_t  readGRAM(int16_t x, int16_t y, uint16_t *block, int16_t w, int16_t h);
    
    virtual void     drawPixel(int16_t x, int16_t y, uint16_t color);
    virtual void     fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
    virtual void     drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) { fillRect(x, y, 1, h, color); }
    virtual void     drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) { fillRect(x, y, w, 1, color); }
    virtual void     fillScreen(uint16_t color) { fillRect(0, 0, _width, _height, color); }
    virtual void     setRotation(uint8_t r);
    virtual void     invertDisplay(boolean i);

    void     setAddrWindow(int16_t x, int16_t y, int16_t x1, int16_t y1);
    void     pushColors(uint8_t *block, int16_t n, bool first);
    void     pushColors(const uint8_t *block, int16_t n, bool first);
    void     vertScroll(int16_t offset);

private:
    uint16_t _lcd_rev, _lcd_capable, _lcd_madctl;
    uint16_t _MC, _MP, _MW, _SC, _EC, _SP, _EP;
    
    void initControlPins();
};

#endif
