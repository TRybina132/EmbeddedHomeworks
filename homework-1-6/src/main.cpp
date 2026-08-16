#include <Arduino.h>

// При бітності АЦП 12 біт та ADC_11db похибка зазвичай мала не перевищує 0.01 В
// При недостатньому освітленні опір фоторезистора збільшується, зменшуе напругу: 
// ADC Value: 363
// Voltage: 0.293 V
// Voltage (from function): 0.288 V
// Bias: 0.004527 V
// При збільшеному оствітленні опір фоторезистора зменюшуючи, збільшуючи напругу:
// ADC Value: 453
// Voltage: 0.365 V
// Voltage (from function): 0.365 V
// Bias: 0.000055 V

// Зміна бітності АЦП
// 12 бітність АЦП, яка стоїть за замовчуванням є найбільш точною

#define ADC_PIN 18

void setup() {
  Serial.begin(115200);

  pinMode(ADC_PIN, INPUT);  
  
  // Встановлюємо атенюацію для піну ADC_PIN оскільки напруга не перевищує 1В, ADC_0db зменшує вхідну напругу до 1.1V 
  analogSetPinAttenuation(ADC_PIN, ADC_0db); 
}

void loop() {
  int adcValue = analogRead(ADC_PIN);
  // Тоді у формулі дільника напруги треба використовувати 1.1 V, що є максимальною напругою на вході АЦП при атенюації ADC_0db 
  double voltage = (adcValue / 4095.0) * 1.1; 
  double voltageFromFunction = analogReadMilliVolts(ADC_PIN) / 1000.0;
  float error = abs(voltage - voltageFromFunction); 

  
  // unsigned long t = millis();
  // Serial.print(t);
  // Serial.print(",");
  // Serial.println(voltage, 4);

  Serial.println("ADC Value: " + String(adcValue));
  Serial.println("Voltage: " + String(voltage, 3) + " V");
  Serial.println("Voltage (from function): " + String(voltageFromFunction, 3) + " V");
  Serial.println("Bias: " + String(error, 6) + " V");
  delay(100);
}