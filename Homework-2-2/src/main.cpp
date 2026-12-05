#include <Arduino.h>

#define RELAY_PIN   18
#define CONTACT_PIN 17
#define BUTTON_PIN  0      // BOOT button
#define RUNS        10

volatile uint32_t firstEdge = 0;
volatile uint32_t lastEdge  = 0;
volatile uint16_t edgeCount = 0;

volatile bool startRequested = false;
volatile uint32_t lastButtonMs = 0;

void IRAM_ATTR onContact() {
  uint32_t t = micros();
  if (edgeCount == 0) firstEdge = t;   // first edge = real switching moment
  lastEdge = t;                        // later edges = bounce
  edgeCount++;
}

void IRAM_ATTR onButton() {
  uint32_t now = millis();
  if (now - lastButtonMs > 200) {      // debounce the button
    startRequested = true;
    lastButtonMs = now;
  }
}

void relayOn()  { pinMode(RELAY_PIN, OUTPUT); digitalWrite(RELAY_PIN, LOW);  }   // active LOW
void relayOff() { pinMode(RELAY_PIN, INPUT); }

// Switch the relay, return delay to first contact edge in us (-1 = no edge)
long measure(bool turnOn, uint32_t &bounceUs, uint16_t &edges) {
  edgeCount = 0;
  uint32_t t0 = micros();
  if (turnOn) relayOn(); else relayOff();
  delay(50);                           // wait for contact + bounce to finish

  if (edgeCount == 0) return -1;
  bounceUs = lastEdge - firstEdge;
  edges = edgeCount;
  return (long)(firstEdge - t0);
}

void runMeasurements() {
  long onSum = 0, offSum = 0;
  int onOk = 0, offOk = 0;

  Serial.println("Run | ON (us) | bounce (us/edges) | OFF (us)");
  for (int i = 1; i <= RUNS; i++) {
    uint32_t bounce = 0; uint16_t e = 0, dummyE = 0; uint32_t dummyB = 0;

    long on = measure(true, bounce, e);
    delay(500);
    long off = measure(false, dummyB, dummyE);
    delay(500);

    Serial.printf("%3d | %7ld | %6lu / %u | %7ld\n",
                  i, on, (unsigned long)bounce, e, off);
    if (on  >= 0) { onSum  += on;  onOk++;  }
    if (off >= 0) { offSum += off; offOk++; }
  }
  if (onOk)  Serial.printf("Average ON : %.2f ms (%d valid)\n", onSum  / (float)onOk  / 1000.0, onOk);
  if (offOk) Serial.printf("Average OFF: %.2f ms (%d valid)\n", offSum / (float)offOk / 1000.0, offOk);
}

void setup() {
  Serial.begin(115200);
  digitalWrite(RELAY_PIN, HIGH);       // set level first, so no click at boot
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(CONTACT_PIN, INPUT_PULLUP);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(CONTACT_PIN), onContact, CHANGE);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButton, FALLING);
  Serial.println("Press BOOT to start measurements");
}

void loop() {
  if (startRequested) {
    startRequested = false;
    runMeasurements();
  }
}


// #include <Arduino.h>

// #define RELAY_PIN  18
// #define READER_PIN  15
// #define BUTTON_PIN 0      // BOOT button, or change to your pin

// volatile bool pressed = false;
// volatile uint32_t lastIsr = 0;
// volatile uint32_t lastPress = 0;
// bool relayState = LOW;
// int iteration = 0;
// volatile int delayResults[10] = {};   
// int lastSignalTime;
// bool measurementRequested = false;

// void turnRelayOn()
// { 
//   pinMode(RELAY_PIN, OUTPUT);
//   digitalWrite(RELAY_PIN, LOW);
// }

// void turnRelayOff() 
// { 
//   pinMode(RELAY_PIN, INPUT); 
// }


// void doMeasurement() {
//   for (iteration = 0; iteration < 10; iteration++) {
//     lastSignalTime = millis();
//     turnRelayOn();
//     delay(1000);
//     turnRelayOff();
//   }

//   for (iteration = 0; iteration < 10; iteration++) {
//     Serial.println("Iteration " + String(iteration) + ": " + String(delayResults[iteration]) + " ms");
//   }
// }  

// void IRAM_ATTR onButton() {
//   measurementRequested = true;
//   // uint32_t now = millis();
//   // if (now - lastIsr > 50) {
//   //   lastPress = now;
//   //   relayState = !relayState;
//   //   if (relayState) {
//   //     turnRelayOn();
//   //   } else {
//   //     turnRelayOff();
//   //   }
//   //   lastIsr = now;
//   // }
// }

// void IRAM_ATTR onTurnedOn() {
//   long turnedOn = millis();
//   delayResults[iteration] = turnedOn - lastSignalTime;
// }

// void setup() {
//   Serial.begin(115200);
//   pinMode(RELAY_PIN, OUTPUT);
//   pinMode(BUTTON_PIN, INPUT_PULLUP);
//   pinMode(READER_PIN, INPUT_PULLUP);
//     digitalWrite(RELAY_PIN, HIGH);
//   attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButton, FALLING);
//   attachInterrupt(digitalPinToInterrupt(READER_PIN), onTurnedOn, CHANGE);
// }

// void loop() {
//     if (measurementRequested) {
//         measurementRequested = false;
//         doMeasurement();
//     }
//     // int readerState = digitalRead(READER_PIN);
  
//     // Serial.println("Reader is " + String(readerState));
//     // delay(1000);
// }

