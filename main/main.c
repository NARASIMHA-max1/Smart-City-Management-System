#include "../common/common.h"
#include "../citizen/citizen.h"
#include "../billing/billing.h"
#include "../transport/transport.h"
#include "../complaints/complaints.h"
#include "../parking/parking.h"
#include "../traffic/traffic.h"
#include "../services/services.h"
#include "../statistics/statistics.h"

int main() {
    int ch;
    if (!login())
        return 0;
    while (1) {
        printf("\n=============================================\n");
        printf("        SMART CITY MANAGEMENT SYSTEM\n");
        printf("=============================================\n");
        printf("1. Citizen Management\n");
        printf("2. Utility Billing (Electricity / Water)\n");
        printf("3. Public Transport\n");
        printf("4. Complaint Management\n");
        printf("5. Smart Parking\n");
        printf("6. Traffic Management\n");
        printf("7. Emergency Services\n");
        printf("8. Waste Collection Schedule\n");
        printf("9. City Statistics\n");
        printf("10. Exit\n");
        ch = readInt("\nEnter Choice: ");
        switch (ch) {
            case 1:  citizenMenu();     break;
            case 2:  billingMenu();     break;
            case 3:  transportMenu();   break;
            case 4:  complaintMenu();   break;
            case 5:  parkingMenu();     break;
            case 6:  trafficMenu();     break;
            case 7:  emergencyServices(); pause_screen(); break;
            case 8:  wasteSchedule();     pause_screen(); break;
            case 9:  cityStats();         pause_screen(); break;
            case 10: printf("\nThank You For Using Smart City Management System\n");
                     return 0;
            default: printf("\nInvalid Choice\n");
        }
    }
}
