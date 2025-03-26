// PID Controller — tunable PID loop driving a simulated plant (Serial Plotter).

#include <Arduino.h>

double Kp = 2.0, Ki = 0.5, Kd = 0.1;

double setpoint = 50.0;
double process  = 20.0;
double integral = 0.0, prevError = 0.0;

const double DT = 0.05;

double plantStep(double control) {
  double loss = 0.5;
  process += (control * 0.02) - loss * DT;
  return process;
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("setpoint,process,control");
}

void loop() {
  double error = setpoint - process;
  integral += error * DT;
  double derivative = (error - prevError) / DT;
  prevError = error;

  double control = Kp * error + Ki * integral + Kd * derivative;
  if (control < 0) {
    control = 0;
  } else if (control > 100) {
    control = 100;
  }

  plantStep(control);

  Serial.printf("%.2f,%.2f,%.2f\n", setpoint, process, control);

  static uint32_t t = 0;
  if (millis() - t > 8000) {
    t = millis();
    setpoint = (setpoint == 50.0) ? 75.0 : 50.0;
  }

  delay((int)(DT * 1000));
}
