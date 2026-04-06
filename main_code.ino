#include <Servo.h>

Servo shoulder, biceps, wrist, gripper;
int posShoulder = 90, posBiceps = 150, posWrist = 105, posGripper = 90;
const int defShoulder = 90, defBiceps = 150, defWrist = 105, defGripper = 90;
int stepShoulder = 90, stepBiceps = 80, stepWrist = 50, stepGripper = 20;

char macro[100];
int macroSize = 0;
bool isLooping = false;
bool isRecording = false;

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
  Serial.println("Система готова. Ожидание команд...");
  Serial.println("l - Начать запись (введите команды, затем l снова для старта цикла)");
  Serial.println("r - Остановить цикл и сбросить запись");
}

// Функция обработки одной команды (вынесена из switch для удобства)
void executeCommand(char command) {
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
    case '1': setStep(10, 10, 10, 5); break;
    case '2': setStep(60, 50, 30, 10); break;
    case '3': setStep(90, 75, 60, 25); break;
    case '4': setStep(170, 90, 95, 45); break;
  }
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();

    if (command == 'l') {
      if (!isRecording && !isLooping) {
        isRecording = true;
        macroSize = 0;
        Serial.println("Запись начата. Вводите команды...");
      } else if (isRecording) {
        isRecording = false;
        isLooping = true;
        Serial.println("Запись окончена. Запуск цикла!");
      }
    } 
    else if (command == 'r') {
      isLooping = false;
      isRecording = false;
      macroSize = 0;
      Serial.println("Цикл остановлен, память очищена.");
    } 
    else {
      executeCommand(command);
      
      if (isRecording && macroSize < 100) {
        macro[macroSize] = command;
        macroSize++;
      }
    }
  }

  if (isLooping && macroSize > 0) {
    for (int i = 0; i < macroSize; i++) {
      if (Serial.available() > 0 && Serial.peek() == 'r') break; 
      
      executeCommand(macro[i]);
      delay(200); 
    }
  }
}
