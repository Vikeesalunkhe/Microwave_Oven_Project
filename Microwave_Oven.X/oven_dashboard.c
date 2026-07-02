
#include <xc.h>
#include "main.h"

unsigned long int delay = 0;
extern char operation;

// initial Power on display
void display_powerON(){
    char i = 0;
   
    for (; i < 16; i++)
    {
        clcd_putch(0xFF, LINE1(i));
        for (; delay < 10000; delay++);
        delay = 0;
    }
    clcd_print("  Powering ON  ", LINE2(0));
    clcd_print(" Microwave Oven ", LINE3(0));
    i = 0;
    for (; i < 16; i++)
    {
        clcd_putch(0xFF, LINE4(i));
        for (; delay < 10000; delay++);
        delay = 0;
    }
    for (; delay < 200000; delay++);
    delay = 0;
    
    clcd_clear();
}



// CLER CLCD display function
void clcd_clear()
{    
    clcd_print("                ", LINE1(0));
    clcd_print("                ", LINE2(0));
    clcd_print("                ", LINE3(0));
    clcd_print("                ", LINE4(0));    
}


static unsigned int  last_sec    = 0;
static unsigned char entry_state = 0;
static unsigned char digit_count = 0;
char time[6] = {"00:00"};
char *menu[] = {"1. Micro", "2. Grill", "3. Convection", "4. Start"};

void dashboard(unsigned char key)
{
    clcd_print(menu[0], LINE1(0));
    clcd_print(menu[1], LINE2(0));
    clcd_print(menu[2], LINE3(0));
    clcd_print(menu[3], LINE4(0));
    
    if (key == 1){                                 //Micro mode
        clcd_clear();
        clcd_print("  Power = 900 W  ", LINE2(0));
        for (; delay < 200000; delay++);
        delay = 0;
        clcd_clear();
        time[0]='0'; time[1]='0'; time[3]='0'; time[4]='0';      //reset time
        entry_state = 0; digit_count = 0;
        operation = 1;
    }
    else if (key == 2){                            //Grill Mode
        clcd_clear();
        time[0]='0'; time[1]='0'; time[3]='0'; time[4]='0';     //reset time
        entry_state = 0; digit_count = 0;
        operation = 1;
    } 
    else if (key == 3){                            //Convection Mode
        clcd_clear();
        operation = 3;
    }
    else if (key == 4){                            //Quick Start - 30 sec default
        total_seconds = 30;
        last_sec      = sec;
        run_state     = 1;
        clcd_clear();
        operation = 2;
    }
}

unsigned int sec = 0;
unsigned int total_seconds = 0;
unsigned char run_state = 0;
unsigned int tick_count = 0;
void set_micro_time(unsigned char key)
{
    clcd_print("SET TIME <MM:SS>", LINE1(0));
    clcd_print("TIME : ", LINE2(0));
    clcd_print(time, LINE2(7));
    clcd_print("                ", LINE3(0));
    clcd_print("*:CLEAR #:ENTER ", LINE4(0));

    if (key <= 9)  // digit 0-9
    {
        if (entry_state == 0)  // entering SS
        {
            if (digit_count == 0)
            {
                time[4] = key + '0';          // first digit 
                digit_count = 1;
            }
            else
            {
                time[3] = time[4];           
                time[4] = key + '0';          
                entry_state = 1;              // SS done, move to MM
                digit_count = 0;
            }
            clcd_print(time, LINE2(7));
        }
        else if (entry_state == 1)            // entering MM
        {
            if (digit_count == 0)
            {
                time[1] = key + '0';          // first digit
                digit_count = 1;
            }
            else
            {
                time[0] = time[1];            
                time[1] = key + '0';         
                entry_state = 2;              // MM done, time fully set
                digit_count = 0;
            }
            clcd_print(time, LINE2(7));
        }
    }
    else if (key == '*')
    {
        time[0] = '0'; time[1] = '0'; time[3] = '0'; time[4] = '0';
        entry_state = 0;
        digit_count = 0;
        clcd_print(time, LINE2(7));
    }
    else if (key == '#' && entry_state == 2)
    {
        total_seconds = (unsigned int)((time[0]-'0')*10 + (time[1]-'0')) * 60 + (time[3]-'0')*10 + (time[4]-'0');
        last_sec    = sec;  
        run_state   = 1;    
        tick_count  = 0;
        entry_state = 0;
        digit_count = 0;
        operation   = 2;
        clcd_clear();
    }

    // Blink both digits of the active field simultaneously
    if (entry_state == 0)        
    {
        if (sec % 2 == 0)
        {
            clcd_putch(' ', LINE2(10));
            clcd_putch(' ', LINE2(11));
        }
        else
        {
            clcd_putch(time[3], LINE2(10));
            clcd_putch(time[4], LINE2(11));
        }
    }
    else if (entry_state == 1)   
    {
        if (sec % 2 == 0)
        {
            clcd_putch(' ', LINE2(7));
            clcd_putch(' ', LINE2(8));
        }
        else
        {
            clcd_putch(time[0], LINE2(7));
            clcd_putch(time[1], LINE2(8));
        }
        
    }
}


