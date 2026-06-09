// ============================================
// Smart Street Light System
// 3 LEDs | LDR | PIR | PWM Dimming
// ============================================

// --- PIN DEFINITIONS ---
#define LDR_PIN A0  // LDR sensor (analog input)
#define PIR_PIN 2   // PIR sensor (digital input)
#define LED1_PIN 9  // LED 1 (PWM)
#define LED2_PIN 10 // LED 2 (PWM)
#define LED3_PIN 11 // LED 3 (PWM)

// --- THRESHOLDS (tune these during demo) ---
#define LDR_DARK_THRESHOLD 500 // below = dark, above = bright
                               // (0=very dark, 1023=very bright)
#define DIM_BRIGHTNESS 60      // brightness when no motion (0-255)
#define FULL_BRIGHTNESS 255    // brightness when motion detected
#define MOTION_HOLD_TIME 5000  // ms to stay bright after motion stops

// --- GLOBAL VARIABLES ---
unsigned long motionLastSeen = 0;
bool isDark = false;
bool motionDetected = false;

// ============================================
void setup()
{
    pinMode(PIR_PIN, INPUT);
    pinMode(LED1_PIN, OUTPUT);
    pinMode(LED2_PIN, OUTPUT);
    pinMode(LED3_PIN, OUTPUT);

    Serial.begin(9600); // optional: for debugging
    delay(2000);        // allow PIR sensor to stabilize on power-up
}

// ============================================
void loop()
{

    // --- STEP 1: READ LDR (ambient light) ---
    int ldrValue = analogRead(LDR_PIN);
    isDark = (ldrValue < LDR_DARK_THRESHOLD);

    // --- STEP 2: READ PIR (motion) ---
    int pirState = digitalRead(PIR_PIN);
    if (pirState == HIGH)
    {
        motionDetected = true;
        motionLastSeen = millis(); // reset hold timer
    }

    // check if hold time has expired
    if (millis() - motionLastSeen > MOTION_HOLD_TIME)
    {
        motionDetected = false;
    }

    // --- STEP 3: DECIDE LED BRIGHTNESS ---
    int brightness = 0;

    if (!isDark)
    {
        // Daytime: LEDs OFF regardless of motion
        brightness = 0;
    }
    else if (motionDetected)
    {
        // Night + motion: FULL brightness
        brightness = FULL_BRIGHTNESS;
    }
    else
    {
        // Night + no motion: DIM (energy saving)
        brightness = DIM_BRIGHTNESS;
    }

    // --- STEP 4: APPLY TO ALL 3 LEDs via PWM ---
    analogWrite(LED1_PIN, brightness);
    analogWrite(LED2_PIN, brightness);
    analogWrite(LED3_PIN, brightness);

    // --- STEP 5: DEBUG OUTPUT (remove if not needed) ---
    Serial.print("LDR: ");
    Serial.print(ldrValue);
    Serial.print(" | Dark: ");
    Serial.print(isDark);
    Serial.print(" | Motion: ");
    Serial.print(motionDetected);
    Serial.print(" | Brightness: ");
    Serial.println(brightness);

    delay(100); // small loop delay for stability
}