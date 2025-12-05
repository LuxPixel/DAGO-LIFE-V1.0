/*
 *	Test TimeCYCLE :/ (TEST N1) 
 */

#include "test_utils.h"

void sleep_sec(double sec)
{
	struct timespec ts;
	ts.tv_sec = (time_t)sec;
	ts.tv_nsec = (long)((sec - ts.tv_sec) * 1e9);
	nanosleep(&ts, NULL);
}

void	InitTime(t_time *time)
{
	time->secondes = 0;
	time->minutes = 0;
	time->heures = 0;
}

void	UpdateTime(t_time *time)
{
	sleep_sec(1.0 / 6.0);
	time->secondes += 1;
	if (time->secondes >= 60) {
		if (time->minutes == 60) {
			if (time->heures == 24) {
				time->heures = 0;
			}
			time->heures += 1;
			time->minutes = 0;
		}
		time->minutes += 1;
		time->secondes = 0;
	}
}