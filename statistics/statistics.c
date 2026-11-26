#include "../common/common.h"
#include "statistics.h"

void cityStats() {
    struct Citizen c;
    struct Complaint k;
    FILE *fp;
    int citizens = 0, pending = 0, resolved = 0, parked = 0, i;
    fp = fopen("citizens.dat", "rb");
    if (fp != NULL) {
        while (fread(&c, sizeof(c), 1, fp) == 1)
            citizens++;
        fclose(fp);
    }
    fp = fopen("complaints.dat", "rb");
    if (fp != NULL) {
        while (fread(&k, sizeof(k), 1, fp) == 1) {
            if (k.status) resolved++;
            else          pending++;
        }
        fclose(fp);
    }
    for (i = 0; i < MAX_PARK; i++)
        if (slots[i].occupied)
            parked++;
    printf("\n--- CITY STATISTICS ---\n");
    printf("Registered Citizens   : %d\n", citizens);
    printf("Complaints Pending    : %d\n", pending);
    printf("Complaints Resolved   : %d\n", resolved);
    printf("Parking Slots In Use  : %d / %d\n", parked, MAX_PARK);
}
