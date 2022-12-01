#include "mcc_generated_files/mcc.h"

void cmd(uint8_t c) {
    RS_SetLow();
    LATC = c;
    EN_SetHigh();
    __delay_us(1);
    EN_SetLow();
    LATC = 0;
    /* we need some delay here, going too fast will cause 
     * commands to not work due to rising EN during last command time. 
     * this is way bigger than ds spec tho to be safe */
    __delay_us(20);
}

void d(uint8_t c) {
    RS_SetHigh();
    LATC = c;
    EN_SetHigh();
    __delay_us(1);
    EN_SetLow();
    LATC = 0;
    RS_SetLow();
    __delay_us(20);
}

void init_lcd(void) {
    __delay_ms(50);
    /* note, the spreadsheet explains what it internally inits - 
     * on ST7066 ds page 20 (or 'Reset Function')
     * the internet at large seems to think you need to repeat it/do it
     * yourself. you do not, below will work 100% of the time
     * as long as you hit stable voltage + the *built in init* time
     * within the delay above. be conservative  */
#if 0
    /*  */
    cmd(0b00110000); /* function set: 8 bit mode, 1 lines, 5x8 font*/
    /* clown datasheet has typo for display off in 8 bit section, has fc */
    cmd(0b00001000); /* display off, cursor off, blink off */
    cmd(0b00000001); /* clear display */
    cmd(0b00000110); /* entry mode set, inc + shift cursor, no scroll */
#endif
    /* we need to function set again for 2 line mode */
    cmd(0b00111000); /* function set: 8 bit mode, 2 lines, 5x8 font*/
    cmd(0b00001111); /* display on, cursor , blink */
    
    /* not strictly needed, but if we hot-reinit make sure we return */
    cmd(0b1);
}

void main(void) {
    SYSTEM_Initialize();
    INTERRUPT_GlobalInterruptEnable();
    RS_SetLow();
    EN_SetLow();
    PORTC = 0x00;

    init_lcd();
    
    while (1) {
//        for (uint8_t i = 0; i < 128; ++i) {
//            d(i);
//            __delay_ms(250);
//        }
        
        /*
        d(c++);
        if (++counter > 16) {
            //cmd(0b1);
            counter = 0;
        }
        if (c > 'z') {
            c = 'a';
        }*/
    }
}
