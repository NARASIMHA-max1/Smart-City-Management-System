#ifndef SMART_CITY_COMMON_H
#define SMART_CITY_COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ADMIN_PASS "city123"
#define MAX_PARK 5
#define RATE_PER_HOUR 20

struct Citizen {
    int id;
    char name[30];
    int age;
    char area[20];
    char phone[12];
};

struct Complaint {
    int no;
    int citizenId;
    char category[20];
    char desc[60];
    int status;
};

struct Bus {
    int route;
    char from[20];
    char to[20];
    int stops;
    float farePerStop;
};

struct Parking {
    char vehicle[15];
    int entryHour;
    int occupied;
};

extern struct Bus buses[5];
extern struct Parking slots[MAX_PARK];
extern char *services[6][2];
extern char *zones[4][3];
extern char *violations[4][2];

void readLine(char *prompt, char *buf, int size);
int readInt(char *prompt);
float readFloat(char *prompt);
void pause_screen(void);
int isAllDigits(char *s);
int login(void);

#endif
