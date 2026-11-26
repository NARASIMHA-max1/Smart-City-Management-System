#include "../common/common.h"
#include "traffic.h"

void issueChallan() {
    char v[15];
    int ch, amt;
    FILE *fp;
    int i;
    readLine("Enter Vehicle Number: ", v, sizeof(v));
    if (strlen(v) == 0) {
        printf("\nVehicle Number Required\n");
        return;
    }
    printf("\n");
    for (i = 0; i < 4; i++)
        printf("%d. %-16s Rs. %s\n", i + 1, violations[i][0], violations[i][1]);
    ch = readInt("Select Violation: ");
    if (ch < 1 || ch > 4) {
        printf("\nInvalid Violation\n");
        return;
    }
    amt = atoi(violations[ch - 1][1]);
    fp = fopen("fines.txt", "a");
    if (fp == NULL) {
        printf("\nFile Error\n");
        return;
    }
    fprintf(fp, "%s %d\n", v, amt);
    fclose(fp);
    printf("\nChallan Issued To %s For %s. Fine: Rs. %d\n", v, violations[ch - 1][0], amt);
}

void viewChallans() {
    char v[15];
    int amt, total = 0, count = 0;
    FILE *fp = fopen("fines.txt", "r");
    if (fp == NULL) {
        printf("\nNo Challans Issued\n");
        return;
    }
    printf("\n%-15s %-8s\n----------------------\n", "Vehicle", "Fine");
    while (fscanf(fp, "%s %d", v, &amt) == 2) {
        printf("%-15s Rs.%d\n", v, amt);
        total += amt;
        count++;
    }
    fclose(fp);
    printf("----------------------\nChallans: %d   Total Fine: Rs. %d\n", count, total);
}

void trafficMenu() {
    int ch;
    do {
        printf("\n--- TRAFFIC MANAGEMENT ---\n");
        printf("1. Issue Challan\n2. View Challans\n3. Back\n");
        ch = readInt("Enter Choice: ");
        switch (ch) {
            case 1: issueChallan(); break;
            case 2: viewChallans(); break;
            case 3: break;
            default: printf("\nInvalid Choice\n");
        }
    } while (ch != 3);
}
