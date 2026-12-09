#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BASE_FARE 10.0f
#define RATE_PER_KM 5.0f
#define DIESEL_KMPL 6.5f
#define MAX_FLEET 10

/* Module 3 & 4: User-Defined Types */
typedef struct {
    int id;
    char code[15];
    int distanceKm;
    int seats;
    float ratePerKm;
} TransportUnit;

typedef enum {
    BUS = 1,
    METRO = 2,
    SHUTTLE = 3
} VehicleType;

typedef enum {
    ACTIVE = 1,
    MAINTENANCE = 2
} Status;

typedef union {
    int seats;
    float cargoKg;
} Payload;

struct Route {
    char origin[30];
    char destination[30];
    int distanceKm;
};

typedef struct {
    int id;
    char code[15];
    VehicleType type;
    Status status;
    struct Route route;
    int isCargo;
    Payload load;
    float farePerKm;
} Vehicle;

/* Module 5: Dynamic Record Type */
typedef struct {
    int id;
    char code[15];
    int distanceKm;
    float farePerKm;
} Record;

/* Helper: Flush leftover characters on the current input line */
static void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard until newline or EOF */
    }
}

/* Helper: Read an integer safely, re-prompting on non-numeric input */
static int read_int(const char *prompt) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            clear_input_buffer();
            return value;
        }
        printf("Invalid input. Please enter a valid integer.\n");
        clear_input_buffer();
    }
}

/* Helper: Read a float safely, re-prompting on non-numeric input */
static float read_float(const char *prompt) {
    float value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%f", &value) == 1) {
            clear_input_buffer();
            return value;
        }
        printf("Invalid input. Please enter a valid number.\n");
        clear_input_buffer();
    }
}

/* Helper: Read a single token string safely within buffer size */
static void read_token(const char *prompt, char *buffer, size_t size) {
    char fmt[32];
    if (size <= 1) {
        return;
    }
    snprintf(fmt, sizeof(fmt), "%%%zus", (unsigned long)(size - 1));
    while (1) {
        printf("%s", prompt);
        if (scanf(fmt, buffer) == 1) {
            clear_input_buffer();
            return;
        }
        printf("Invalid text input. Try again.\n");
        clear_input_buffer();
    }
}

/* ================= FEATURE 1: QUICK FARE & FUEL ESTIMATOR (MODULE 1) ================= */
static void estimate_fare_and_fuel(void) {
    int ch;
    int passengers;
    float distanceKm, totalFare, fuelNeeded;

    printf("\n=== Quick Fare & Fuel Estimator ===\n");
    printf("Press Enter to continue or type 'q' to cancel: ");
    ch = getchar();
    if (ch == 'q' || ch == 'Q') {
        if (ch != '\n' && ch != EOF) {
            clear_input_buffer();
        }
        printf("Estimator cancelled.\n");
        return;
    }
    if (ch != '\n' && ch != EOF) {
        clear_input_buffer();
    }

    passengers = read_int("Enter number of passengers: ");
    distanceKm = read_float("Enter route distance (in km): ");

    if (passengers < 0 || distanceKm < 0.0f) {
        printf("Passengers and distance must be non-negative.\n");
        return;
    }

    totalFare = (BASE_FARE + (distanceKm * RATE_PER_KM)) * (float)passengers;
    fuelNeeded = distanceKm / DIESEL_KMPL;

    printf("\n--- Trip Estimate ---\n");
    printf("Passengers   : %d\n", passengers);
    printf("Distance     : %.2f km\n", distanceKm);
    printf("Total Fare   : Rs. %.2f\n", totalFare);
    printf("Est. Fuel    : %.2f L\n", fuelNeeded);
    printf("Service Tag  : ");
    putchar('T');
    putchar('R');
    putchar('P');
    putchar('\n');
}

