#include "../common/common.h"
#include "citizen.h"

int nextCitizenId() {
    struct Citizen c;
    int max = 1000;
    FILE *fp = fopen("citizens.dat", "rb");
    if (fp == NULL)
        return max + 1;
    while (fread(&c, sizeof(c), 1, fp) == 1)
        if (c.id > max)
            max = c.id;
    fclose(fp);
    return max + 1;
}

void addCitizen() {
    struct Citizen c;
    FILE *fp;
    c.id = nextCitizenId();
    readLine("Enter Name: ", c.name, sizeof(c.name));
    c.age = readInt("Enter Age: ");
    if (c.age < 1 || c.age > 120) {
        printf("\nInvalid Age. Record not added.\n");
        return;
    }
    readLine("Enter Area: ", c.area, sizeof(c.area));
    readLine("Enter Phone (10 digits): ", c.phone, sizeof(c.phone));
    if (strlen(c.phone) != 10 || !isAllDigits(c.phone)) {
        printf("\nInvalid Phone Number. Record not added.\n");
        return;
    }
    fp = fopen("citizens.dat", "ab");
    if (fp == NULL) {
        printf("\nFile Error\n");
        return;
    }
    fwrite(&c, sizeof(c), 1, fp);
    fclose(fp);
    printf("\nCitizen Registered Successfully. Citizen ID = %d\n", c.id);
}

void viewCitizens() {
    struct Citizen c;
    int count = 0;
    FILE *fp = fopen("citizens.dat", "rb");
    if (fp == NULL) {
        printf("\nNo Citizen Records Found\n");
        return;
    }
    printf("\n%-6s %-20s %-4s %-18s %-10s\n", "ID", "Name", "Age", "Area", "Phone");
    printf("---------------------------------------------------------------\n");
    while (fread(&c, sizeof(c), 1, fp) == 1) {
        printf("%-6d %-20s %-4d %-18s %-10s\n", c.id, c.name, c.age, c.area, c.phone);
        count++;
    }
    fclose(fp);
    if (count == 0)
        printf("No Citizen Records Found\n");
    else
        printf("---------------------------------------------------------------\nTotal Citizens: %d\n", count);
}

void searchCitizen() {
    struct Citizen c;
    int id, found = 0;
    FILE *fp = fopen("citizens.dat", "rb");
    if (fp == NULL) {
        printf("\nNo Citizen Records Found\n");
        return;
    }
    id = readInt("Enter Citizen ID to search: ");
    while (fread(&c, sizeof(c), 1, fp) == 1) {
        if (c.id == id) {
            printf("\nRecord Found\n");
            printf("ID    : %d\nName  : %s\nAge   : %d\nArea  : %s\nPhone : %s\n",
                   c.id, c.name, c.age, c.area, c.phone);
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found)
        printf("\nCitizen ID %d Not Found\n", id);
}

void deleteCitizen() {
    struct Citizen c;
    int id, found = 0;
    FILE *fp = fopen("citizens.dat", "rb");
    FILE *tmp;
    if (fp == NULL) {
        printf("\nNo Citizen Records Found\n");
        return;
    }
    tmp = fopen("temp.dat", "wb");
    id = readInt("Enter Citizen ID to delete: ");
    while (fread(&c, sizeof(c), 1, fp) == 1) {
        if (c.id == id)
            found = 1;
        else
            fwrite(&c, sizeof(c), 1, tmp);
    }
    fclose(fp);
    fclose(tmp);
    remove("citizens.dat");
    rename("temp.dat", "citizens.dat");
    if (found)
        printf("\nCitizen ID %d Deleted Successfully\n", id);
    else
        printf("\nCitizen ID %d Not Found\n", id);
}

void citizenMenu() {
    int ch;
    do {
        printf("\n--- CITIZEN MANAGEMENT ---\n");
        printf("1. Register Citizen\n2. View All Citizens\n3. Search Citizen\n");
        printf("4. Delete Citizen\n5. Back\n");
        ch = readInt("Enter Choice: ");
        switch (ch) {
            case 1: addCitizen();     break;
            case 2: viewCitizens();   break;
            case 3: searchCitizen();  break;
            case 4: deleteCitizen();  break;
            case 5: break;
            default: printf("\nInvalid Choice\n");
        }
    } while (ch != 5);
}
