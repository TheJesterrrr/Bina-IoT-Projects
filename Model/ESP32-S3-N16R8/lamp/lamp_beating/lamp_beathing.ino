#define RGB_PIN 48 // Pin LED RGB bawaan ESP32-S3 N16R8

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("=== ESP32-S3 N16R8 Base Ready ===");
}

void loop() {
    // Menerang pelan-pelan (Putih)
    for (int i = 0; i <= 255; i++) {
        neopixelWrite(RGB_PIN, i, i, i);
        delay(8);
    }

    // Meredup pelan-pelan
    for (int i = 255; i >= 0; i--) {
        neopixelWrite(RGB_PIN, i, i, i);
        delay(8);
    }
}
