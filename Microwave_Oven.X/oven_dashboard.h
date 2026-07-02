
#ifndef OVEN_DASHBOARD_H
#define	OVEN_DASHBOARD_H


extern unsigned int  sec;
extern unsigned int  total_seconds;
extern unsigned char run_state;
extern unsigned int  tick_count;

void display_powerON();
void clcd_clear();
void dashboard(unsigned char);
void set_micro_time(unsigned char);
void operations_menu(unsigned char);
void time_up();
void set_temp(unsigned char);
void pre_heating();

#endif	/* OVEN_DASHBOARD_H */

