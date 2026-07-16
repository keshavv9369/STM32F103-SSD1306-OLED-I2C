#ifndef OLED_H_
#define OLED_H_

#include "stm32f103xb.h"

/*==========================================================
 * SSD1306 I2C ADDRESS
 *=========================================================*/
#define OLED_I2C_ADDRESS                 0x3C

/*==========================================================
 * SSD1306 CONTROL BYTES
 *=========================================================*/
#define OLED_CONTROL_COMMAND             0x00
#define OLED_CONTROL_DATA                0x40

/*==========================================================
 * DISPLAY CONTROL
 *=========================================================*/
#define OLED_DISPLAY_OFF                 0xAE
#define OLED_DISPLAY_ON                  0xAF
#define OLED_DISPLAY_RESUME_RAM          0xA4
#define OLED_DISPLAY_ALL_ON              0xA5
#define OLED_DISPLAY_NORMAL              0xA6
#define OLED_DISPLAY_INVERT              0xA7

/*==========================================================
 * MEMORY ADDRESSING
 *=========================================================*/
#define OLED_SET_MEMORY_MODE             0x20
#define OLED_SET_COLUMN_ADDRESS          0x21
#define OLED_SET_PAGE_ADDRESS            0x22

/*==========================================================
 * PAGE ADDRESS COMMANDS
 *=========================================================*/
#define OLED_PAGE_0                      0xB0
#define OLED_PAGE_1                      0xB1
#define OLED_PAGE_2                      0xB2
#define OLED_PAGE_3                      0xB3
#define OLED_PAGE_4                      0xB4
#define OLED_PAGE_5                      0xB5
#define OLED_PAGE_6                      0xB6
#define OLED_PAGE_7                      0xB7

/*==========================================================
 * DISPLAY CONFIGURATION
 *=========================================================*/
#define OLED_SET_START_LINE              0x40
#define OLED_SET_CONTRAST                0x81
#define OLED_SEGMENT_REMAP               0xA1
#define OLED_SET_MULTIPLEX_RATIO         0xA8
#define OLED_COM_SCAN_DEC                0xC8
#define OLED_SET_DISPLAY_OFFSET          0xD3
#define OLED_SET_DISPLAY_CLOCK_DIV       0xD5
#define OLED_SET_PRECHARGE_PERIOD        0xD9
#define OLED_SET_COM_PINS_CONFIG         0xDA
#define OLED_SET_VCOMH_LEVEL             0xDB
#define OLED_SET_CHARGE_PUMP             0x8D

/*==========================================================
 * SCROLLING
 *=========================================================*/
#define OLED_SCROLL_RIGHT                0x26
#define OLED_SCROLL_LEFT                 0x27
#define OLED_SCROLL_VERTICAL_RIGHT       0x29
#define OLED_SCROLL_VERTICAL_LEFT        0x2A
#define OLED_SCROLL_DEACTIVATE           0x2E
#define OLED_SCROLL_ACTIVATE             0x2F

/*==========================================================
 * MEMORY ADDRESSING MODES
 *=========================================================*/
#define OLED_HORIZONTAL_ADDRESSING       0x00
#define OLED_VERTICAL_ADDRESSING         0x01
#define OLED_PAGE_ADDRESSING             0x02

/*==========================================================
 * OLED FRAME BUFFER
 *=========================================================*/
extern uint8_t OLED_FrameBuffer[1024];

/*==========================================================
 * FUNCTION PROTOTYPES
 *=========================================================*/
void OLED_Init(void);

void OLED_SendCommand_V1(uint8_t command);
void OLED_SendCommand_V2(uint8_t command, uint8_t value);
void OLED_SendCommand_V3(uint8_t command, uint8_t value1, uint8_t value2);

void OLED_SendData(const uint8_t *buffer);

void OLED_SetCursor(uint8_t page, uint8_t column);

void OLED_ClearFrameBuffer(void);
void OLED_UpdateScreen(void);

const uint8_t *Font5x7_add(char c);

void OLED_Write(char *ptr);

void Move_Buffer_ptr(uint8_t page, uint8_t column);

#endif /* OLED_H_ */
