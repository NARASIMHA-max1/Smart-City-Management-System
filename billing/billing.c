#include "../common/common.h"
#include "billing.h"

float electricityBill(int units) {
    float amt;
    if (units <= 100)
        amt = units * 3.0;
    else if (units <= 200)
        amt = 100 * 3.0 + (units - 100) * 5.0;
    else
        amt = 100 * 3.0 + 100 * 5.0 + (units - 200) * 7.0;
    return amt + 50;                       /* fixed charge */
}

float waterBill(int kl) {
    float amt;
    if (kl <= 10)
        amt = kl * 10.0;
    else if (kl <= 20)
        amt = 10 * 10.0 + (kl - 10) * 15.0;
    else
        amt = 10 * 10.0 + 10 * 15.0 + (kl - 20) * 25.0;
    return amt + 30;                       /* fixed charge */
}

void saveBill(int id, char *type, int used, float amt) {
    FILE *fp = fopen("bills.txt", "a");
    if (fp == NULL)
        return;
    fprintf(fp, "%d %s %d %.2f\n", id, type, used, amt);
    fclose(fp);
}

void billingMenu() {
    int ch, id, used;
    float amt;
    do {
        printf("\n--- UTILITY BILLING ---\n");
        printf("1. Electricity Bill\n2. Water Bill\n3. View Billing History\n4. Back\n");
        ch = readInt("Enter Choice: ");
        if (ch == 1 || ch == 2) {
            id = readInt("Enter Citizen ID: ");
            if (ch == 1) used = readInt("Enter Units Consumed (kWh): ");
            else         used = readInt("Enter Water Used (kilolitres): ");
            if (used < 0) {
                printf("\nInvalid Reading\n");
                continue;
            }
            amt = (ch == 1) ? electricityBill(used) : waterBill(used);
            printf("\n-------- BILL --------\nCitizen ID : %d\n", id);
            printf("%s : %d\nTotal Bill : Rs. %.2f\n----------------------\n",
                   ch == 1 ? "Units     " : "Kilolitres", used, amt);
            saveBill(id, ch == 1 ? "Electricity" : "Water", used, amt);
        } else if (ch == 3) {
            char type[20];
            FILE *fp = fopen("bills.txt", "r");
            if (fp == NULL) {
                printf("\nNo Billing History\n");
                continue;
            }
            printf("\n%-6s %-12s %-6s %-10s\n", "ID", "Type", "Used", "Amount");
            while (fscanf(fp, "%d %s %d %f", &id, type, &used, &amt) == 4)
                printf("%-6d %-12s %-6d Rs.%.2f\n", id, type, used, amt);
            fclose(fp);
        } else if (ch != 4)
            printf("\nInvalid Choice\n");
    } while (ch != 4);
}
