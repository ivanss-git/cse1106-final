#include <assert.h>
#include <stdio.h>

int isAcceptableTemperature(double temp, double minTemp, double maxTemp);

void runTemperatureTests(void) {
    assert(isAcceptableTemperature(72, 68, 78) == 1);
    assert(isAcceptableTemperature(79, 68, 78) == 0);
    assert(isAcceptableTemperature(65, 68, 78) == 0);
    assert(isAcceptableTemperature(68, 68, 78) == 1);
    assert(isAcceptableTemperature(79, 70, 80) == 1);

    puts("All 5 tests passed.");
}