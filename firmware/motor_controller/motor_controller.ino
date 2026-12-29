// RoboVaayu - Level 1 motor controller (ESP32 + L298N)
// PLACEHOLDER PINS: confirm against docs/wiring.md once parts arrive.

// ---- Pin map (placeholders) ----
const int ENA = 25;  // left motor speed (PWM)
const int IN1 = 26;  // left motor direction
const int IN2 = 27;
const int ENB = 13;  // right motor speed (PWM)
const int IN3 = 32;  // right motor direction
const int IN4 = 33;

// ---- Settings ----
const int PWM_FREQ = 1000;                 // Hz
const int PWM_RES = 8;                     // 8 bits = speed 0..255
const unsigned long WATCHDOG_MS = 500;     // stop if no command for this long
const int DEFAULT_SPEED = 150;

unsigned long lastCommandMs = 0;
bool motorsRunning = false;

// speed: -255..255. Positive = forward, negative = backward, 0 = stop.
void setMotor(int inA, int inB, int en, int speed) {
  speed = constrain(speed, -255, 255);
  if (speed > 0) {
    digitalWrite(inA, HIGH);
    digitalWrite(inB, LOW);
  } else if (speed < 0) {
    digitalWrite(inA, LOW);
    digitalWrite(inB, HIGH);
  } else {
    digitalWrite(inA, LOW);
    digitalWrite(inB, LOW);
  }
  ledcWrite(en, abs(speed));
}

void drive(int left, int right) {
  setMotor(IN1, IN2, ENA, left);
  setMotor(IN3, IN4, ENB, right);
  motorsRunning = (left != 0 || right != 0);
}

void stopMotors() {
  drive(0, 0);
}

void handleLine(String line) {
  line.trim();
  if (line.length() == 0) return;

  char cmd = toupper(line.charAt(0));
  int speed = DEFAULT_SPEED;
  if (line.length() > 1) {
    speed = constrain(line.substring(1).toInt(), 0, 255);
  }

  switch (cmd) {
    case 'F': drive(speed, speed);   break;
    case 'B': drive(-speed, -speed); break;
    case 'L': drive(-speed, speed);  break;  // pivot left
    case 'R': drive(speed, -speed);  break;  // pivot right
    case 'S': stopMotors();          break;
    default:
      Serial.println("ERR unknown command");
      return;
  }
  lastCommandMs = millis();
  Serial.println("OK");
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // ESP32 Arduino core 3.x API
  ledcAttach(ENA, PWM_FREQ, PWM_RES);
  ledcAttach(ENB, PWM_FREQ, PWM_RES);

  stopMotors();  // always start stopped
  Serial.println("RoboVaayu motor controller ready");
}

void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    handleLine(line);
  }

  // Safety watchdog
  if (motorsRunning && (millis() - lastCommandMs > WATCHDOG_MS)) {
    stopMotors();
    Serial.println("WATCHDOG STOP");
  }
}