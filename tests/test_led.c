#include <assert.h>
#include <stdio.h>


double isAcceptableTemperature(double temp, double minTemp, double maxTemp);

void runTemperatureTests(void) {
    assert(isAcceptableTemperature(71.0, 68.0, 75.0) == 1);
    assert(isAcceptableTemperature(66.0, 68.0, 75.0) == 0);
    assert(isAcceptableTemperature(80.0, 68.0, 75.0) == 0);
    assert(isAcceptableTemperature(68.0, 68.0, 75.0) == 1);
    assert(isAcceptableTemperature(75.0, 68.0, 75.0) == 1);

    printf("All tests passed.");
}