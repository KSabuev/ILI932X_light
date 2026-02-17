#include "ILI932X_light.h"

#define RD_LOW      (PORTC &= ~_BV(0))
#define RD_HIGH     (PORTC |=  _BV(0))
#define WR_LOW      (PORTC &= ~_BV(1))
#define WR_HIGH     (PORTC |=  _BV(1))
#define CD_COMMAND  (PORTC &= ~_BV(2))
#define CD_DATA     (PORTC |=  _BV(2))
#define CS_LOW      (PORTC &= ~_BV(3))
#define CS_HIGH     (PORTC |=  _BV(3))
#define RESET_LOW   (PORTC &= ~_BV(4))
#define RESET_HIGH  (PORTC |=  _BV(4))

#define INIT_PORTB_DATA    (DDRB |= _BV(0) | _BV(1))
#define INIT_PORTD_DATA    (DDRD |= 0xFC)
#define INIT_PORTC_CONTROL (DDRC |= _BV(0) | _BV(1) | _BV(2) | _BV(3) | _BV(4))
#define SET_PORTC_HIGH     (RD_HIGH, WR_HIGH, CD_DATA, CS_HIGH, RESET_HIGH)

#define WR_STROBE {WR_LOW; WR_HIGH;}   
#define RD_STROBE (RD_HIGH, RD_LOW, RD_LOW, RD_LOW)    

#define WRITE_CMD(x)  { CD_COMMAND; write16(x); }
#define WRITE_DATA(x) { CD_DATA; write16(x); }

#define READ_BGR     (1<<2)
#define READ_LOWHIGH (1<<3)
#define INVERT_GS    (1<<8)
#define INVERT_SS    (1<<9)
#define INVERT_RGB   (1<<11)
#define REV_SCREEN   (1<<12)

static inline void write_8(uint8_t x)
{
    PORTB = (PORTB & 0xFC) | (x & 0x03);
    PORTD = (PORTD & 0x03) | (x & 0xFC);
}

static inline uint8_t read_8(void)
{
    return (PINB & 0x03) | (PIND & 0xFC);
}

static inline void setWriteDir(void)
{
    DDRB |= 0x03;
    DDRD |= 0xFC;
}

static inline void setReadDir(void)
{
    DDRB &= ~0x03;
    DDRD &= ~0xFC;
}

static inline void write8(uint8_t x)
{
    write_8(x);
    WR_STROBE;
}

static inline void write16(uint16_t x)
{
    write8(x >> 8);
    write8(x);
}

static inline uint8_t READ_8(void)
{
    uint8_t v;
    RD_STROBE;
    v = read_8();
    RD_HIGH;
    return v;
}

static inline uint16_t READ_16(void)
{
    return (READ_8() << 8) | READ_8();
}

ILI932X_light::ILI932X_light():GFX_light(240, 320){}

void ILI932X_light::begin()
{
    reset();
    
    _lcd_capable = REV_SCREEN | READ_BGR;
    
    writeCmdData(0x00E5, 0x8000);
    writeCmdData(0x0001, 0x0100);
    writeCmdData(0x0002, 0x0700);
    writeCmdData(0x0003, 0x1030);
    writeCmdData(0x0008, 0x0202);
    writeCmdData(0x0010, 0x17B0);
    writeCmdData(0x0011, 0x0007);
    writeCmdData(0x0012, 0x013A);
    writeCmdData(0x0013, 0x1A00);
    writeCmdData(0x0029, 0x000C);
    writeCmdData(0x0030, 0x0000);
    writeCmdData(0x0031, 0x0505);
    writeCmdData(0x0032, 0x0004);
    writeCmdData(0x0035, 0x0006);
    writeCmdData(0x0036, 0x0707);
    writeCmdData(0x0037, 0x0105);
    writeCmdData(0x0038, 0x0002);
    writeCmdData(0x0039, 0x0707);
    writeCmdData(0x003C, 0x0704);
    writeCmdData(0x003D, 0x0807);
    writeCmdData(0x0050, 0x0000);
    writeCmdData(0x0051, 0x00EF);
    writeCmdData(0x0052, 0x0000);
    writeCmdData(0x0053, 0x013F);
    writeCmdData(0x0060, 0xA700);
    writeCmdData(0x0061, 0x0001);
    writeCmdData(0x006A, 0x0000);
    writeCmdData(0x0090, 0x0010);
    writeCmdData(0x0093, 0x0003);
    writeCmdData(0x0095, 0x0110);
    writeCmdData(0x0007, 0x0173);
    
    delay(50);
    
    _lcd_rev = (_lcd_capable & REV_SCREEN) ? 1 : 0;
    setRotation(0);
    invertDisplay(false);
}

void ILI932X_light::initControlPins()
{
    INIT_PORTB_DATA;
    INIT_PORTD_DATA;
    INIT_PORTC_CONTROL;
    SET_PORTC_HIGH;
    delay(50);
}

void ILI932X_light::reset(void)
{
    initControlPins();
    RESET_LOW;
    delay(100);
    RESET_HIGH;
    delay(100);
}

void ILI932X_light::writeCmdData(uint16_t cmd, uint16_t dat)
{
    CS_LOW;
    WRITE_CMD(cmd);
    WRITE_DATA(dat);
    CS_HIGH;
}

static uint16_t read16bits(void)
{
    return (READ_8() << 8) | READ_8();
}

