#include "interrupt.h"

#include "hardware/LED_KEY/led_key.h"


volatile uint8_t turnFlag = 0;  // 初始值为1
uint8_t turnHandled;

void TIMER_SCAN_INST_IRQHandler(void){
    handleMove(); 
    NVIC_ClearPendingIRQ(TIMER_SCAN_INST_INT_IRQN);
}
void timerInterrupt_Init(void) {
    LED_inv(1);
     NVIC_ClearPendingIRQ(TIMER_SCAN_INST_INT_IRQN);
     NVIC_EnableIRQ(TIMER_SCAN_INST_INT_IRQN);
     NVIC_EnableIRQ(GPIO_GRP_STA_INT_IRQN);
}

void GROUP1_IRQHandler(void){
    uint32_t status = DL_GPIO_getEnabledInterruptStatus(GPIO_GRP_STA_PORT,
        GPIO_GRP_STA_PIN_STA1_PIN | GPIO_GRP_STA_PIN_STA2_PIN);

    // STA1: 清零 turnFlag
    if ((status & GPIO_GRP_STA_PIN_STA1_PIN) == GPIO_GRP_STA_PIN_STA1_PIN) {
        turnFlag = 0;
        setPidBuffIndex(turnFlag);
        PIDgroup_Init();
        DL_GPIO_clearInterruptStatus(GPIO_GRP_STA_PORT, GPIO_GRP_STA_PIN_STA1_PIN);
    }

    // STA2: turnFlag++
    if ((status & GPIO_GRP_STA_PIN_STA2_PIN) == GPIO_GRP_STA_PIN_STA2_PIN) {
        DISABLE_SCAN_INTERRUPT();
        turnFlag++;
        if (turnFlag > 4) {
            turnFlag = 1;
        }
        turnHandled=true;
        setPidBuffIndex(turnFlag);
        DL_GPIO_clearInterruptStatus(GPIO_GRP_STA_PORT, GPIO_GRP_STA_PIN_STA2_PIN);
    }
    setPidBuffIndex(turnFlag);
}
