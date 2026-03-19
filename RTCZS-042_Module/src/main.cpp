#include <Wire.h>
#include "RTClib.h"

// Create an instance of the RTC object
RTC_DS3231 rtc;

void setup() {
  // Start the serial connection. The ESP32 usually uses 115200 baud.
  Serial.begin(115200);

  // Wait for the serial monitor to open (helpful for native USB on ESP32)
  while (!Serial) {
    delay(10);
  }

  Serial.println("Initializing RTC...");

  // Initialize the I2C communication and the RTC
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC! Check your wiring.");
    Serial.flush();
    while (1) delay(10); // Halt the program if RTC is not found
  }

  // Check if the RTC lost power (e.g., battery was removed)
  if (rtc.lostPower()) {
    Serial.println("RTC lost power, setting the time...");

    // Automatically sets the RTC to the date & time this sketch was compiled
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

    // If you need to set the time manually, uncomment and edit the line below:
    // rtc.adjust(DateTime(2026, 3, 20, 12, 0, 0)); // Year, Month, Day, Hour, Min, Sec
  }
}

void loop() {
  // Fetch the current time from the RTC
  DateTime now = rtc.now();

  // Print the date
  Serial.print(now.year(), DEC);
  Serial.print('/');
  // Add a leading zero for single-digit months
  if (now.month() < 10) Serial.print('0');
  Serial.print(now.month(), DEC);
  Serial.print('/');
  // Add a leading zero for single-digit days
  if (now.day() < 10) Serial.print('0');
  Serial.print(now.day(), DEC);

  Serial.print(" ");

  // Print the time
  // Add a leading zero for single-digit hours
  if (now.hour() < 10) Serial.print('0');
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  // Add a leading zero for single-digit minutes
  if (now.minute() < 10) Serial.print('0');
  Serial.print(now.minute(), DEC);
  Serial.print(':');
  // Add a leading zero for single-digit seconds
  if (now.second() < 10) Serial.print('0');
  Serial.print(now.second(), DEC);

  Serial.println();

  // Wait 1 second before reading again
  delay(1000);
}