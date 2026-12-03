#include <stdio.h>
#include <unistd.h>
#include <pigpio.h>
#define PIN 17 // paper says physical pin 11

void runTemperatureTests();

double isAcceptableTemperature(double temp, double minTemp, double maxTemp) {
    if (temp < minTemp || temp > maxTemp) {
        return 0; // Temperature is out of range
    } else {
        return 1; // Temperature is within range
    } 
}

void saveTemperatureToFile(double temp) {
    FILE *file = fopen("temperatures.txt", "a");
    if (file == NULL) {
        printf("Error opening file for writing\n");
        return;
    }
    fprintf(file, "%.2f\n", temp);
    fclose(file);
}

double calculateAverageTemperature() {
    double temp; 
    FILE *file = fopen("temperatures.txt", "r");
    if (file == NULL) {
        printf("Error opening file for reading\n");
        return 0;
    }
    double sum = 0;
    int count = 0;
    while (fscanf(file, "%lf", &temp) == 1) {
        sum += temp;
        count++;
    }
    fclose(file);
    if (count > 0) {
        return sum / count;
    } else {
        return 0; // No temperatures recorded
    }
}

int main(int argc, char* argv[]) {
    double temp;
    double minTemp = 68.0;
    double maxTemp = 75.0;
    double newMin;
    double newMax;
    int choice;

    if (gpioInitialise() < 0) {
        printf("pigpio initialisation failed\n");
        return 1;
    }

    gpioSetMode(PIN, PI_OUTPUT);
    gpioWrite(PIN,1);

    while(1) {
        printf("\n1. Enter temperature\n");
        printf("2. Change range (min and max)\n");
        printf("3. Show average\n");
        printf("4. Exit\n");
        printf("Enter your choice:");

        if (scanf("%d", &choice) != 1 || choice == 4) {
            break;
        }

        switch(choice) {
            case 1:
                printf("Enter temperature: ");
                if (scanf("%lf", &temp) != 1) {
                    printf("Invalid temperature.\n");
                    break;
                }

                if (isAcceptableTemperature(temp, minTemp, maxTemp)) {
                    printf("Temperature %.2f F is within range.\n", temp);
                    gpioWrite(PIN, 0);
                } else {
                    printf("Warning: %.2f F is out of range.\n", temp);
                    gpioWrite(PIN, 1);
                }

                saveTemperatureToFile(temp);
                break;

            case 2:
                printf("Enter minimum and maximum temperature (ex: 70 80): ");
                if (scanf("%lf %lf", &newMin, &newMax) == 2 && newMin <= newMax) {
                    minTemp = newMin;
                    maxTemp = newMax;
                } else {
                    printf("Invalid Range.");
                }
                break;

            case 3:
                printf("Average temperature: %.2f\n", calculateAverageTemperature());
                break;

            case 4:
                return 0; 
                
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    gpioWrite(PIN,0);
    gpioTerminate();
    return 0;
}
