/*
 * File:        main.c
 * Author:      Vikee Salunkhe
 * Created on:  26 June, 2026, 11:32 AM
 *
 * Project:     Microwave Oven
 */


#include <xc.h>
#include "main.h"
#pragma config WDTE = OFF
unsigned char operation = 0;


static void init_config(void) {

    FAN_DDR    = 0;   // RC2 as output
    FAN        = 0;   // fan off initially
    BUZZER_DDR = 0;   // RC1 as output
    BUZZER     = 0;   // buzzer off initially

    init_clcd();
    init_matrix_keypad();
    init_i2c(100000);
    init_timer0();

    GIE = 1;


}

void main(void) {
    init_config();
    
    display_powerON();  //oven power on display (initially)
    
    unsigned char key;

    while (1) {
        
        key = read_matrix_keypad(STATE);
        
        if(operation == 0)
        {
            dashboard(key);          
        }
        else if (operation == 1)
        {
            set_micro_time(key);    //set time display
        }
        else if (operation == 2)  
        {
            operations_menu(key);   //run mode 
        }        
        else if (operation == 3)  
        {
            set_temp(key);          //set temp display
        }        
        else if (operation == 4)  
        {
            pre_heating();          // wating for pre heating display
        } 
    }
    return;
}
