#ifndef ECU1_H
#define ECU1_H

#include <xc.h> 

#define     CH4		0x04

#define     MAX_ROW				3
#define     MAX_COL				4

#define     STATE_CHANGE				1
#define     LEVEL_CHANGE				0

#define     MATRIX_KEYPAD_PORT			PORTB
#define     ROW3					PORTBbits.RB7
#define     ROW2					PORTBbits.RB6
#define     ROW1					PORTBbits.RB5
#define     COL4					PORTBbits.RB4
#define     COL3					PORTBbits.RB3
#define     COL2					PORTBbits.RB2
#define     COL1					PORTBbits.RB1


#define     MK_SW1					1
#define     MK_SW2					2
#define     MK_SW3					3
#define     MK_SW4					4
#define     MK_SW5					5
#define     MK_SW6					6
#define     MK_SW7					7
#define     MK_SW8					8
#define     MK_SW9					9
#define     MK_SW10                 10
#define     MK_SW11                 11
#define     MK_SW12                 12

#define ALL_RELEASED	0xFF

#define CLCD_PORT			PORTD
#define CLCD_EN				RC2
#define CLCD_RS				RC1
#define CLCD_RW				RC0
#define CLCD_BUSY			RD7
#define PORT_DIR			TRISD7


#define HI						1
#define LO						0

#define INPUT											0xFF
#define OUTPUT											0x00

#define DATA_COMMAND									1
#define INSTRUCTION_COMMAND								0

#define _XTAL_FREQ                                  20000000UL

#define LINE1(x)									(0x80 + (x))
#define LINE2(x)									(0xC0 + (x))

#define TWO_LINE_5x8_MATRIX_8_BIT					clcd_write(0x38, INSTRUCTION_COMMAND)

#define CLEAR_DISP_SCREEN				                clcd_write(0x01, INSTRUCTION_COMMAND)

#define CURSOR_HOME							clcd_write(0x02, INSTRUCTION_COMMAND)

#define DISP_ON_AND_CURSOR_OFF						clcd_write(0x0C, INSTRUCTION_COMMAND)

#define EIGHT_BIT_MODE   0x33


void init_config(void);

void init_adc(void);

unsigned short read_adc(unsigned char channel);

void init_matrix_keypad(void);

unsigned char scan_key(void);

unsigned char read_switches(unsigned char detection_type);

void get_speed(void);

void get_gear(void);

void init_clcd(void);

void clcd_write(unsigned char byte, unsigned char control_bit);

void clcd_print(const unsigned char *data, unsigned char addr);


#endif