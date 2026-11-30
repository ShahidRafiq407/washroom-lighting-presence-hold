// --- PIN DEFINITIONS ---
#define TRIG_PIN 9
#define ECHO_PIN 8
#define PIR_PIN 3
#define LDR_PIN 2
#define RELAY_PIN 7

// --- RELAY CONFIGURATION ---
#define RELAY_ON LOW    // Active-LOW relay ke liye
#define RELAY_OFF HIGH

// --- SENSOR STATES ---
#define DARK_STATE HIGH // LDR andhere me HIGH deta hai (agar ulta ho to isey LOW kar dena)

// --- SYSTEM PARAMETERS ---
const int DIST_THRESHOLD = 50;           // Darwaze ki chaurayi se thora kam (cm me)
const unsigned long HOLD_TIME = 120000;  // 2 Minutes (120,000 milliseconds)

unsigned long lastMovementTime = 0;
bool isLightOn = false;

void setup() {
  Serial.begin(9600);
  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);
  
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF); // Startup par light band rakho
  
  Serial.println("System Booted: Master-Slave Architecture");
  delay(2000); // PIR sensor ko warm-up hone ke liye 2 second do
}

// Ultrasonic Non-Blocking Function
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 30ms timeout taake processor hang na ho
  long duration = pulseIn(ECHO_PIN, HIGH, 30000); 
  if (duration == 0) return 999; 

  return duration * 0.034 / 2;
}

void loop() {
  bool isDark = (digitalRead(LDR_PIN) == DARK_STATE);
  
  // LOGIC PHASE 1: ENTRANCE DETECTION (Master)
  if (!isLightOn && isDark) {
    long distance = getDistance();
    
    // Agar koi darwaze se guzra
    if (distance > 0 && distance < DIST_THRESHOLD) {
      digitalWrite(RELAY_PIN, RELAY_ON);
      isLightOn = true;
      lastMovementTime = millis(); // Timer start kiya
      Serial.println(">>> TRIGGER: Banda andar aya, Light ON");
    }
  }

  // LOGIC PHASE 2: PRESENCE HOLD (Slave)
  if (isLightOn) {
    bool pirDetected = digitalRead(PIR_PIN);
    
    // Agar PIR ko movement ya body heat mili, timer dobara 0 se shuru
    if (pirDetected == HIGH) {
      lastMovementTime = millis();
      Serial.println("Presence Detected: Timer Reset");
    }

    // LOGIC PHASE 3: TIMEOUT & EXIT
    // Agar timer expire ho gaya (2 minute tak koi movement nahi mili)
    if (millis() - lastMovementTime >= HOLD_TIME) {
      digitalWrite(RELAY_PIN, RELAY_OFF);
      isLightOn = false;
      Serial.println(">>> TIMEOUT: Room khali hai, Light OFF");
    }
  }

  // Day-Time Override: Agar galti se light din me on ho jaye to force off karo
  if (isLightOn && !isDark) {
    digitalWrite(RELAY_PIN, RELAY_OFF);
    isLightOn = false;
    Serial.println(">>> DAYLIGHT OVERRIDE: Light OFF");
  }

  delay(50); // Loop stability
}
