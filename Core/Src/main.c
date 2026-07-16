#include "main.h"
#include "oled.h"
#include "I2c driver.h"


int main(void)
{
	OLED_Init();

	OLED_ClearFrameBuffer();  // Clear STM32 Framebuffer
	OLED_UpdateScreen();      // Send 1024 zero bytes to OLED GDDRAM


    while(1)
    {
        Move_Buffer_ptr(0, 0);
        OLED_Write("HEllO_Keshav");
        OLED_UpdateScreen();
        Move_Buffer_ptr(1, 0);
        OLED_Write("HEllO_Keshav");
        Move_Buffer_ptr(2, 0);
        OLED_Write("HEllO_Keshav");
        Move_Buffer_ptr(3, 0);
        OLED_Write("HEllO_Keshav");
        Move_Buffer_ptr(4, 0);
        OLED_Write("HEllO_Keshav");
        Move_Buffer_ptr(5, 0);
        OLED_Write("HEllO_Keshav");
        Move_Buffer_ptr(6, 0);
        OLED_Write("HEllO_Keshav");
        Move_Buffer_ptr(7, 0);
        OLED_Write("HEllO_Keshav");
        OLED_UpdateScreen();
    }
}
