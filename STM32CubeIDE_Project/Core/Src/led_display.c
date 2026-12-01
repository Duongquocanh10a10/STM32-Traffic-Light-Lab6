#include "led_display.h"

static const uint8_t SEG7_COMMON_ANODE[10] = {
    0x40, // 0: a,b,c,d,e,f
    0x79, // 1: b,c
    0x24, // 2: a,b,d,e,g
    0x30, // 3: a,b,c,d,g
    0x19, // 4: b,c,f,g
    0x12, // 5: a,c,d,f,g
    0x02, // 6: a,c,d,e,f,g
    0x78, // 7: a,b,c
    0x00, // 8: a,b,c,d,e,f,g
    0x10  // 9: a,b,c,d,f,g
};

void setTrafficLight_RoadA(int red, int amber, int green) {
    HAL_GPIO_WritePin(ROADA_RED_GPIO_Port, ROADA_RED_Pin, red ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ROADA_AMBER_GPIO_Port, ROADA_AMBER_Pin, amber ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ROADA_GREEN_GPIO_Port, ROADA_GREEN_Pin, green ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void setTrafficLight_RoadB(int red, int amber, int green) {
    HAL_GPIO_WritePin(ROADB_RED_GPIO_Port, ROADB_RED_Pin, red ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ROADB_AMBER_GPIO_Port, ROADB_AMBER_Pin, amber ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ROADB_GREEN_GPIO_Port, ROADB_GREEN_Pin, green ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void setPedestrianLight(int pedA, int pedB) {
    HAL_GPIO_WritePin(PED_A_GPIO_Port, PED_A_Pin, pedA ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(PED_B_GPIO_Port, PED_B_Pin, pedB ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void toggleNightAmberLEDs(void) {
    HAL_GPIO_WritePin(ROADA_RED_GPIO_Port, ROADA_RED_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ROADA_GREEN_GPIO_Port, ROADA_GREEN_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ROADB_RED_GPIO_Port, ROADB_RED_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ROADB_GREEN_GPIO_Port, ROADB_GREEN_Pin, GPIO_PIN_RESET);
    setPedestrianLight(0, 0);

    HAL_GPIO_TogglePin(ROADA_AMBER_GPIO_Port, ROADA_AMBER_Pin);
    GPIO_PinState amberState = HAL_GPIO_ReadPin(ROADA_AMBER_GPIO_Port, ROADA_AMBER_Pin);
    HAL_GPIO_WritePin(ROADB_AMBER_GPIO_Port, ROADB_AMBER_Pin, amberState);
}

void turnOffAllTrafficLEDs(void) {
    setTrafficLight_RoadA(0, 0, 0);
    setTrafficLight_RoadB(0, 0, 0);
    setPedestrianLight(0, 0);
}

void display7SEG(int num) {
    uint8_t code = (num >= 0 && num <= 9) ? SEG7_COMMON_ANODE[num] : 0x7F;

    HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_A_Pin, (code & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG_B_GPIO_Port, SEG_B_Pin, (code & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG_C_GPIO_Port, SEG_C_Pin, (code & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG_D_GPIO_Port, SEG_D_Pin, (code & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG_E_GPIO_Port, SEG_E_Pin, (code & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG_F_GPIO_Port, SEG_F_Pin, (code & 0x20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG_G_GPIO_Port, SEG_G_Pin, (code & 0x40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void clearAll7SEG(void) {
    HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_SET);
}

void update7SEG(int index) {
    clearAll7SEG();

    if (index < 0 || index > 3) return;
    display7SEG(led_buffer[index]);

    switch (index) {
        case 0:
            HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_RESET);
            break;
        case 1:
            HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_RESET);
            break;
        case 2:
            HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_RESET);
            break;
        case 3:
            HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_RESET);
            break;
        default:
            break;
    }
}

void updateCountdownBuffer(void) {
    int valA = (countdown_roadA < 0) ? 0 : countdown_roadA;
    int valB = (countdown_roadB < 0) ? 0 : countdown_roadB;

    led_buffer[0] = valA / 10;
    led_buffer[1] = valA % 10;
    led_buffer[2] = valB / 10;
    led_buffer[3] = valB % 10;
}