/* ================= FEATURE 2: TICKET BOOKING & PARKING STATUS (MODULE 2) ================= */
static void booking_and_parking_desk(void) {
    int choice;
    int routeDistance[5] = {12, 25, 18, 30, 15};
    int availableSeats[5] = {40, 35, 50, 28, 45};
    int parkingMatrix[3][4] = {
        {1, 0, 1, 1},
        {0, 0, 1, 0},
        {1, 1, 0, 0}
    };
    char passengerName[50] = "";
    char passCode[20] = "";
    const char validCode[] = "SMART10";

    do {
        printf("\n=== Ticket Booking, Routes & Parking Status ===\n");
        printf("1. Book Passenger Ticket\n");
        printf("2. Check Route Distances & Available Seats\n");
        printf("3. Check Depot Parking Bay Matrix\n");
        printf("4. Apply Passenger Promo Pass Code\n");
        printf("5. Return to Main Menu\n");
        choice = read_int("Enter choice: ");

        switch (choice) {
            case 1: {
                int routeIdx = read_int("Enter route number (1 to 5): ");
                int tickets = read_int("Enter number of tickets: ");
                int discountPercent = 0;
                float fare;

                if (routeIdx < 1 || routeIdx > 5) {
                    printf("Invalid route selection. Choose 1 to 5.\n");
                } else if (tickets <= 0 || tickets > availableSeats[routeIdx - 1]) {
                    printf("Invalid ticket count or insufficient seats on Route %d.\n", routeIdx);
                } else {
                    if (strcmp(passCode, validCode) == 0) {
                        discountPercent = 10;
                    }
                    fare = (20.0f + (float)routeDistance[routeIdx - 1] * 4.0f) * (float)tickets;
                    fare = fare - (fare * (float)discountPercent / 100.0f);
                    availableSeats[routeIdx - 1] -= tickets;
                    printf("Booked %d ticket(s) on Route %d. Total Fare: Rs. %.2f\n",
                           tickets, routeIdx, fare);
                    printf("Remaining seats: %d\n", availableSeats[routeIdx - 1]);
                }
                break;
            }
            case 2: {
                int i;
                printf("\nRoute\tDistance(km)\tAvailable Seats\n");
                for (i = 0; i < 5; i++) {
                    printf("R%d\t%d\t\t%d\n", i + 1, routeDistance[i], availableSeats[i]);
                }
                break;
            }
            case 3: {
                int r, c;
                printf("\nParking Bay Status (1 = Occupied, 0 = Free):\n");
                for (r = 0; r < 3; r++) {
                    for (c = 0; c < 4; c++) {
                        printf("%d ", parkingMatrix[r][c]);
                    }
                    printf("\n");
                }
                break;
            }
            case 4: {
                char copied[20];
                read_token("Enter passenger first name: ", passengerName, sizeof(passengerName));
                read_token("Enter pass code: ", passCode, sizeof(passCode));

                printf("Passenger: %s (Name length: %zu)\n",
                       passengerName, strlen(passengerName));
                if (strcmp(passCode, validCode) == 0) {
                    printf("Pass code '%s' verified: 10%% discount active.\n", passCode);
                } else {
                    strcpy(copied, passCode);
                    printf("Pass code '%s' not eligible for discount.\n", copied);
                }
                break;
            }
            case 5:
                printf("Returning to main menu...\n");
                break;
            default:
                printf("Invalid choice. Enter 1 to 5.\n");
        }
    } while (choice != 5);
}

/* ================= FEATURE 3: ROUTE ANALYTICS & CAPACITY MANAGER (MODULE 3) ================= */
static float calculate_unit_fare(int distanceKm, float ratePerKm) {
    return (float)distanceKm * ratePerKm;
}

static void expand_unit_seats(int *seats, int extraSeats) {
    if (seats != NULL && extraSeats > 0) {
        *seats += extraSeats;
    }
}

static int sum_network_distance(const TransportUnit units[], int n) {
    if (n <= 0) {
        return 0;
    }
    return units[n - 1].distanceKm + sum_network_distance(units, n - 1);
}

static void log_dispatch_activity(int newlyDispatched) {
    static int sessionDispatches = 0;
    sessionDispatches += newlyDispatched;
    printf("Total units dispatched in this session: %d\n", sessionDispatches);
}

static void inspect_unit_memory(TransportUnit *arr, int n) {
    int i;
    for (i = 0; i < n; i++) {
        const TransportUnit *ptr = arr + i;
        printf("Slot %d -> Code: %s | Distance: %d km | Seats: %d\n",
               i, ptr->code, ptr->distanceKm, ptr->seats);
    }
}

static void route_and_capacity_manager(void) {
    TransportUnit units[2] = {
        {1, "BUS101", 90, 45, 2.5f},
        {2, "MTR202", 25, 60, 3.0f}
    };
    int choice;

    do {
        printf("\n=== Route Analytics & Capacity Manager ===\n");
        printf("1. Calculate Unit Fare & Add Extra Seats\n");
        printf("2. Compute Total Network Distance\n");
        printf("3. Log & View Session Dispatch Count\n");
        printf("4. View Active Unit Diagnostics\n");
        printf("5. Return to Main Menu\n");
        choice = read_int("Enter choice: ");

        switch (choice) {
            case 1: {
                int idx = read_int("Select unit (1 or 2): ");
                if (idx == 1 || idx == 2) {
                    TransportUnit *u = &units[idx - 1];
                    float fare = calculate_unit_fare(u->distanceKm, u->ratePerKm);
                    int extra = read_int("How many seats to add? ");
                    printf("Standard Route Fare: Rs. %.2f\n", fare);
                    expand_unit_seats(&u->seats, extra);
                    printf("Updated seat capacity: %d\n", u->seats);
                } else {
                    printf("Invalid unit selection. Choose 1 or 2.\n");
                }
                break;
            }
            case 2:
                printf("Total combined network distance: %d km\n", sum_network_distance(units, 2));
                break;
            case 3:
                log_dispatch_activity(1);
                break;
            case 4:
                inspect_unit_memory(units, 2);
                break;
            case 5:
                printf("Returning to main menu...\n");
                break;
            default:
                printf("Invalid option. Enter 1 to 5.\n");
        }
    } while (choice != 5);
}

