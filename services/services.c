#include "../common/common.h"
#include "services.h"

void emergencyServices() {
    int i;
    printf("\n--- EMERGENCY SERVICES ---\n");
    for (i = 0; i < 6; i++)
        printf("%-24s : %s\n", services[i][0], services[i][1]);
}

void wasteSchedule() {
    int i;
    printf("\n--- WASTE COLLECTION SCHEDULE ---\n");
    printf("%-8s %-28s %-22s\n", "Zone", "Areas", "Collection Days");
    printf("----------------------------------------------------------\n");
    for (i = 0; i < 4; i++)
        printf("%-8s %-28s %-22s\n", zones[i][0], zones[i][1], zones[i][2]);
}
