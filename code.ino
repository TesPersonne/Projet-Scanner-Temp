#include <Wire.h>
#include <Servo.h>

// Constants and configuration
#define D6T_ADDR 0x0A         // I2C address of the D6T sensor
#define D6T_CMD 0x4C          // Command to read temperature
#define N_PIXEL 8             // Number of temperature pixels
#define startAngle 0          // Starting angle of the servo
#define endAngle 90          // Ending angle of the servo
#define stepAngle 1           // Step size for servo movement
#define thresholdTemp 10.0    // Minimum valid temperature in °C

Servo myServo;                // Servo object
int servoPin = 9;             // Pin connected to the servo

// Buffers for sensor data
uint8_t rbuf[(N_PIXEL + 1) * 2 + 1];
float pix_data[N_PIXEL];
float ptat;

// Movement control
bool movingForward = true;    // Direction of servo movement (true: forward, false: backward)

// Function to convert sensor data
int16_t conv8us_s16_le(uint8_t* buf, int idx) {
    return (int16_t)(buf[idx] + (buf[idx + 1] << 8));
}

// Setup function to initialize the sensor, servo, and serial communication
void setup() {
    Serial.begin(115200);
    Wire.begin();             // Initialize I2C communication
    myServo.attach(servoPin); // Attach servo motor
    myServo.write(startAngle); // Set servo to start position

    delay(20);

    // Send initialization commands to the D6T sensor
    Wire.beginTransmission(D6T_ADDR);
    Wire.write(0x02);
    Wire.write(0x00);
    Wire.write(0x00);
    Wire.write(0xE9);
    Wire.endTransmission();

    delay(500);
}

// Function to read temperature data from the sensor
bool readTemperatureData() {
    Wire.beginTransmission(D6T_ADDR);
    Wire.write(D6T_CMD);
    Wire.endTransmission();

    Wire.requestFrom(D6T_ADDR, (N_PIXEL + 1) * 2 + 1);
    for (int i = 0; i < (N_PIXEL + 1) * 2 + 1; i++) {
        rbuf[i] = Wire.read();
    }

    // Convert data to temperatures
    ptat = conv8us_s16_le(rbuf, 0) / 10.0;
    for (int i = 0; i < N_PIXEL; i++) {
        pix_data[i] = conv8us_s16_le(rbuf, 2 + i * 2) / 10.0;
    }

    // Check if all temperatures are above the threshold
    for (int i = 0; i < N_PIXEL; i++) {
        if (pix_data[i] < thresholdTemp) {
            return false; // Invalid data, skip
        }
    }

    // Send valid temperature data via Serial
    for (int i = 0; i < N_PIXEL; i++) {
        Serial.print(pix_data[i]);
        if (i < N_PIXEL - 1) Serial.print(",");
    }
    Serial.println();

    return true; // All data valid
}

// Main loop to move the servo and capture data
void loop() {
    static int angle = startAngle; // Initialize servo angle

    // Move the servo to the current angle
    myServo.write(angle);

    // Wait for the servo to stabilize
    delay(100);

    // Measure temperature data and retry if invalid
    while (!readTemperatureData()) {
        delay(100); // Delay between retries
    }

    // Adjust the angle for the next step
    if (movingForward) {
        angle += stepAngle;
        if (angle >= endAngle) {
            movingForward = false; // Reverse direction
        }
    } else {
        angle -= stepAngle;
        if (angle <= startAngle) {
            movingForward = true; // Reverse direction
        }
    }

    delay(100); // Allow time for processing
}
