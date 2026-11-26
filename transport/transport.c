#include "../common/common.h"
#include "transport.h"

void showRoutes() {
    int i;
    printf("\n%-6s %-14s %-12s %-6s %-8s\n", "Route", "From", "To", "Stops", "Fare/Stop");
    printf("----------------------------------------------------\n");
    for (i = 0; i < 5; i++)
        printf("%-6d %-14s %-12s %-6d Rs.%.2f\n", buses[i].route, buses[i].from,
               buses[i].to, buses[i].stops, buses[i].farePerStop);
}

void busFare() {
    int r, i, stops, pax, found = -1;
    float fare;
    r = readInt("Enter Route Number: ");
    for (i = 0; i < 5; i++)
        if (buses[i].route == r)
            found = i;
    if (found == -1) {
        printf("\nRoute Not Found\n");
        return;
    }
    stops = readInt("Enter Number of Stops To Travel: ");
    if (stops < 1 || stops > buses[found].stops) {
        printf("\nInvalid Stops. This route has only %d stops.\n", buses[found].stops);
        return;
    }
    pax = readInt("Enter Number of Passengers: ");
    if (pax < 1) {
        printf("\nInvalid Passenger Count\n");
        return;
    }
    fare = stops * buses[found].farePerStop;
    if (fare < 5)
        fare = 5;                          /* minimum fare */
    printf("\nRoute %d (%s to %s)\nFare per passenger: Rs. %.2f\nTotal Fare: Rs. %.2f\n",
           r, buses[found].from, buses[found].to, fare, fare * pax);
}

void transportMenu() {
    int ch;
    do {
        printf("\n--- PUBLIC TRANSPORT ---\n");
        printf("1. View Bus Routes\n2. Calculate Fare\n3. Back\n");
        ch = readInt("Enter Choice: ");
        switch (ch) {
            case 1: showRoutes(); break;
            case 2: busFare();    break;
            case 3: break;
            default: printf("\nInvalid Choice\n");
        }
    } while (ch != 3);
}
