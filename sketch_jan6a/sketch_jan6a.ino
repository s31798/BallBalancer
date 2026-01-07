#include <Servo.h>

#define SERVO_PIN 9
#define SENSOR_PIN A0

Servo servo;
double target = 0;
size_t last_update =0;
double last_error = 0.0;
double integral = 0.0;
void setup() {
  Serial.begin(9600);
  servo.attach(SERVO_PIN);
  last_update = millis();
  Serial.println("(0-180): ");
}

int read_input(int last) {
  if (Serial.available() > 0) {
    int incoming = Serial.parseInt();
    while (Serial.available() > 0 && !isDigit(Serial.peek())) {
      Serial.read();
    }
    incoming = constrain(incoming, -14, 14);
    Serial.print("Moved to: ");
    Serial.println(incoming);
//reset pid
    integral = 0;
    last_error = 0;


    return incoming; 
  }
  
  return last;
}

float read_distance(int num_iter){
  float sum = 0;
  for(int i=0; i < num_iter; i++){
    sum+=analogRead(A0);
  }
  sum /= num_iter;
 // Serial.println(sum);

 //{(sum at ruler 14)^a * b = 14
 // (sum at ruler 42)^a * b = 42
//                  a            b
  return pow(sum, -1.5667 ) * 149710;
}

float read_ball_ruler_point( ){
return read_distance(200) - 28;}

const double Kp = 2.8;
const double Ki = 0.0;
const double Kd = 0.8;
 
const int flat_angle = 90;       
double error = 0.0;
double angle_adjustment = 0.0;   


double derivative = 0.0;

size_t update_time_ms = 150;    

double left_speed = 0.0;
double right_speed = 0.0;

void PID(){
    double dt = update_time_ms / 1000.0;

    int position = read_ball_ruler_point(); //TODO: sensors
    error = position - target;
    
    integral += error * dt;
    derivative = (error - last_error) / dt;
    
    angle_adjustment = Kp * error + integral * Ki + derivative * Kd;
    last_error = error;
}

void loop() {
  target = read_input(target);
  size_t current_time = millis();
  if(current_time - last_update > update_time_ms){
    Serial.println(target);
    last_update = current_time;
    PID();
    int new_angle = flat_angle + round(angle_adjustment);
    new_angle = constrain(new_angle, 0, 180);
    servo.write(new_angle);
  }
  // Serial.println(read_distance(200));
  // delay(15);
 



}