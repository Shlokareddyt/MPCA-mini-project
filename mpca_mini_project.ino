// 1. PIN DEFINITIONS
const int ir1 = 5;      
const int ir2 = 6;      

const int blue1 = 3;   // PWM Safety
const int red1 = 13;   // Built-in Resistor Safety
const int blue2 = 10;  // PWM Safety
const int red2 = 11;   // PWM Safety

const int buzzer = 7;   
const int trigPin = 8;  
const int echoPin = 9;  

void setup() {
  Serial.begin(9600);
  
  pinMode(ir1, INPUT);
  pinMode(ir2, INPUT);
  pinMode(echoPin, INPUT);

  pinMode(blue1, OUTPUT);
  pinMode(red1, OUTPUT); 
  pinMode(blue2, OUTPUT);
  pinMode(red2, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(trigPin, OUTPUT);

  Serial.println("--- 2-Slot System: Serial Debug Active ---");
}

void loop() {
  // --- PART A: READ IR SENSORS ---
  int s1 = digitalRead(ir1);
  int s2 = digitalRead(ir2);

  // --- PART B: ULTRASONIC DISTANCE ---
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;

  // --- PART C: LED LOGIC (Safety Mode) ---
  // Slot 1
  if (s1 == LOW) { 
    digitalWrite(red1, HIGH); 
    analogWrite(blue1, 0);    
  } else {
    digitalWrite(red1, LOW);
    analogWrite(blue1, 20);   
  }

  // Slot 2
  if (s2 == LOW) { 
    analogWrite(red2, 20);    
    analogWrite(blue2, 0);
  } else {
    analogWrite(red2, 0);
    analogWrite(blue2, 20);   
  }

  // --- PART D: BUZZER ALARM ---
  if (distance > 1 && distance < 8) {
    tone(buzzer, 1000); // Simple beep for safety
  } else {
    noTone(buzzer);
  }

  // --- PART E: SERIAL OUTPUT (The Report) ---
  Serial.print("Slot 1: "); 
  Serial.print(s1 == LOW ? "[FULL] " : "[EMPTY] ");
  
  Serial.print("| Slot 2: "); 
  Serial.print(s2 == LOW ? "[FULL] " : "[EMPTY] ");
  
  Serial.print("| Distance: "); 
  Serial.print(distance); 
  Serial.println("cm");

  delay(200); // Slows down the screen so you can read it
}