#include <stdio.h>
#include <unistd.h>
#include <pigpio.h>
#define PIN 17 // paper says physical pin 11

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
    int choice;

    gpioInitialise();
    if (gpioInitialise() < 0) {
        printf("pigpio initialisation failed\n");
        return 1;
    }

    gpioSetMode(PIN, PI_OUTPUT);
    gpioWrite(PIN,1);

    while(1) {
        printf("Enter temperature: ");
        print("Change range (min and max):");
        print("Calculate range.");
        print("Exit)");
        printf("Enter your choice: ");
        if (scanf("%lf", &choice) != 1 || choice == 4) {
        
        }

        switch(choice) {
            case 1:
                printf("Enter temperature: ");
                scanf("%lf", &temp);
                if (isAcceptableTemperature(temp, minTemp, maxTemp)) {
                    printf("Temperature %.2f is within the acceptable range.\n", temp);
                    saveTemperatureToFile(temp);
                } else {
                    printf("Temperature %.2f is out of the acceptable range.\n", temp);
                }
                saveTemperatureToFile(temp);
                break;
            case 2:
                printf("Enter minimum temperature: ");
                scanf("%lf", &minTemp);
                printf("Enter maximum temperature: ");
                scanf("%lf", &maxTemp);
                break;
            case 3:
                displayAverageTemperature();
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
