#ifndef MAIN_H
#define MAIN_H

#include <Arduino.h> // Arduino core library

// Pin definitions
#define Moisture_Sensor_1 A1 // Analog pin for Moisture Sensor 1
#define Moisture_Sensor_2 A2 // Analog pin for Moisture Sensor 2
#define Pump_Relay 26        // Digital pin for Pump Relay
#define Solenoid_1_Relay 27  // Digital pin for Solenoid 1 Relay
#define Solenoid_2_Relay 28  // Digital pin for Solenoid 2 Relay

// Moisture threshold definitions
#define Moisture_Threshold_1 300 // Threshold for Sensor 1
#define Moisture_Threshold_2 350 // Threshold for Sensor 2

// Global variables
extern int Moisture_Level_1; // Moisture level for Sensor 1
extern int Moisture_Level_2; // Moisture level for Sensor 2

extern unsigned char Pump_Status;       // 0 = OFF , 1 = ON
extern unsigned char Solenoid_1_Status; // 0 = OFF , 1 = ON
extern unsigned char Solenoid_2_Status; // 0 = OFF , 1 = ON

#endif // MAIN_H