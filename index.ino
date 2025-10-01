// Define motor pins
#define ENA 5   // PWM pin for motor A speed
#define IN1 7    // Direction control for motor A
#define IN2 8
#define ENB 6    // PWM pin for motor B speed
#define IN3 9    // Direction control for motor B
#define IN4 10

// Define IR sensor pins
#define LEFT_IR 2
#define RIGHT_IR 3

// Variables to store sensor readings
int leftSensor = 0;
int rightSensor = 0;

// Motor speed settings
int baseSpeed = 150;  // Base speed (0-255)
int turnSpeed = 200;   // Turning speed

void setup() {
  // Initialize serial communication
  Serial.begin(9600);
  
  // Set motor control pins as outputs
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  // Set IR sensor pins as inputs
  pinMode(LEFT_IR, INPUT);
  pinMode(RIGHT_IR, INPUT);
  
  // Start with motors stopped
  stopMotors();
  
  Serial.println("Line Follower Car Initialized");
  Serial.println("Left IR | Right IR | Action");
  Serial.println("---------------------------");
  
  delay(2000); // Initial delay before starting
}

void loop() {
  // Read sensor values (0 = line detected, 1 = no line)
  leftSensor = digitalRead(LEFT_IR);
  rightSensor = digitalRead(RIGHT_IR);
  
  // Print sensor values to serial monitor
  Serial.print(leftSensor);
  Serial.print("       ");
  Serial.print(rightSensor);
  Serial.print("       ");
  
  // Line following logic
  if (leftSensor == LOW && rightSensor == LOW) {
    // Both sensors on line - move forward
    forward();
    Serial.println("Forward");
  } 
  else if (leftSensor == LOW && rightSensor == HIGH) {
    // Left sensor on line - turn left
    turnLeft();
    Serial.println("Left");
  } 
  else if (leftSensor == HIGH && rightSensor == LOW) {
    // Right sensor on line - turn right
    turnRight();
    Serial.println("Right");
  } 
  else {
    // No line detected - stop or search
    stopMotors();
    Serial.println("Stop");
  }
  
  delay(100); // Small delay to make serial output readable
}

// Motor control functions
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, baseSpeed);
  analogWrite(ENB, baseSpeed);
}

void turnLeft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, turnSpeed);
  analogWrite(ENB, turnSpeed);
}

void turnRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, turnSpeed);
  analogWrite(ENB, turnSpeed);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

is ko vs vode ma kis name sa file banaoa