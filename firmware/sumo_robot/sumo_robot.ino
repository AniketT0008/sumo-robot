/**************************************************
 * AUTONOMOUS SUMO ROBOT - Arduino
 *
 * TEJ200 school project
 *  - Differential drive + L298N
 *  - Front ultrasonic (opponent detection)
 *  - Dual IR downward sensors (black boundary)
 *  - LEDs light when opponent is acquired
 *
 * Ring: white interior, black outer tape.
 * Mode: place both robots, power on, wait for attack.
 *
 * Reconstructed from TEJ200 Lab Report user manual +
 * hardware visible on the competition photo (IR array + gearbox motors).
 * Tune thresholds for your exact sensors / lighting.
 **************************************************/

// ----------- MOTOR DRIVER (L298N) -----------
const int IN1 = 2;
const int IN2 = 3;
const int IN3 = 4;
const int IN4 = 5;
const int ENA = 9;  // PWM
const int ENB = 10; // PWM

// ----------- SENSORS -----------
const int TRIG = 7;
const int ECHO = 8;
const int IR_LEFT = A0;   // analog: higher = more reflection (white)
const int IR_RIGHT = A1;
const int LED_LEFT = 12;
const int LED_RIGHT = 13;

// ----------- TUNABLES -----------
const int SEARCH_SPEED = 110;
const int ATTACK_SPEED = 200;
const int OPPONENT_CM = 35;     // attack if closer than this
const int EDGE_THRESHOLD = 400; // below = black tape (calibrate!)
const int SEARCH_TURN_MS = 40;

enum Mode { SEARCH, ATTACK, EDGE_RECOVER };
Mode mode = SEARCH;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(LED_LEFT, OUTPUT);
  pinMode(LED_RIGHT, OUTPUT);

  stopMotors();
  Serial.begin(9600);
  Serial.println("Sumo robot ready — place in ring, mode active");
  delay(3000); // competition start delay
}

void loop() {
  int irL = analogRead(IR_LEFT);
  int irR = analogRead(IR_RIGHT);
  int dist = getDistanceCm();

  bool edgeL = irL < EDGE_THRESHOLD;
  bool edgeR = irR < EDGE_THRESHOLD;
  bool seeOpponent = dist > 0 && dist < OPPONENT_CM;

  digitalWrite(LED_LEFT, seeOpponent ? HIGH : LOW);
  digitalWrite(LED_RIGHT, seeOpponent ? HIGH : LOW);

  Serial.print("IR L/R: ");
  Serial.print(irL);
  Serial.print("/");
  Serial.print(irR);
  Serial.print("  cm: ");
  Serial.println(dist);

  // Priority 1: don't leave the ring
  if (edgeL || edgeR) {
    mode = EDGE_RECOVER;
    stopMotors();
    delay(30);
    moveBackward(ATTACK_SPEED);
    delay(250);
    if (edgeL && !edgeR) turnRight(SEARCH_SPEED, 280);
    else if (edgeR && !edgeL) turnLeft(SEARCH_SPEED, 280);
    else turnLeft(SEARCH_SPEED, 350); // both → pivot away
    stopMotors();
    mode = SEARCH;
    return;
  }

  // Priority 2: attack
  if (seeOpponent) {
    mode = ATTACK;
    moveForward(ATTACK_SPEED);
    return;
  }

  // Priority 3: search (slow spin / arc)
  mode = SEARCH;
  turnRight(SEARCH_SPEED, SEARCH_TURN_MS);
}

int getDistanceCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH, 25000);
  if (duration == 0) return 999;
  return (int)(duration * 0.034 / 2);
}

void moveForward(int speed) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward(int speed) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft(int speed, int ms) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  delay(ms);
}

void turnRight(int speed, int ms) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  delay(ms);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}
