#include <PID_v1.h>
#include <max6675.h>

const int SO_PIN = 4;
const int CS_PIN = 5;
const int SCK_PIN = 6;
const int ZERO_CROSS_PIN = 2;
const int DIMMER_PIN = 3;

double TEMP_SETPOINT = 60.0;

double temperatureC = 0.0;
double simulatedTemp = 50.0;
double pidOutput = 50.0;

double Kp = 2.0;
double Ki = 0.5;
double Kd = 0.1;

MAX6675 thermocouple(SCK_PIN, CS_PIN, SO_PIN);
PID temperaturePID(
  &temperatureC,
  &pidOutput,
  &TEMP_SETPOINT,
  Kp,
  Ki,
  Kd,
  DIRECT
);

bool useSimulatedTemperature = true;
bool temperatureIncreasing = true;
unsigned long previousTemperatureUpdate = 0;

void zeroCrossingDetect();

void setup() {
  Serial.begin(9600);
  pinMode(ZERO_CROSS_PIN, INPUT);
  pinMode(DIMMER_PIN, OUTPUT);

  temperaturePID.SetMode(AUTOMATIC);
  temperaturePID.SetOutputLimits(10, 200);

  attachInterrupt(
    digitalPinToInterrupt(ZERO_CROSS_PIN),
    zeroCrossingDetect,
    RISING
  );

  Serial.println("PID-controlled AC dimmer with MAX6675");
  if (useSimulatedTemperature) {
    Serial.println("Running in simulated temperature mode.");
  } else {
    Serial.println("Running with MAX6675 temperature readings.");
  }
}

void loop() {
  const unsigned long currentMillis = millis();

  if (currentMillis - previousTemperatureUpdate >= 1000) {
    previousTemperatureUpdate = currentMillis;

    if (useSimulatedTemperature) {
      if (temperatureIncreasing) {
        simulatedTemp += 0.5;
        if (simulatedTemp >= TEMP_SETPOINT + 10.0) {
          temperatureIncreasing = false;
        }
      } else {
        simulatedTemp -= 0.5;
        if (simulatedTemp <= TEMP_SETPOINT - 10.0) {
          temperatureIncreasing = true;
        }
      }
      temperatureC = simulatedTemp;
    } else {
      temperatureC = thermocouple.readCelsius();
    }

    temperaturePID.Compute();

    Serial.print("Temperature: ");
    Serial.print(temperatureC);
    Serial.println(" C");

    Serial.print("PID output (brightness delay): ");
    Serial.println((int)pidOutput);
  }
}

void zeroCrossingDetect() {
  if (pidOutput > 0) {
    delayMicroseconds((int)pidOutput);
    digitalWrite(DIMMER_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(DIMMER_PIN, LOW);
  }
}