/* ================= FEATURE 4: FLEET & CARGO REGISTRY (MODULE 4) ================= */
static const char *type_name(VehicleType t) {
    switch (t) {
        case BUS: return "Bus";
        case METRO: return "Metro";
        case SHUTTLE: return "Shuttle";
        default: return "Unknown";
    }
}

static const char *status_name(Status s) {
    switch (s) {
        case ACTIVE: return "Active";
        case MAINTENANCE: return "Maintenance";
        default: return "Unknown";
    }
}

static void fleet_and_cargo_registry(void) {
    Vehicle fleet[MAX_FLEET];
    int count = 0, choice;

    do {
        printf("\n=== Fleet & Cargo Registry ===\n");
        printf("1. Register New Vehicle (Passenger or Cargo)\n");
        printf("2. View Registered Fleet Directory\n");
        printf("3. Return to Main Menu\n");
        choice = read_int("Enter choice: ");

        if (choice == 1) {
            int tChoice, sChoice;
            if (count >= MAX_FLEET) {
                printf("Fleet registry full (max %d vehicles).\n", MAX_FLEET);
                continue;
            }

            fleet[count].id = read_int("Enter Vehicle ID: ");
            read_token("Enter Vehicle Code: ", fleet[count].code, sizeof(fleet[count].code));

            tChoice = read_int("Vehicle Type (1=Bus, 2=Metro, 3=Shuttle): ");
            if (tChoice < 1 || tChoice > 3) {
                tChoice = 1;
            }
            fleet[count].type = (VehicleType)tChoice;

            sChoice = read_int("Operational Status (1=Active, 2=Maintenance): ");
            if (sChoice < 1 || sChoice > 2) {
                sChoice = 1;
            }
            fleet[count].status = (Status)sChoice;

            read_token("Origin Stop: ", fleet[count].route.origin, sizeof(fleet[count].route.origin));
            read_token("Destination Stop: ", fleet[count].route.destination, sizeof(fleet[count].route.destination));
            fleet[count].route.distanceKm = read_int("Route Distance (km): ");

            fleet[count].isCargo = read_int("Payload Type (0=Passenger Seats, 1=Cargo Weight): ");
            if (fleet[count].isCargo == 1) {
                fleet[count].load.cargoKg = read_float("Enter Cargo Weight (kg): ");
            } else {
                fleet[count].isCargo = 0;
                fleet[count].load.seats = read_int("Enter Seat Capacity: ");
            }

            fleet[count].farePerKm = read_float("Enter Fare per km (Rs.): ");
            count++;
            printf("Vehicle registered successfully.\n");
        } else if (choice == 2) {
            int i;
            if (count == 0) {
                printf("No vehicles registered yet.\n");
            }
            for (i = 0; i < count; i++) {
                printf("\n[%d] ID: %d | Code: %s | %s (%s)\n",
                       i + 1, fleet[i].id, fleet[i].code,
                       type_name(fleet[i].type), status_name(fleet[i].status));
                printf("    Route: %s -> %s (%d km)\n",
                       fleet[i].route.origin, fleet[i].route.destination,
                       fleet[i].route.distanceKm);
                if (fleet[i].isCargo == 1) {
                    printf("    Cargo Load: %.2f kg | Fare/km: Rs. %.2f\n",
                           fleet[i].load.cargoKg, fleet[i].farePerKm);
                } else {
                    printf("    Seat Capacity: %d | Fare/km: Rs. %.2f\n",
                           fleet[i].load.seats, fleet[i].farePerKm);
                }
            }
        } else if (choice != 3) {
            printf("Invalid choice. Enter 1 to 3.\n");
        }
    } while (choice != 3);
}

