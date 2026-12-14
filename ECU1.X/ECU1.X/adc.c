
#include "header.h"

void init_adc(void)
{
	/* Selecting right justified ADRES Registers order */
    TRISA = TRISA | 0x20;
    
    ADCON1 = 0x0A;
    
	ADFM = 1;

	/* 
	  Acqusition time selection bits 
	  Set for 4 Tad
	 */
	ACQT2 = 0;
	ACQT1 = 1;
	ACQT0 = 0;

	/*
	  Selecting the conversion clock of Fosc / 32 -> 1.6usecs -> 1Tad
	  Our device frequency is 20 MHz
	 */
	ADCS0 = 0;
	ADCS1 = 1;
	ADCS2 = 0;

	/* Stop the conversion to start with */
	GODONE = 0;

	

	/* Voltage reference bit as VSS */
	VCFG1 = 0;
	/* Voltage reference bit as VDD */
	VCFG0 = 0;

	/* Just clearing the ADRESH & ADRESL registers, for time pass */
	ADRESH = 0;
	ADRESL = 0;

	/* Turn ON the ADC module */
	ADON = 1;
}

unsigned short read_adc(unsigned char channel)
{
	unsigned short reg_val;

	/*select the channel*/
	ADCON0 = (ADCON0 & 0xC3) | (channel << 2);

	/* Start the conversion */
	GO = 1;
	while (GO);
	reg_val = ((unsigned short)ADRESH << 8) | ADRESL;

	return reg_val;
}

void init_clcd()
{
    TRISD = 0;
    TRISC = TRISC & 0xF8;
    
    CLCD_RW = LO;
    
    __delay_ms(30);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND	);
    __delay_us(41);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND	);
    __delay_us(10);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND	);
    __delay_us(1); 
    
    CURSOR_HOME;
    __delay_us(10);
    
    TWO_LINE_5x8_MATRIX_8_BIT;
    __delay_us(10);
    
    DISP_ON_AND_CURSOR_OFF;
    __delay_us(50);
    
    CLEAR_DISP_SCREEN;
    __delay_us(10);
}

void clcd_write(unsigned char byte, unsigned char control_bit)
{
	CLCD_RS = control_bit;
	CLCD_PORT = byte;

	/* Should be atleast 200ns */
	CLCD_EN = HI;
	CLCD_EN = LO;

	PORT_DIR = INPUT;
	CLCD_RW = HI;
	CLCD_RS = INSTRUCTION_COMMAND;

	do
	{
		CLCD_EN = HI;
		CLCD_EN = LO;
	} while (CLCD_BUSY);

	CLCD_RW = LO;
	PORT_DIR = OUTPUT;
}

/*void clcd_write(unsigned char byte, unsigned char control_bit)
{
    unsigned char busy;

    TRISD = OUTPUT;

    CLCD_RS = control_bit;
    CLCD_RW = LO;
    CLCD_PORT = byte;

    CLCD_EN = HI;
    __delay_us(1);
    CLCD_EN = LO;

    TRISD = INPUT;
    CLCD_RW = HI;
    CLCD_RS = INSTRUCTION_COMMAND;

    do
    {
        CLCD_EN = HI;
        __delay_us(1);
        busy = CLCD_BUSY;
        CLCD_EN = LO;
        __delay_us(1);

    } while (busy);

    CLCD_RW = LO;
    TRISD = OUTPUT;
}*/

void clcd_print(const unsigned char *data, unsigned char addr)
{
	clcd_write(addr, INSTRUCTION_COMMAND);
	while (*data != '\0')
	{
		clcd_write(*data++, DATA_COMMAND);
	}
}

//void clcd_putch(const unsigned char data, unsigned char addr)
//{
//	clcd_write(addr, INSTRUCTION_COMMAND);
//	clcd_write(data, DATA_COMMAND);
//}