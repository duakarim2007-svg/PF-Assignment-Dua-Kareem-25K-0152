#include <stdio.h>

#define POWER       1   // Bit 0
#define OVERLOAD    2   // Bit 1
#define MAINTENANCE 4   // Bit 2

void updateSector(int grid[][5], int r, int c, int flag, int set);
void querySector(int grid[][5], int r, int c);
void diagnostic(int grid[][5]);

int main() {
    int grid[5][5] = {0};  
    int choice, r, c, flag, set;

    printf("===== IESCO GRID MONITORING SYSTEM =====\n");

    do {
        printf("\nMenu:\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("\nEnter Sector Coordinates (row col): ");
                scanf("%d %d", &r, &c);

                printf("Select Status Bit:\n");
                printf("1. Power\n");
                printf("2. Overload\n");
                printf("3. Maintenance\n");
                printf("Enter choice: ");
                scanf("%d", &flag);

                if (flag == 1)
                    flag = POWER;
                else if (flag == 2)
                    flag = OVERLOAD;
                else
                    flag = MAINTENANCE;

                printf("Enter 1 to SET or 0 to CLEAR: ");
                scanf("%d", &set);

                updateSector(grid, r, c, flag, set);
                break;

            case 2:
                printf("\nEnter Sector Coordinates (row col): ");
                scanf("%d %d", &r, &c);
                querySector(grid, r, c);
                break;

            case 3:
                diagnostic(grid);
                break;

            case 4:
                printf("Exiting system. Goodbye!\n");
                break;

            default:
                printf("Invalid option! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}

void updateSector(int grid[][5], int r, int c, int flag, int set) {
    if (set == 1)
        grid[r][c] |= flag;
    else
        grid[r][c] &= ~flag;

    printf("Sector (%d,%d) updated.\n", r, c);
}

void querySector(int grid[][5], int r, int c) {
    int val = grid[r][c];

    printf("\nStatus of Sector (%d,%d):\n", r, c);

    if (val & POWER)
        printf("Power: ON\n");
    else
        printf("Power: OFF\n");

    if (val & OVERLOAD)
        printf("Overload: YES (WARNING)\n");
    else
        printf("Overload: Normal\n");

    if (val & MAINTENANCE)
        printf("Maintenance Required: YES\n");
    else
        printf("Maintenance Required: NO\n");
}

void diagnostic(int grid[][5]) {
    int r, c;
    int overloadCount = 0;
    int maintenanceCount = 0;

    for (r = 0; r < 5; r++) {
        for (c = 0; c < 5; c++) {

            if (grid[r][c] & OVERLOAD)
                overloadCount++;

            if (grid[r][c] & MAINTENANCE)
                maintenanceCount++;
        }
    }

    printf("\n===== SYSTEM DIAGNOSTIC REPORT =====\n");
    printf("Total Overloaded Sectors: %d\n", overloadCount);
    printf("Total Maintenance Required Sectors: %d\n", maintenanceCount);
}

