#include <stdio.h>

#define MAX 1000
#define ROADS 4

// Add vehicles at the end of an array
void addVehicles(int arr[], int *count, int number, int time) {
    int j;
    for (j = 0; j < number; j++) {
        arr[*count] = time;
        (*count)++;
    }
}

// Remove the first vehicle and shift the rest left
int removeVehicle(int arr[], int *count) {
    int j, arrivalPeriod = arr[0];
    for (j = 0; j < *count - 1; j++)
        arr[j] = arr[j + 1];
    (*count)--;
    return arrivalPeriod;
}

// Calculate green signal time
int calculateGreen(int score, int totalScore) {
    if (totalScore == 0)
        return 10;
    return 10 + (score * 30) / totalScore;
}

int main() {
    // Each element stores a vehicle's arrival period
    int normal[ROADS][MAX], emergency[ROADS][MAX];
    int normalCount[ROADS] = {0}, emergencyCount[ROADS] = {0};
    char *road[ROADS] = {"North", "South", "East", "West"};
    int normalArrival, emergencyArrival;
    int score[ROADS], green[ROADS];
    int periods, time, i;
    int totalScore, served, capacity;
    int totalEmergency = 0, totalEmergencyWait = 0, totalQueue = 0;

    printf("SMART TRAFFIC SIGNAL CONTROLLER\n");
    printf("Enter number of time periods: ");
    scanf("%d", &periods);
    if (periods < 1 || periods > 100) {
        printf("Enter a value between 1 and 100.\n");
        return 0;
    }

    for (time = 1; time <= periods; time++) {
        printf("\n--- TIME PERIOD %d ---\n", time);

        // Read vehicle arrivals
        for (i = 0; i < ROADS; i++) {
            printf("\n%s Road\n", road[i]);
            printf("Normal vehicles arriving: ");
            scanf("%d", &normalArrival);
            printf("Emergency vehicles arriving: ");
            scanf("%d", &emergencyArrival);

            if (normalArrival < 0 || emergencyArrival < 0) {
                printf("Invalid vehicle count.\n");
                return 0;
            }
            if (normalArrival > MAX - normalCount[i] ||
                emergencyArrival > MAX - emergencyCount[i]) {
                printf("Array capacity exceeded.\n");
                return 0;
            }
            addVehicles(normal[i], &normalCount[i], normalArrival, time);
            addVehicles(emergency[i], &emergencyCount[i], emergencyArrival, time);
        }

        // Calculate weighted traffic scores
        totalScore = 0;
        for (i = 0; i < ROADS; i++) {
            score[i] = normalCount[i] + 3 * emergencyCount[i];
            totalScore += score[i];
        }

        printf("\n--- TRAFFIC SIGNAL TIMING ---\n");
        for (i = 0; i < ROADS; i++) {
            green[i] = calculateGreen(score[i], totalScore);
            printf("%s Road: %d seconds\n", road[i], green[i]);
        }

        // Simulate vehicle movement
        printf("\n--- VEHICLE MOVEMENT ---\n");
        for (i = 0; i < ROADS; i++) {
            capacity = green[i] / 5;
            served = 0;

            // Emergency vehicles first
            while (capacity > 0 && emergencyCount[i] > 0) {
                totalEmergencyWait += time -
                    removeVehicle(emergency[i], &emergencyCount[i]);
                totalEmergency++;
                capacity--;
                served++;
            }
            // Then normal vehicles
            while (capacity > 0 && normalCount[i] > 0) {
                removeVehicle(normal[i], &normalCount[i]);
                capacity--;
                served++;
            }
            printf("%s Road: %d vehicles served\n", road[i], served);
        }

        printf("\n--- REMAINING QUEUE ---\n");
        for (i = 0; i < ROADS; i++) {
            int remaining = normalCount[i] + emergencyCount[i];
            printf("%s Road: %d vehicles\n", road[i], remaining);
            totalQueue += remaining;
        }
    }

    // Final statistics
    printf("\n===== FINAL REPORT =====\n");
    for (i = 0; i < ROADS; i++)
        printf("%s Road: %d vehicles remaining\n",
               road[i], normalCount[i] + emergencyCount[i]);

    printf("\nTotal emergency vehicles served: %d\n", totalEmergency);
    if (totalEmergency > 0)
        printf("Average emergency waiting time: %.2f periods\n",
               (float)totalEmergencyWait / totalEmergency);
    else
        printf("No emergency vehicles were served.\n");

    printf("Average queue length per road-period: %.2f\n",
           (float)totalQueue / (periods * ROADS));
    printf("\nSimulation completed successfully!\n");
    return 0;
}
