#include <Servo.h>

#define SERVO_PIN 22

Servo servo;
int target = 0;

void setup() {
  Serial.begin(9600);
  servo.attach(SERVO_PIN);
  Serial.println("(0-180): ");
}

int read_input(int last) {
  if (Serial.available() > 0) {
    int incoming = Serial.parseInt();
    while (Serial.available() > 0 && !isDigit(Serial.peek())) {
      Serial.read();
    }
    incoming = constrain(incoming, 0, 180);
    
    Serial.print("Moved to: ");
    Serial.println(incoming);
    return incoming; 
  }
  
  return last;
}
const double Kp = 1.0;
const double Ki = 0.005;
const double Kd = 0.5;

const double set_point = 5; // target    
const int flat_angle = 90;       
double error = 0.0;
double angle_adjustment = 0.0;   


double last_error = 0.0;
double integral = 0.0;
double derivative = 0.0;
size_t last_update = millis();
size_t update_time_ms = 150;    

double left_speed = 0.0;
double right_speed = 0.0;

void PID(){
    double dt = update_time_ms / 1000;

    int position ; //TODO: sensors
    error = set_point - position;
    
    integral += error * dt;
    derivative = (error - last_error) / dt;
    
    angle_adjustment = Kp * error + integral * Ki + derivative * Kd;
    last_error = error;
}

void loop() {
 
  size_t current_time = millis();
  if(current_time - last_update > update_time_ms){
    last_update = current_time;
    PID();
    new_angle = flat_angle + angle_adjustment;
    servo.write(new_angle);
  }
  target = read_input(target);
}