#include <Wire.h> // [cite: 146]
#include <Adafruit_MPU6050.h> // [cite: 156]
#include <Adafruit_Sensor.h> // [cite: 159]

// Create MPU6050 object
Adafruit_MPU6050 mpu; // [cite: 161]

// Define pins for the ultrasonic sensors and the buzzer
const int trigPin1 = 25; // First sensor (Front-top) [cite: 101, 163]
const int echoPin1 = 26; // [cite: 164]
const int trigPin2 = 27; // Second sensor (Middle) [cite: 103, 164]
const int echoPin2 = 14; // [cite: 165]
const int trigPin3 = 32; // Third sensor (Bottom) [cite: 104, 169]
const int echoPin3 = 33; // [cite: 173]
const int buzzerPin = 12; // Buzzer pin [cite: 175]

// Variables to store duration and distance
long duration1, duration2, duration3; // [cite: 181]
float distance1, distance2, distance3; // [cite: 183]

int triggerDistance = 50; // Threshold distance 50cm [cite: 187]
bool isFallen = false; // To track fallen state [cite: 193]

// Fall and Tip-over detection parameters
const float verticalThreshold = 8.5; // [cite: 207]
const float horizontalThreshold = 4.0; // [cite: 208]
const float fallImpactThreshold = 18.0; // [cite: 210]

void setup() { // [cite: 216]
  Serial.begin(115200); // [cite: 218]

  // Initialize Ultrasonic Sensors
  pinMode(trigPin1, OUTPUT); // [cite: 222]
  pinMode(echoPin1, INPUT); // [cite: 225]
  pinMode(trigPin2, OUTPUT); // [cite: 228]
  pinMode(echoPin2, INPUT); // [cite: 249]
  pinMode(trigPin3, OUTPUT); // [cite: 250]
  pinMode(echoPin3, INPUT); // [cite: 251]
  
  // Initialize Buzzer
  pinMode(buzzerPin, OUTPUT); // [cite: 252]

  // Initialize MPU6050
  if (!mpu.begin()) { // [cite: 254]
    Serial.println("Failed to find MPU6050 chip"); // [cite: 255]
    while (1) { delay(10); } // [cite: 256, 259]
  }
  Serial.println("MPU6050 Found!"); // [cite: 272]
  
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G); // [cite: 273]
  mpu.setGyroRange(MPU6050_RANGE_500_DEG); // [cite: 273]
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ); // [cite: 274]
  delay(100);
}

// Function to get distance from a specific sensor
float getDistance(int trigPin, int echoPin) { // [cite: 275]
  digitalWrite(trigPin, LOW); // [cite: 276]
  delayMicroseconds(2); // [cite: 277]
  digitalWrite(trigPin, HIGH); // [cite: 279]
  delayMicroseconds(10); // [cite: 278]
  digitalWrite(trigPin, LOW); // [cite: 280]
  
  long duration = pulseIn(echoPin, HIGH, 30000); // [cite: 282]
  float distance = duration * 0.034 / 2; // [cite: 284]
  
  if (distance == 0) distance = triggerDistance + 10; 
  return distance; // [cite: 290]
}

void loop() {
  sensors_event_t a, g, temp; // [cite: 300]
  mpu.getEvent(&a, &g, &temp); // [cite: 302]

  // Calculate total acceleration
  float totalAccel = sqrt(pow(a.acceleration.x, 2) + pow(a.acceleration.y, 2) + pow(a.acceleration.z, 2)); // [cite: 307]

  // Get distances from all 3 sensors
  distance1 = getDistance(trigPin1, echoPin1); // [cite: 327]
  distance2 = getDistance(trigPin2, echoPin2); // [cite: 328]
  distance3 = getDistance(trigPin3, echoPin3); // [cite: 329]
  float minDistance = min(distance1, min(distance2, distance3)); // [cite: 330]

  // Debugging outputs
  Serial.print("Distances: "); Serial.print(distance1); // [cite: 331]
  Serial.print(" | "); Serial.print(distance2); // [cite: 332]
  Serial.print(" | "); Serial.print(distance3); // [cite: 336]
  Serial.print(" || Accel: "); Serial.print(a.acceleration.z); // [cite: 339]
  Serial.print(" || Fallen State: "); Serial.println(isFallen); // [cite: 342]

  // Check for Tip-Over
  if (abs(a.acceleration.z) < horizontalThreshold) { // [cite: 367]
    isFallen = false; // [cite: 369]
  } else if (abs(a.acceleration.z) > verticalThreshold) { // [cite: 371]
    isFallen = true; // [cite: 373]
  }

  // Trigger Alerts based on conditions
  if (isFallen) { // [cite: 375]
    Serial.println("!!! STICK HAS FALLEN (Tipped Over) !!!"); // [cite: 377]
    tone(buzzerPin, 1500, 500); // Continuous tone for fall [cite: 377, 518]
    delay(500); // [cite: 379]
  } else if (totalAccel > fallImpactThreshold) { // [cite: 397, 398]
    Serial.println("FALL DETECTED: High Impact"); // [cite: 400]
    tone(buzzerPin, 2000, 1000); // [cite: 401]
    delay(2000); // [cite: 466]
  } else if (minDistance < triggerDistance) { // Obstacle detected [cite: 402]
    int beepDelay = map(minDistance, 5, triggerDistance, 100, 800); // [cite: 481]
    beepDelay = constrain(beepDelay, 100, 800); // [cite: 484]
    tone(buzzerPin, 3000, 100); // Buzzer rate increases as obstacle gets closer [cite: 487, 517]
    delay(beepDelay + 100); // [cite: 490]
  } else {
    noTone(buzzerPin); // No obstacle [cite: 500]
    delay(200); // [cite: 501]
  }
}
