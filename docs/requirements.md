# Requirements and System Design

## Functional Requirements

The program accepts temperatures in Farenheit, checks readings against a defuault range of 68-75 F, and displays a warnign when reading a temperature that falls outside of the range. I can change the range, save readings to a text file, and view the calculated average of all saved readings.

## Architecture

This is a C program that runs on a Rapspberry Pi. Separate functions perform actions like check the temperture range, append readings to file, and calculate the average of all. I Created 5 assertions to test good readings and out of range readings for both limits.

## Software and Hardware Interaction

The program uses pigpio to control an LED through a physical pin on the board. The pin is set as high for an out of range reading and low for an acceptable reading. My tests confirmed that GPIO17 switched between hgih and low through multiple inputs.
