/*
 * File:   main.c
 * Author: skyler
 *
 * Created on February 5, 2026, 12:45 PM
 */

#pragma config OSC = IRCIO
#pragma config MCLRE = ON
#pragma config LVP = OFF
#pragma config WDTEN = OFF

#include <xc.h>

#define _XTAL_FREQ 4000000


//XOR LED on/off
void __interrupt(low_priority) led_isr(){
    //Clear INTxIF x = 0
    INTCONbits.INT0IF = 0;
            
    //XOR RA
    PORTAbits.RA0 ^= 1;
    PORTDbits.RD1 ^= 1;
}

void main(void) {
    //Enable RA as output
    TRISAbits.RA0 = 0;
    TRISDbits.RD1 = 0;
    TRISDbits.RD2 = 0; // added for debug LED
    
    //Set both low
    PORTAbits.RA0 = 0;
    PORTDbits.RD1 = 0;
    
    //Enable external interrupts on INT0
    INTCONbits.PEIE = 1;
    INTCONbits.INT0IE = 1;
    INTCON2bits.INTEDG0 = 1;
    
    //disable priority interrupts
    RCONbits.IPEN = 0;
    
    //Enable all interrupts after configuration of INT0
    INTCONbits.GIE = 1;
    
    //Blink RD2 for debug
    while(1){
        PORTDbits.RD2 = 1;
        __delay_ms(5);

        PORTDbits.RD2 = 0;
        __delay_ms(5);
    }
    return;
}
