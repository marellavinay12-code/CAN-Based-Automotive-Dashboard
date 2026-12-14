
#ifndef ECU1_H
#define ECU1_H

#include <xc.h>
#include <stdint.h>


/* ==================== ADC CONFIGURATION ==================== */

#define CH4                         0x04


/* ==================== MATRIX KEYPAD CONFIGURATION ==================== */

#define MAX_ROW                     3
#define MAX_COL                     4

#define STATE_CHANGE                1
#define LEVEL_CHANGE                0

#define MATRIX_KEYPAD_PORT          PORTB

#define ROW3                        PORTBbits.RB7
#define ROW2                        PORTBbits.RB6
#define ROW1                        PORTBbits.RB5

#define COL4                        PORTBbits.RB4
#define COL3                        PORTBbits.RB3
#define COL2                        PORTBbits.RB2
#define COL1                        PORTBbits.RB1

#define MK_SW1                      1
#define MK_SW2                      2
#define MK_SW3                      3
#define MK_SW4                      4
#define MK_SW5                      5
#define MK_SW6                      6
#define MK_SW7                      7
#define MK_SW8                      8
#define MK_SW9                      9
#define MK_SW10                     10
#define MK_SW11                     11
#define MK_SW12                     12

#define ALL_RELEASED                0xFF


/* ==================== CLCD CONFIGURATION ==================== */

#define CLCD_PORT                   PORTD
#define CLCD_EN                     RC2
#define CLCD_RS                     RC1
#define CLCD_RW                     RC0
#define CLCD_BUSY                   RD7
#define PORT_DIR                    TRISD7

#define HI                          1
#define LO                          0

#define INPUT                       0xFF
#define OUTPUT                      0x00

#define DATA_COMMAND                1
#define INSTRUCTION_COMMAND         0

#define LINE1(x)                    (0x80 + (x))
#define LINE2(x)                    (0xC0 + (x))

#define TWO_LINE_5x8_MATRIX_8_BIT   clcd_write(0x38, INSTRUCTION_COMMAND)
#define CLEAR_DISP_SCREEN           clcd_write(0x01, INSTRUCTION_COMMAND)
#define CURSOR_HOME                 clcd_write(0x02, INSTRUCTION_COMMAND)
#define DISP_ON_AND_CURSOR_OFF      clcd_write(0x0C, INSTRUCTION_COMMAND)

#define EIGHT_BIT_MODE              0x33


/* ==================== OSCILLATOR CONFIGURATION ==================== */

#define _XTAL_FREQ                  20000000UL


/* ==================== FUNCTION PROTOTYPES ==================== */

/* Initialization */
void init_config(void);
void init_adc(void);
void init_matrix_keypad(void);
void init_clcd(void);
void init_can(void);

/* ADC */
unsigned short read_adc(unsigned char channel);

/* Matrix Keypad */
unsigned char scan_key(void);
unsigned char read_switches(unsigned char detection_type);

/* Application Functions */
void get_speed(void);
void get_gear(void);

/* CLCD */
void clcd_write(unsigned char byte, unsigned char control_bit);
void clcd_print(const unsigned char *data, unsigned char addr);


/* ==================== CAN CONFIGURATION ==================== */

/* ECAN Mode and FIFO Definitions */

#define F_ECAN_MODE2_FP             (CANCON & 0x0F)

#define F_ECANFIFO_0                RXB0CONbits.RXFUL
#define F_ECANFIFO_1                RXB1CONbits.RXFUL
#define F_ECANFIFO_2                B0CONbits.RXFUL
#define F_ECANFIFO_3                B1CONbits.RXFUL
#define F_ECANFIFO_4                B2CONbits.RXFUL
#define F_ECANFIFO_5                B3CONbits.RXFUL
#define F_ECANFIFO_6                B4CONbits.RXFUL
#define F_ECANFIFO_7                B5CONbits.RXFUL


/* CAN Operation Mode */

#define CAN_SET_OPERATION_MODE_NO_WAIT(mode) \
{                                             \
    CANCON &= 0x1F;                           \
    CANCON |= (mode);                         \
}


/* CAN Buffer Byte Positions */

#define EIDH                        0
#define EIDL                        1
#define SIDH                        2
#define SIDL                        3
#define DLC                         4

#define D0                          5
#define D1                          6
#define D2                          7
#define D3                          8
#define D4                          9
#define D5                          10
#define D6                          11
#define D7                          12


/* CAN Function Prototypes */

void can_transmit(uint16_t msg_id, const uint8_t *data, uint8_t len);
void can_receive(uint16_t *msg_id, uint8_t *data, uint8_t *len);


/* CAN Message Identifiers */

//#define SPEED_MSG_ID                0x10
//#define GEAR_MSG_ID                 0x20
//#define RPM_MSG_ID                  0x30
//#define ENG_TEMP_MSG_ID             0x40
//#define INDICATOR_MSG_ID            0x50


#endif
