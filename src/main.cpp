#include "main.h" // Include the header file

// Global variable definitions
int Moisture_Level_1 = 0; // Moisture level for Sensor 1
int Moisture_Level_2 = 0; // Moisture level for Sensor 2

unsigned char Pump_Status = 0;       // 0 = OFF , 1 = ON
unsigned char Solenoid_1_Status = 0; // 0 = OFF , 1 = ON
unsigned char Solenoid_2_Status = 0; // 0 = OFF , 1 = ON

void setup() {
  // Initialize serial communication for debugging and monitoring
  Serial.begin(9600); // Start serial at 9600 baud rate

  // Configure moisture sensor pins as analog inputs
  pinMode(Moisture_Sensor_1, INPUT); // Set moisture sensor 1 pin as INPUT
  pinMode(Moisture_Sensor_2, INPUT); // Set moisture sensor 2 pin as INPUT

  // Configure relay control pins as digital outputs
  pinMode(Pump_Relay, OUTPUT);       // Set pump relay control pin as OUTPUT
  pinMode(Solenoid_1_Relay, OUTPUT); // Set solenoid valve 1 relay pin as OUTPUT
  pinMode(Solenoid_2_Relay, OUTPUT); // Set solenoid valve 2 relay pin as OUTPUT

  // Initialize all relays to OFF state (relays are active LOW)
  digitalWrite(Pump_Relay, HIGH); // Ensure water pump is OFF at startup
  // Ensure solenoid valve 1 is CLOSED at startup
  digitalWrite(Solenoid_1_Relay, HIGH);
  // Ensure solenoid valve 2 is CLOSED at startup
  digitalWrite(Solenoid_2_Relay, HIGH);

  // Print startup message
  Serial.println("Smart Irrigation System Initialized");
  Serial.println("Monitoring soil moisture levels...");
}

void loop() {
  // Read moisture sensors and invert values (higher = more moisture)
  // Read and convert sensor 1
  Moisture_Level_1 = (1023 - analogRead(Moisture_Sensor_1));
  // Read and convert sensor 2
  Moisture_Level_2 = (1023 - analogRead(Moisture_Sensor_2));

  // Display current moisture levels on serial monitor
  Serial.print("Moisture level 1: ");
  Serial.println(Moisture_Level_1);
  Serial.print("Moisture level 2: ");
  Serial.println(Moisture_Level_2);

  // Irrigation control for Zone 1 (Moisture Sensor 1)
  if (Moisture_Level_1 < Moisture_Threshold_1) { // Soil is too dry
    if (Pump_Status == 0)                        // If the water pump is OFF
    {
      // Start the water pump (relay is active LOW)
      Serial.println("Starting the Pump ...");
      digitalWrite(Pump_Relay, LOW); // Activate pump relay
      Pump_Status = 1;               // Update pump status
    }
    if (Solenoid_1_Status == 0) // If solenoid valve 1 is CLOSED
    {
      // Open solenoid valve 1 to allow water flow to zone 1
      Serial.println("Opening the Solenoid valve 1 ...");
      digitalWrite(Solenoid_1_Relay, LOW); // Activate solenoid relay
      Solenoid_1_Status = 1;               // Update valve status
    }
  } else {                      // Soil moisture is adequate
    if (Solenoid_1_Status == 1) // If solenoid valve 1 is OPEN
    {
      // Close solenoid valve 1 to stop water flow to zone 1
      Serial.println("Closing the Solenoid valve 1 ...");
      digitalWrite(Solenoid_1_Relay, HIGH); // Deactivate solenoid relay
      Solenoid_1_Status = 0;                // Update valve status
    }
  }

  // Irrigation control for Zone 2 (Moisture Sensor 2)
  if (Moisture_Level_2 < Moisture_Threshold_2) { // Soil is too dry
    if (Pump_Status == 0)                        // If the water pump is OFF
    {
      // Start the water pump (relay is active LOW)
      Serial.println("Starting the Pump ...");
      digitalWrite(Pump_Relay, LOW); // Activate pump relay
      Pump_Status = 1;               // Update pump status
    }

    if (Solenoid_2_Status == 0) // If solenoid valve 2 is CLOSED
    {
      // Open solenoid valve 2 to allow water flow to zone 2
      Serial.println("Opening the Solenoid valve 2 ...");
      digitalWrite(Solenoid_2_Relay, LOW); // Activate solenoid relay
      Solenoid_2_Status = 1;               // Update valve status
    }
  } else {                      // Soil moisture is adequate
    if (Solenoid_2_Status == 1) // If solenoid valve 2 is OPEN
    {
      // Close solenoid valve 2 to stop water flow to zone 2
      Serial.println("Closing the Solenoid valve 2 ...");
      digitalWrite(Solenoid_2_Relay, HIGH); // Deactivate solenoid relay
      Solenoid_2_Status = 0;                // Update valve status
    }
  }

  // Energy-saving pump control: Turn off pump when no zones need watering
  // Both valves are closed
  if ((Solenoid_1_Status == 0) && (Solenoid_2_Status == 0)) {
    if (Pump_Status == 1) // If the water pump is still running
    {
      // Stop the water pump to save energy and prevent pressure buildup
      Serial.println("Stopping the Pump ...");
      digitalWrite(Pump_Relay, HIGH); // Deactivate pump relay
      Pump_Status = 0;                // Update pump status
    }
  }
}