int16_t ILI932X_light::readGRAM(int16_t x, int16_t y, uint16_t *block, int16_t w, int16_t h)
{
    int16_t n = w * h;
    setAddrWindow(x, y, x + w - 1, y + h - 1);
    
    CS_LOW;
    WRITE_CMD(_MW);
    setReadDir();
    CD_DATA;
    
    uint16_t dummy = READ_16();
    (void)dummy;
    
    while (n-- > 0) {
        uint16_t color = READ_16();
        if (_lcd_capable & READ_LOWHIGH)
            color = (color >> 8) | (color << 8);
        if (_lcd_capable & READ_BGR)
            color = (color & 0x07E0) | (color >> 11) | (color << 11);
        *block++ = color;
    }
    
    RD_HIGH;
    CS_HIGH;
    setWriteDir();  
    
    return 0;
}

void ILI932X_light::setRotation(uint8_t r)
{
    rotation = r & 3;
    _width = (rotation & 1) ? HEIGHT : WIDTH;
    _height = (rotation & 1) ? WIDTH : HEIGHT;
    
    static const uint8_t madctl_values[] = {0x48, 0x28, 0x98, 0xF8};
    uint8_t val = madctl_values[rotation];
    
    if (_lcd_capable & INVERT_GS) val ^= 0x80;
    if (_lcd_capable & INVERT_SS) val ^= 0x40;
    if (_lcd_capable & INVERT_RGB) val ^= 0x08;
    
    _MC = 0x20; _MP = 0x21; _MW = 0x22;
    _SC = 0x50; _EC = 0x51; _SP = 0x52; _EP = 0x53;
    
    writeCmdData(0x60, (val & 0x80 ? 0x8000 : 0) | 0x2700);
    writeCmdData(0x01, (val & 0x40 ? 0x0100 : 0));
    
    uint16_t entry_mode = 0x0030;
    if (val & 0x20) entry_mode |= 0x0008;
    if (val & 0x08) entry_mode |= 0x1000;
    
    writeCmdData(0x03, entry_mode);
    _lcd_madctl = entry_mode;
    
    if (rotation & 1) {
        uint16_t tmp;
        tmp = _MC; _MC = _MP; _MP = tmp;
        tmp = _SC; _SC = _SP; _SP = tmp;
        tmp = _EC; _EC = _EP; _EP = tmp;
    }
    
    setAddrWindow(0, 0, width() - 1, height() - 1);
    vertScroll(0);
}

void ILI932X_light::drawPixel(int16_t x, int16_t y, uint16_t color)
{
    if ((uint16_t)x >= (uint16_t)width() || (uint16_t)y >= (uint16_t)height())
        return;
    
    CS_LOW;
    WRITE_CMD(_MC); WRITE_DATA(x);
    WRITE_CMD(_MP); WRITE_DATA(y);
    WRITE_CMD(_MW); WRITE_DATA(color);
    CS_HIGH;
}

void ILI932X_light::setAddrWindow(int16_t x, int16_t y, int16_t x1, int16_t y1)
{
    CS_LOW;
    WRITE_CMD(_MC); WRITE_DATA(x);
    WRITE_CMD(_MP); WRITE_DATA(y);
    WRITE_CMD(_SC); WRITE_DATA(x);
    WRITE_CMD(_SP); WRITE_DATA(y);
    WRITE_CMD(_EC); WRITE_DATA(x1);
    WRITE_CMD(_EP); WRITE_DATA(y1);
    CS_HIGH;
}

void ILI932X_light::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color)
{
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x >= width() || y >= height() || w <= 0 || h <= 0) return;
    
    int16_t x2 = x + w - 1; if (x2 >= width()) x2 = width() - 1;
    int16_t y2 = y + h - 1; if (y2 >= height()) y2 = height() - 1;
    
    setAddrWindow(x, y, x2, y2);
    
    CS_LOW; WRITE_CMD(_MW); CD_DATA;
    
    uint32_t pixels = ((uint32_t)w * h);
    
    while (pixels >= 8) {
        write16(color); write16(color); write16(color); write16(color);
        write16(color); write16(color); write16(color); write16(color);
        pixels -= 8;
    }
    while (pixels--) write16(color);
    
    CS_HIGH;
    setAddrWindow(0, 0, width()-1, height()-1);
}

void ILI932X_light::pushColors(uint8_t *block, int16_t n, bool first)
{
    CS_LOW;
    if (first) WRITE_CMD(_MW);
    CD_DATA;
    while (n--) {
        write16((block[1] << 8) | block[0]);
        block += 2;
    }
    CS_HIGH;
}

void ILI932X_light::pushColors(const uint8_t * block, int16_t n, bool first)
{
    CS_LOW;
    if (first) WRITE_CMD(_MW);
    CD_DATA;
    while (n-- > 0) {
        write16((pgm_read_byte(block++) | (pgm_read_byte(block++) << 8)));
    }
    CS_HIGH;
}

void ILI932X_light::vertScroll(int16_t offset)
{
    if (offset < -HEIGHT || offset >= HEIGHT) {
        offset = 0;
    }
    
    int16_t vsp = (offset < 0) ? offset + HEIGHT : offset;
    
    writeCmdData(0x61, 0x0002 | _lcd_rev);
    writeCmdData(0x6A, vsp);
}

void ILI932X_light::invertDisplay(boolean i)
{
    writeCmdData(0x61, ((_lcd_capable & REV_SCREEN) != 0) ^ i);
}