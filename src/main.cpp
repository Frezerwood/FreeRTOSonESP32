#include <cstdio>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

class SmoothServo {
private:
    uint8_t channel;
public:
    // Тот самый конструктор из начала нашего разговора!
    SmoothServo(uint8_t ch) : channel(ch) {}

    void move(int angle) {
        printf("Серво на канале %d движется к %d градусам\n", channel, angle);
    }
};

// Функция-обертка для задачи (FreeRTOS не умеет запускать методы классов напрямую)
void servo_task(void *pvParameters) {
    SmoothServo myServo(5); // Создаем объект внутри задачи
    
    while(true) {
        myServo.move(90);
        vTaskDelay(pdMS_TO_TICKS(1000));
        myServo.move(0);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

extern "C" void app_main() {
    // Запускаем нашу классную задачу
    xTaskCreate(servo_task, "ServoTask", 4096, NULL, 5, NULL);
}