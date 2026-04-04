#include <Servo.h>

Servo shoulder, biceps, wrist, gripper;
int posShoulder = 90, posBiceps = 150, posWrist = 105, posGripper = 90;
const int defShoulder = 90, defBiceps = 150, defWrist = 105, defGripper = 90;
int stepShoulder = 90, stepBiceps = 80, stepWrist = 50, stepGripper = 20;

void setup() {
  shoulder.attach(5);
  biceps.attach(6);
  wrist.attach(7);
  gripper.attach(9);

  shoulder.write(posShoulder);
  biceps.write(posBiceps);
  wrist.write(posWrist);
  gripper.write(posGripper);

  Serial.begin(9600);
  Serial.println("Система готова. Ожидание команд (w,a,s,d,q,e,z,x,c,f)...");
}

void handleMovement(Servo &motor, int &currentPos, int step, bool positive, const char* label) {
  int targetPos = positive ? currentPos + step : currentPos - step;
  
  if (targetPos > 180) {targetPos = 180; Serial.println("Выход за пределы возможного движения!");}
  if (targetPos < 0) {targetPos = 0; Serial.println("Выход за пределы возможного движения!");}

  Serial.print(label);
  Serial.println(positive ? ": Движение вперед/вверх" : ": Движение назад/вниз");

  int distance = abs(targetPos - currentPos);
  for (int i = 1; i <= distance; i++) {
    currentPos > targetPos ? currentPos-- : currentPos++;
    motor.write(currentPos);
    
    int currentDelay = 20 - (i * 15 / distance); 
    delay(currentDelay);
  }
}

void homeAllJoints() {
  Serial.println("Возврат в исходное положение...");
  while (posShoulder != defShoulder || posBiceps != defBiceps || posWrist != defWrist || posGripper != defGripper) {
    
    if (posShoulder != defShoulder) posShoulder > defShoulder ? posShoulder-- : posShoulder++;
    if (posBiceps != defBiceps) posBiceps > defBiceps ? posBiceps-- : posBiceps++;
    if (posWrist != defWrist) posWrist > defWrist ? posWrist-- : posWrist++;
    if (posGripper != defGripper) posGripper > defGripper ? posGripper-- : posGripper++;

    shoulder.write(posShoulder);
    biceps.write(posBiceps);
    wrist.write(posWrist);
    gripper.write(posGripper);
    delay(10);
  }
  Serial.println("Парковка завершена.");
}

void setStep(int _stepShoulder, int _stepBiceps, int _stepWrist, int _stepGripper) {
  stepShoulder = _stepShoulder;
  stepBiceps = _stepBiceps;
  stepWrist = _stepWrist;
  stepGripper = _stepGripper;
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();

    switch (command) {
      case 'a': handleMovement(shoulder, posShoulder, stepShoulder, true, "Плечо"); break;
      case 'd': handleMovement(shoulder, posShoulder, stepShoulder, false, "Плечо"); break;
      
      case 'w': handleMovement(biceps, posBiceps, stepBiceps, true, "Бицепс"); break;
      case 's': 
        if (posWrist != defWrist) {
          bool direction = (defWrist > posWrist);
          int distance = abs(defWrist - posWrist);
          handleMovement(wrist, posWrist, distance, direction, "Кисть");
        }
        handleMovement(biceps, posBiceps, stepBiceps, false, "Бицепс"); 
        break;
      
      case 'q': 
        if (posBiceps < 140) Serial.println("Блокировка: Сначала поднимите бицепс!");
        else handleMovement(wrist, posWrist, stepWrist, true, "Кисть"); 
        break;
      case 'e': 
        if (posBiceps < 140) Serial.println("Блокировка: Сначала поднимите бицепс!");
        else handleMovement(wrist, posWrist, stepWrist, false, "Кисть"); 
        break;
      
      case 'x': handleMovement(gripper, posGripper, stepGripper, true, "Захват"); break;
      case 'c': handleMovement(gripper, posGripper, stepGripper, false, "Захват"); break;
      
      case 'z': homeAllJoints(); break;
      case 'f':
        homeAllJoints();
        posBiceps += 50;
        posShoulder += 30;
        biceps.write(posBiceps);
        shoulder.write(posShoulder);
        delay(100);
        posShoulder -= 50;
        posGripper += 30;
        shoulder.write(posShoulder);
        gripper.write(posGripper);
        delay(100);
        posGripper = 40;
        gripper.write(posGripper);
        delay(100);
        posWrist += 20;
        wrist.write(posWrist);
        delay(200);
        homeAllJoints();
        break;

      case '1': setStep(10, 10, 10, 5); Serial.println("Шаг изменен (10, 10, 10, 5)"); break;
      case '3': setStep(90, 75, 60, 25); Serial.println("Шаг изменен (90, 75, 60, 25)"); break;
      case '2': setStep(60, 50, 30, 10); Serial.println("Шаг изменен (60, 50, 30, 10)"); break;
      case '4': setStep(170, 90, 95, 45); Serial.println("Шаг изменен (170, 90, 95, 45)"); break;
    }
  }
}
