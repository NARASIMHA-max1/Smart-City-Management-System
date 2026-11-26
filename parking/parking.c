#include "../common/common.h"
#include "parking.h"

void showSlots() {
    int i;
    printf("\nSlot  Status      Vehicle\n---------------------------\n");
    for (i = 0; i < MAX_PARK; i++)
        printf("%-5d %-11s %s\n", i + 1, slots[i].occupied ? "Occupied" : "Free",
               slots[i].occupied ? slots[i].vehicle : "-");
}

void parkVehicle() {
    int i, hr;
    char v[15];
    for (i = 0; i < MAX_PARK; i++)
        if (!slots[i].occupied)
            break;
    if (i == MAX_PARK) {
        printf("\nParking Full\n");
        return;
    }
    readLine("Enter Vehicle Number: ", v, sizeof(v));
    hr = readInt("Enter Entry Hour (0-23): ");
    if (hr < 0 || hr > 23) {
        printf("\nInvalid Hour\n");
        return;
    }
    strcpy(slots[i].vehicle, v);
    slots[i].entryHour = hr;
    slots[i].occupied = 1;
    printf("\nVehicle %s Parked At Slot %d\n", v, i + 1);
}

void removeVehicle() {
    int s, out, hrs;
    s = readInt("Enter Slot Number: ");
    if (s < 1 || s > MAX_PARK) {
        printf("\nInvalid Slot\n");
        return;
    }
    if (!slots[s - 1].occupied) {
        printf("\nSlot Is Already Empty\n");
        return;
    }
    out = readInt("Enter Exit Hour (0-23): ");
    if (out < slots[s - 1].entryHour || out > 23) {
        printf("\nInvalid Exit Hour\n");
        return;
    }
    hrs = out - slots[s - 1].entryHour;
    if (hrs == 0)
        hrs = 1;
    printf("\nVehicle %s Exited. Hours: %d  Parking Fee: Rs. %d\n",
           slots[s - 1].vehicle, hrs, hrs * RATE_PER_HOUR);
    slots[s - 1].occupied = 0;
}

void parkingMenu() {
    int ch;
    do {
        printf("\n--- SMART PARKING ---\n");
        printf("1. View Slots\n2. Park Vehicle\n3. Remove Vehicle\n4. Back\n");
        ch = readInt("Enter Choice: ");
        switch (ch) {
            case 1: showSlots();     break;
            case 2: parkVehicle();   break;
            case 3: removeVehicle(); break;
            case 4: break;
            default: printf("\nInvalid Choice\n");
        }
    } while (ch != 4);
}