char *opr_menu[] = {"4.START/RESUME", "5.PAUSE", "6.STOP"};
void operations_menu(unsigned char key)
{
    unsigned char mm, ss;

    // Rebuild time string from remaining total_seconds
    mm = (unsigned char)(total_seconds / 60);
    ss = (unsigned char)(total_seconds % 60);
    time[0] = (mm / 10) + '0';
    time[1] = (mm % 10) + '0';
    time[3] = (ss / 10) + '0';
    time[4] = (ss % 10) + '0';

    clcd_print("TIME : ", LINE1(0));
    clcd_print(time,      LINE1(7));
    clcd_print(opr_menu[0], LINE2(0));
    clcd_print(opr_menu[1], LINE3(0));
    clcd_print(opr_menu[2], LINE4(0));

    if (key == 4)
    {
        if (run_state == 1)         // already running add 30 sec
        {
            total_seconds += 30;
        }
        else                        // stopped / paused start / resume
        {
            last_sec  = sec;
            run_state = 1;
        }
    }
    else if (key == 5)          // PAUSE
    {
        run_state = 2;
        FAN = 0;
    }
    else if (key == 6)          // STOP and back to dashboard
    {
        run_state = 0;
        operation = 0;
        clcd_clear();
        FAN = 0;
    }

 
    if (run_state == 1)
    {
        FAN = 1;
        if ((unsigned int)(sec - last_sec) >= 1)
        {
            last_sec = sec;
            if (total_seconds > 0)
            {
                total_seconds--;
                if (total_seconds == 0)
                {
                    run_state = 0;
                    time_up();
                    operation = 0;
                }
            }
        }
    }
    else
    {
        last_sec = sec;         // keep in sync while paused / stopped
    }
}


// time UP display
void time_up()
{
    BUZZER = 1;
    clcd_clear();
    clcd_print("   TIME UP!!!  ", LINE2(0));
    clcd_print("Enjoy your Meal", LINE3(0));
    for (; delay < 200000; delay++);
    delay = 0;
    BUZZER = 0;
    FAN = 0;
    clcd_clear();
}


char temp[4] = {"000"};
unsigned int temp_value = 0;
static unsigned char temp_count = 0;
//SET temp function : user can set temp for pre heat
void set_temp(unsigned char key)
{
    clcd_print("SET Temp <*C>   ", LINE1(0));
    clcd_print("Temp :          ", LINE2(0));
    clcd_print(temp, LINE2(7));
    clcd_print("                ", LINE3(0));
    clcd_print("*:CLEAR #:ENTER ", LINE4(0));

    if (key <= 9)
    {
        // Shift left, new digit enters 
        temp[0] = temp[1];
        temp[1] = temp[2];
        temp[2] = key + '0';
        if (temp_count < 3) 
            temp_count++;

        // Cap at 180 max temp
        temp_value = (unsigned int)((temp[0]-'0')*100 + (temp[1]-'0')*10 + (temp[2]-'0'));
        if (temp_value > 180)
        {
            temp[0] = '1'; temp[1] = '8'; temp[2] = '0';
            temp_value = 180;
        }
        clcd_print(temp, LINE2(7));
    }
    else if (key == '*')
    {
        temp[0] = '0'; temp[1] = '0'; temp[2] = '0';
        temp_count = 0;
        temp_value = 0;
        clcd_print(temp, LINE2(7));
    }
    else if (key == '#' && temp_count > 0)
    {
        temp_value = (unsigned int)((temp[0]-'0')*100 + (temp[1]-'0')*10 + (temp[2]-'0'));
        if (temp_value > 0 && temp_value <= 180)
        {
            temp_count = 0;
            operation  = 4;
            clcd_clear();
        }
    }

    // Blink all 3 digits together while entering
    if (sec % 2 == 0)
    {
        clcd_putch(' ', LINE2(7));
        clcd_putch(' ', LINE2(8));
        clcd_putch(' ', LINE2(9));
    }
    else
    {
        clcd_putch(temp[0], LINE2(7));
        clcd_putch(temp[1], LINE2(8));
        clcd_putch(temp[2], LINE2(9));
    }
}


char pre_heat_time[3] = {"00"};
unsigned int actual_preheat_sec = 60;
static unsigned char preheat_initialized = 0;
static unsigned int  preheat_last_sec = 0;
static unsigned int  preheat_last_displayed = 0xFF;
// Pre heating : waiting 30 sec for pre heat 
void pre_heating()
{
    if (!preheat_initialized)
    {
        actual_preheat_sec      = 60;
        preheat_last_sec        = sec;
        preheat_last_displayed  = 0xFF;   // force first draw
        preheat_initialized     = 1;

        clcd_print("  Pre-Heating   ", LINE1(0));
        clcd_print("Time Left :  s  ", LINE2(0));
        clcd_print("                ", LINE3(0));
        clcd_print("                ", LINE4(0));
    }

    if (actual_preheat_sec != preheat_last_displayed)
    {
        preheat_last_displayed  = actual_preheat_sec;
        pre_heat_time[0] = (actual_preheat_sec / 10) + '0';
        pre_heat_time[1] = (actual_preheat_sec % 10) + '0';
        pre_heat_time[2] = '\0';
        clcd_print(pre_heat_time, LINE2(11));
    }

    if ((unsigned int)(sec - preheat_last_sec) >= 1)
    {
        preheat_last_sec = sec;
        if (actual_preheat_sec > 0)
        {
            actual_preheat_sec--;
            if (actual_preheat_sec == 0)
            {
                preheat_initialized = 0;
                entry_state = 0;
                digit_count = 0;
                operation   = 1;
                clcd_clear();
            }
        }
    }
}
