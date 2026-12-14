#include <stdio.h>
#include <time.h>
#include <windows.h>
#include "time_lib.h"

// Pauzeer het programma voor X seconden
void wait_sec(int sec) {
    Sleep(sec * 1000);
}

// Pauzeer het programma voor X milliseconden (bijv. 500 = halve seconde)
void wait_ms(int ms) {
    Sleep(ms);
}

// Geeft de huidige tijd in seconden terug (handig om te meten hoe lang iets duurt)
int time_now() {
    return (int)time(NULL);
}

// Print de huidige lokale datum en tijd netjes op het scherm
void print_date_time() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    printf("Time now: %02d-%02d-%d %02d:%02d:%02d\n", 
           t->tm_mday, t->tm_mon + 1, t->tm_year + 1900, 
           t->tm_hour, t->tm_min, t->tm_sec);
}
