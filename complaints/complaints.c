#include "../common/common.h"
#include "complaints.h"

int nextComplaintNo() {
    struct Complaint c;
    int max = 0;
    FILE *fp = fopen("complaints.dat", "rb");
    if (fp == NULL)
        return 1;
    while (fread(&c, sizeof(c), 1, fp) == 1)
        if (c.no > max)
            max = c.no;
    fclose(fp);
    return max + 1;
}

void registerComplaint() {
    struct Complaint c;
    int ch;
    FILE *fp;
    c.no = nextComplaintNo();
    c.citizenId = readInt("Enter Citizen ID: ");
    printf("1. Water  2. Electricity  3. Road  4. Garbage\n");
    ch = readInt("Select Category: ");
    if (ch < 1 || ch > 4) {
        printf("\nInvalid Category\n");
        return;
    }
    strcpy(c.category, ch == 1 ? "Water" : ch == 2 ? "Electricity" : ch == 3 ? "Road" : "Garbage");
    readLine("Describe the problem: ", c.desc, sizeof(c.desc));
    c.status = 0;
    fp = fopen("complaints.dat", "ab");
    if (fp == NULL) {
        printf("\nFile Error\n");
        return;
    }
    fwrite(&c, sizeof(c), 1, fp);
    fclose(fp);
    printf("\nComplaint Registered. Complaint No = %d\n", c.no);
}

void viewComplaints() {
    struct Complaint c;
    int count = 0;
    FILE *fp = fopen("complaints.dat", "rb");
    if (fp == NULL) {
        printf("\nNo Complaints Found\n");
        return;
    }
    printf("\n%-4s %-6s %-12s %-38s %-9s\n", "No", "CitID", "Category", "Description", "Status");
    printf("------------------------------------------------------------------------------\n");
    while (fread(&c, sizeof(c), 1, fp) == 1) {
        printf("%-4d %-6d %-12s %-38s %-9s\n", c.no, c.citizenId, c.category,
               c.desc, c.status ? "Resolved" : "Pending");
        count++;
    }
    fclose(fp);
    if (count == 0)
        printf("No Complaints Found\n");
}

void resolveComplaint() {
    struct Complaint c;
    int no, found = 0;
    FILE *fp = fopen("complaints.dat", "rb+");
    if (fp == NULL) {
        printf("\nNo Complaints Found\n");
        return;
    }
    no = readInt("Enter Complaint No to resolve: ");
    while (fread(&c, sizeof(c), 1, fp) == 1) {
        if (c.no == no) {
            found = 1;
            if (c.status == 1)
                printf("\nComplaint Already Resolved\n");
            else {
                c.status = 1;
                fseek(fp, -(long)sizeof(c), SEEK_CUR);
                fwrite(&c, sizeof(c), 1, fp);
                printf("\nComplaint %d Marked As Resolved\n", no);
            }
            break;
        }
    }
    fclose(fp);
    if (!found)
        printf("\nComplaint No %d Not Found\n", no);
}

void complaintMenu() {
    int ch;
    do {
        printf("\n--- COMPLAINT MANAGEMENT ---\n");
        printf("1. Register Complaint\n2. View Complaints\n3. Resolve Complaint\n4. Back\n");
        ch = readInt("Enter Choice: ");
        switch (ch) {
            case 1: registerComplaint(); break;
            case 2: viewComplaints();    break;
            case 3: resolveComplaint();  break;
            case 4: break;
            default: printf("\nInvalid Choice\n");
        }
    } while (ch != 4);
}
