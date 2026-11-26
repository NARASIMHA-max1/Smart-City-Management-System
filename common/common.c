#include "common.h"

struct Bus buses[5] = {
    {101, "Secunderabad", "HitechCity", 12, 3.0},
    {102, "Kukatpally",   "Charminar",  15, 2.5},
    {103, "Nizampet",     "Uppal",      18, 2.5},
    {104, "Miyapur",      "LBNagar",    20, 2.0},
    {105, "Ameerpet",     "Airport",    14, 3.5}
};

struct Parking slots[MAX_PARK];

char *services[6][2] = {
    {"Police", "100"}, {"Fire Station", "101"}, {"Ambulance", "108"},
    {"National Emergency", "112"}, {"Women Helpline", "181"},
    {"Electricity Complaints", "1912"}
};

char *zones[4][3] = {
    {"Zone A", "Nizampet, Pragathi Nagar", "Monday & Thursday"},
    {"Zone B", "Kukatpally, KPHB",         "Tuesday & Friday"},
    {"Zone C", "Miyapur, Bachupally",      "Wednesday & Saturday"},
    {"Zone D", "Ameerpet, SR Nagar",       "Monday & Friday"}
};

char *violations[4][2] = {
    {"Signal Jumping", "1000"}, {"No Helmet", "500"},
    {"Over Speeding", "1500"},  {"Wrong Parking", "300"}
};

/* ---------- Input helpers ---------- */
void readLine(char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

int readInt(char *prompt) {
    char line[30];
    int n;
    while (1) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%d", &n) == 1)
            return n;
        printf("Invalid input. Please enter a number.\n");
    }
}

float readFloat(char *prompt) {
    char line[30];
    float n;
    while (1) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%f", &n) == 1 && n >= 0)
            return n;
        printf("Invalid input. Please enter a positive number.\n");
    }
}

void pause_screen() {
    char tmp[10];
    readLine("\nPress ENTER to continue...", tmp, sizeof(tmp));
}

/* recursive validation: every character must be a digit */
int isAllDigits(char *s) {
    if (*s == '\0')
        return 1;
    if (*s < '0' || *s > '9')
        return 0;
    return isAllDigits(s + 1);
}

/* ---------- Login ---------- */
int login() {
    char pass[30];
    int attempts;
    printf("=============================================\n");
    printf("      SMART CITY MANAGEMENT SYSTEM\n");
    printf("=============================================\n");
    for (attempts = 1; attempts <= 3; attempts++) {
        readLine("Enter Admin Password: ", pass, sizeof(pass));
        if (strcmp(pass, ADMIN_PASS) == 0) {
            printf("\nLogin Successful. Welcome, Administrator!\n");
            return 1;
        }
        printf("Wrong password. Attempts left: %d\n", 3 - attempts);
    }
    printf("\nToo many failed attempts. Access Denied.\n");
    return 0;
}