/* ================= FEATURE 5: TRANSPORT RECORDS & BACKUP STORAGE (MODULE 5) ================= */
static void records_and_backup_storage(void) {
    int capacity = 2, count = 0, choice;
    Record *fleet = (Record *)malloc((size_t)capacity * sizeof(Record));
    int *tripLog = (int *)calloc(3, sizeof(int));

    if (fleet == NULL || tripLog == NULL) {
        printf("Memory allocation failed.\n");
        free(fleet);
        free(tripLog);
        return;
    }

    do {
        printf("\n=== Transport Records & Backup Storage ===\n");
        printf("1. Add Transit Record (Auto-Expanding List)\n");
        printf("2. Save Records to Text & Binary Backup Files\n");
        printf("3. Load Saved Records & Verify Backup File Size\n");
        printf("4. Return to Main Menu\n");
        choice = read_int("Enter choice: ");

        if (choice == 1) {
            if (count == capacity) {
                int newCapacity = capacity * 2;
                Record *temp = (Record *)realloc(fleet, (size_t)newCapacity * sizeof(Record));
                if (temp == NULL) {
                    printf("Memory expansion failed. Keeping existing records.\n");
                    continue;
                }
                fleet = temp;
                capacity = newCapacity;
                printf("Storage buffer expanded to %d records.\n", capacity);
            }

            fleet[count].id = read_int("Enter Record ID: ");
            read_token("Enter Vehicle Code: ", fleet[count].code, sizeof(fleet[count].code));
            fleet[count].distanceKm = read_int("Enter Distance (km): ");
            fleet[count].farePerKm = read_float("Enter Fare per km (Rs.): ");
            tripLog[count % 3]++;
            count++;
            printf("Record stored.\n");
        } else if (choice == 2) {
            FILE *ftxt = fopen("transport_records.txt", "w");
            FILE *fbin = fopen("transport_backup.dat", "wb");
            if (ftxt != NULL && fbin != NULL) {
                int i;
                fprintf(ftxt, "%d\n", count);
                for (i = 0; i < count; i++) {
                    fprintf(ftxt, "%d %s %d %.2f\n",
                            fleet[i].id, fleet[i].code,
                            fleet[i].distanceKm, fleet[i].farePerKm);
                }
                fwrite(&count, sizeof(int), 1, fbin);
                if (count > 0) {
                    fwrite(fleet, sizeof(Record), (size_t)count, fbin);
                }
                printf("Saved %d record(s) to transport_records.txt and transport_backup.dat.\n", count);
            } else {
                printf("Error opening storage files.\n");
            }
            if (ftxt != NULL) {
                fclose(ftxt);
            }
            if (fbin != NULL) {
                fclose(fbin);
            }
        } else if (choice == 3) {
            FILE *ftxt = fopen("transport_records.txt", "r");
            FILE *fbin = fopen("transport_backup.dat", "rb");
            if (ftxt != NULL) {
                int loadedCount = 0, i;
                if (fscanf(ftxt, "%d", &loadedCount) == 1) {
                    printf("\n--- Saved Transit Records (%d) ---\n", loadedCount);
                    for (i = 0; i < loadedCount; i++) {
                        Record r;
                        if (fscanf(ftxt, "%d %14s %d %f",
                                   &r.id, r.code, &r.distanceKm, &r.farePerKm) == 4) {
                            printf("ID: %d | Code: %s | Dist: %d km | Fare/km: Rs. %.2f\n",
                                   r.id, r.code, r.distanceKm, r.farePerKm);
                        }
                    }
                }
                fclose(ftxt);
            } else {
                printf("No saved records file found yet. Save records first.\n");
            }

            if (fbin != NULL) {
                if (fseek(fbin, 0, SEEK_END) == 0) {
                    long fileSize = ftell(fbin);
                    rewind(fbin);
                    printf("Binary backup file size: %ld bytes.\n", fileSize);
                }
                fclose(fbin);
            }
        } else if (choice != 4) {
            printf("Invalid choice. Enter 1 to 4.\n");
        }
    } while (choice != 4);

    free(fleet);
    free(tripLog);
}

/* ================= MAIN APPLICATION MENU ================= */
int main(void) {
    int choice;

    do {
        printf("\n======================================================\n");
        printf(" Integrated Smart Transportation Management System\n");
        printf("======================================================\n");
        printf("1. Quick Fare & Fuel Estimator\n");
        printf("2. Ticket Booking, Routes & Parking Status\n");
        printf("3. Route Analytics & Capacity Manager\n");
        printf("4. Fleet & Cargo Registry\n");
        printf("5. Transport Records & Backup Storage\n");
        printf("6. Exit\n");
        choice = read_int("Enter choice: ");

        switch (choice) {
            case 1:
                estimate_fare_and_fuel();
                break;
            case 2:
                booking_and_parking_desk();
                break;
            case 3:
                route_and_capacity_manager();
                break;
            case 4:
                fleet_and_cargo_registry();
                break;
            case 5:
                records_and_backup_storage();
                break;
            case 6:
                printf("Exiting Smart Transportation System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please enter 1 to 6.\n");
        }
    } while (choice != 6);

    return 0;
}