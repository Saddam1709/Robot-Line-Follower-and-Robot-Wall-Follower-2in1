// === Pin Ultrasonic ===
// Sensor kiri
#define TRIG_L 9
#define ECHO_L 8

// Sensor tengah
#define TRIG_C 11
#define ECHO_C 10

// Sensor kanan
#define TRIG_R 13
#define ECHO_R 12


// === Pin Motor Driver L298N ===
#define ENA 5    // PWM
#define IN1 7
#define IN2 4
#define IN3 3
#define IN4 2
#define ENB 6    // PWM


// === Pin Sensor IR ===
#define IR_L A0
#define IR_R A1


// === Variabel Global ===
int distL, distC, distR;
int irL, irR;

int speedMotor = 80;   // bisa disesuaikan


// === Fungsi baca satu ultrasonic ===
long readUltrasonic(int trigPin, int echoPin) {

  delayMicroseconds(5);

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 40000);

  if (duration == 0) return 300;
  return duration * 0.034 / 2;
}



// === Gerak Motor ===
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speedMotor);
  analogWrite(ENB, speedMotor);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speedMotor);
  analogWrite(ENB, speedMotor);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speedMotor);
  analogWrite(ENB, speedMotor);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speedMotor);
  analogWrite(ENB, speedMotor);
}

void stopMove() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}



// === Setup ===
void setup() {
  Serial.begin(9600);

  pinMode(TRIG_L, OUTPUT);
  pinMode(ECHO_L, INPUT_PULLUP);

  pinMode(TRIG_C, OUTPUT);
  pinMode(ECHO_C, INPUT);

  pinMode(TRIG_R, OUTPUT);
  pinMode(ECHO_R, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IR_L, INPUT);
  pinMode(IR_R, INPUT);

  stopMove();
  Serial.println("Robot 3 Ultrasonik + 2 IR Siap Jalan!");
}



// === LOOP UTAMA ===
void loop() {

  // --- Baca Ultrasonik ---
distL = readUltrasonic(TRIG_L, ECHO_L);
distC = readUltrasonic(TRIG_C, ECHO_C);
distR = readUltrasonic(TRIG_R, ECHO_R);

  // --- Baca IR ---
  irL = analogRead(IR_L);
  irR = analogRead(IR_R);

  Serial.print("L: "); Serial.print(distL);
  Serial.print(" | C: "); Serial.print(distC);
  Serial.print(" | R: "); Serial.print(distR);
  Serial.print(" | IR_L: "); Serial.print(irL);
  Serial.print(" | IR_R: "); Serial.println(irR);

  int batas = 20;
  int irThresh = 400;   // sesuaikan dengan IR kamu


  // ==========================
  // PRIORITAS 1: SENSOR IR
  // ==========================

  // Jika IR kiri mendeteksi garis/tepi
  if (irL < irThresh && irR > irThresh) {
    turnRight();
    delay(120);
    return;
  }

  // Jika IR kanan mendeteksi garis/tepi
  if (irR < irThresh && irL > irThresh) {
    turnLeft();
    delay(120);
    return;
  }

  // Jika kedua IR mendeteksi tepi
  if (irL < irThresh && irR < irThresh) {
    moveBackward();
    delay(200);
    return;
  }


  // ==========================
  // PRIORITAS 2: ULTRASONIK
  // ==========================

  if (distC < batas) {
    moveBackward();
    delay(100);

    if (distL > distR) turnLeft();
    else turnRight();
    
    delay(120);
  }
  else if (distL < batas) {
    turnRight();
    delay(100);
  }
  else if (distR < batas) {
    turnLeft();
    delay(100);
  }
  else {
    moveForward();
  }

  delay(40);
}