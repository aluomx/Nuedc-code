#include "test.h"
#include <stdio.h> 
int testVal=0;
int testInd=0;
int testVAL1=500,testVAL2=500;
float mpu_A,mpu_B;
uint8_t selectedParam = 0;



void testpwm()
{
    run_DISABLE=0;
    pauseORI(false);

	NVIC_ClearPendingIRQ(ENCODERA_INT_IRQN);
    NVIC_ClearPendingIRQ(ENCODERB_INT_IRQN);
	NVIC_EnableIRQ(ENCODERA_INT_IRQN);
    NVIC_EnableIRQ(ENCODERB_INT_IRQN);
	
    DISABLE_SPEED_INTERRUPT();

    ENABLE_SPEED_INTERRUPT();
    
    Set_Speed_control(90, 10); // 初始目标转速为5

    delay_ms(3000);
    Set_Speed_control(0,0);

    delay_ms(3000);
    Set_Speed_control(-90,-50);

    while (1) {
        uint8_t key = scanKey(); // 扫描按键
        if (key == 1) { // 按下按键
            speedL += 5;
            speedR += 5;
            Set_Speed_control(speedL, speedR);
        }
        if (key == 4) { // 按下按键
            speedL -= 5;
            speedR -= 5;
            Set_Speed_control(speedL, speedR);
        }
        // 可加延时防止按键抖动
    }
    
    int pwmA = -600; // 初始PWM值
    Set_PWM(pwmA, pwmA);
    while (1) {
        uint8_t key = scanKey();  // 扫描按键

        if (key == 1) { // 按下按键
            pwmA -= 200;
            if (pwmA > 7000) pwmA = 7000; // 限幅
            Set_PWM(pwmA, pwmA);
            LED_inv(1);
            
            float MA_RPM=0,MB_RPM=0;
            MA_RPM=Calculate_Motor_RPM(Get_Encoder_countA, 10);//计算当前A电机轴的转速     单位:转每分钟
            MB_RPM=Calculate_Motor_RPM(-Get_Encoder_countB, 10);//计算当前B电机轴的转速      单位:转每分钟

            lc_printf("PWM_A:%d\r\n", pwmA); // 打印当前PWM占空比
            lc_printf("MA_RPM:%d\tMB_RPM:%d\r\n", (int)MA_RPM, (int)MB_RPM);
        }
    }


    while(1){
        lc_printf("data%f",MA_RPM);
        lc_printf("data%f\r\n",MB_RPM);
        //setDRIVE_CCR(500,0);
        //Set_PWM(0,500);
        //Set_PWM(1000,1000);
        //Set_Speed_control(-160, -160);
    };
}


void test_angle()
{
    move_MODE=0x01;  
    set_initAngle();
    anglePID.target=initAngle;
    run_DISABLE=0;
    ENABLE_SCAN_INTERRUPT();
    while (1) {
        pidDebugMode_angle();
    }
}

float test_flag2;

void go_circle1()
{
    PIDgroup_Init();
    set_initAngle();
    test_flag2=initAngle;
    ENABLE_SCAN_INTERRUPT();
    OLED_CLS();
    OLED_ShowSignedNum(7,1,CUR_YAW,4,2);
    
    while(1){
    anglePID.target=test_flag2;
    preProcess_GREY(&CUR_GREY,true);
    rull_angle();
    do{
        OLED_ShowString(3, 1, "111", 1);
    }
    while(!(trigger_flag & 0x02));
    
    preProcess_GREY(&CUR_GREY,true);
    rull_grey();

    do{
        OLED_ShowString(3, 1, "222", 1);
    }
    while(!(trigger_flag & 0x01));

    anglePID.target=test_flag2+180;
    if (anglePID.target > 180.0)
    {
        anglePID.target -= 360.0;
    }
    else if (anglePID.target < -180.0)
    {
        anglePID.target += 360.0;
    }

    preProcess_GREY(&CUR_GREY,true);
    rull_angle();
    
    do{
        OLED_ShowString(3, 1, "333", 1);
    }
    while(!(trigger_flag & 0x02));

    preProcess_GREY(&CUR_GREY,true);
    rull_grey();

    do{
        OLED_ShowString(3, 1, "444", 1);
    }
    while(!(trigger_flag & 0x01));

    test_flag2-=1;
    
    OLED_ShowSignedNum(7,1,anglePID.target,4,2);
    }
}

float test_flag;

void go_slash()
{
    PIDgroup_Init();
    set_initAngle();
    anglePID.target=initAngle;
    ENABLE_SCAN_INTERRUPT();
    test_flag=anglePID.target-110;
    initAngle+=2.5;
    
    while(1){
    
    rull_angle();
    preProcess_GREY(&CUR_GREY,true);  
    
    do{
        OLED_ShowString(3, 1, "111", 1);
    }
    while(!(trigger_flag & 0x02));


    DISABLE_SCAN_INTERRUPT();
    setPWM_diffCCR(-1300);
    delay_ms(600);
    ENABLE_SCAN_INTERRUPT();

    preProcess_GREY(&CUR_GREY,true); 
    // setPWM_diffCCR(-150);
    // delay_ms(800);
    rull_grey();

    do{
        OLED_ShowString(3, 1, "222", 1);
    }
    while(!(trigger_flag & 0x01));

    OLED_ShowString(3, 1, "fuck", 1);

    anglePID.target =test_flag;
    test_flag-=0.5;

    if (anglePID.target > 180.0)
    {
        anglePID.target -= 360.0;
    }
    else if (anglePID.target < -180.0)
    {
        anglePID.target += 360.0;
    }



    preProcess_GREY(&CUR_GREY,true);
    rull_angle();
    
    do{
        OLED_ShowString(3, 1, "333", 1);
    }
    while(!(trigger_flag & 0x02));


    DISABLE_SCAN_INTERRUPT();
    setPWM_diffCCR(1300);
    delay_ms(700);
    ENABLE_SCAN_INTERRUPT();

    // setPWM_diffCCR(150);
    // delay_ms(800);

    // while(1){
    //     OLED_ShowSignedNum(5,1,anglePID.target,4,2);
    // }

    preProcess_GREY(&CUR_GREY,true);
    rull_grey();

    do{
        OLED_ShowString(3, 1, "444", 1);
    }
    while(!(trigger_flag & 0x01));

    
    anglePID.target=initAngle;
        if (anglePID.target > 180.0)
    {
        anglePID.target -= 360.0;
    }
    else if (anglePID.target < -180.0)
    {
        anglePID.target += 360.0;
    }

    }
}

void rull_angle()
{
    move_MODE=0x01;
    CUR_GREY_readStrategy=3;
    run_DISABLE=0;
    trigger_flag=0;
}

void rull_grey()
{
    move_MODE=0x02;
    CUR_GREY_readStrategy=2; 
    run_DISABLE=0x00;
    trigger_flag=0;
}




void test_grey()
{
    ENABLE_SCAN_INTERRUPT();
    move_MODE=0x02;
    run_DISABLE=0;
    CUR_GREY_readStrategy=3; 

    while (1) {
        pidDebugMode();
    }
}


void pidDebugMode() {
    // 初始化PID参数
    PIDgroup_Init();
    
    // 当前选择的参数 (0:P, 1:I, 2:D)
    uint8_t selectedParam = 0;
    float stepSize = 10;  // 调整步长
    
    while (1) {
        uint8_t key = scanKey();  // 扫描按键
        
        // 根据按键调整PID参数
        switch (key) {
            case 1:  // KEY1: 选择下一个参数 (P→I→D→P)
                selectedParam = (selectedParam + 1) % 3;
                LED_inv(1);
                break;
                
            case 2:  // KEY2: 增加当前选中的参数
                if (selectedParam == 0) anglePID.P += stepSize;
                else if (selectedParam == 1) anglePID.I += stepSize;
                else if (selectedParam == 2) anglePID.D += stepSize;
                LED_inv(2);
                break;
                
            case 3:  // KEY3: 减小当前选中的参数
                if (selectedParam == 0) anglePID.P -= stepSize;
                else if (selectedParam == 1) anglePID.I -= stepSize;
                else if (selectedParam == 2) anglePID.D -= stepSize;
                LED_inv(3);
                break;
                
            case 4:  // KEY4: 切换步长大小 (0.1/1.0)
                stepSize = (stepSize == 0.1f) ? 1.0f : 0.1f;
                LED_inv(4);
                break;
                
            default:
                break;
        }

        // 更新屏幕显示
        OLED_CLS();
        OLED_ShowString(1, 1, "PID Mode", 1);
        
        // 显示当前选中的参数（反白显示）
        OLED_ShowString(3, 1, "P:", 1);
        OLED_ShowString(4, 1, "I:", 1);
        OLED_ShowString(5, 1, "D:", 1);
        // 显示参数值
        OLED_ShowNum(3, 3, (int)(anglePID.P ), 3, 1);  // 显示P值（放大10倍显示小数）
        OLED_ShowNum(4, 3, (int)(anglePID.I ), 3, 1);  // 显示I值
        OLED_ShowNum(5, 3, (int)(anglePID.D ), 3, 1);  // 显示D值
        
        char map[]={'p','i','d'};
        OLED_ShowChar(2,1,map[selectedParam],1);

        // 显示当前步长
        OLED_ShowString(6, 1, "Step:", 1);
        OLED_ShowNum(6, 6, (int)(stepSize ), 3, 1);
        


        delay_ms(200);  // 防抖延时

    }
    
    // 退出清理
    OLED_CLS();
}


void pidDebugMode_angle() {
    // 初始化PID参数
    PIDgroup_Init();
    anglePID.target=initAngle;
    
    // 当前选择的参数 (0:P, 1:I, 2:D)
    uint8_t selectedParam = 0;
    float stepSize = 5;  // 调整步长
    
    while (1) {
        uint8_t key = scanKey();  // 扫描按键
        
        // 根据按键调整PID参数
        switch (key) {
            case 1:  // KEY1: 选择下一个参数 (P→I→D→P)
                selectedParam = (selectedParam + 1) % 3;
                LED_inv(1);
                break;
                
            case 2:  // KEY2: 增加当前选中的参数
                if (selectedParam == 0) anglePID.P += stepSize;
                else if (selectedParam == 1) anglePID.I += stepSize;
                else if (selectedParam == 2) anglePID.D += stepSize;
                LED_inv(2);
                break;
                
            case 3:  // KEY3: 减小当前选中的参数
                if (selectedParam == 0) anglePID.P -= stepSize;
                else if (selectedParam == 1) anglePID.I -= stepSize;
                else if (selectedParam == 2) anglePID.D -= stepSize;
                LED_inv(3);
                break;
                
            case 4:  // KEY4: 切换步长大小 (0.1/1.0)
                stepSize = (stepSize == 0.1f) ? 1.0f : 0.1f;
                LED_inv(4);
                break;
                
            default:
                break;
        }

        // 更新屏幕显示
        OLED_ShowString(1, 1, "PID Mode", 1);
        
        // 显示当前选中的参数（反白显示）
        OLED_ShowString(3, 1, "P:", 1);
        OLED_ShowString(4, 1, "I:", 1);
        OLED_ShowString(5, 1, "D:", 1);
        // 显示参数值
        OLED_ShowNum(3, 3, (int)(anglePID.P ), 3, 1);  // 显示P值（放大10倍显示小数）
        OLED_ShowNum(4, 3, (int)(anglePID.I ), 3, 1);  // 显示I值
        OLED_ShowNum(5, 3, (int)(anglePID.D ), 3, 1);  // 显示D值
        
        char map[]={'p','i','d'};
        OLED_ShowChar(2,1,map[selectedParam],1);

        // 显示当前步长
        OLED_ShowString(6, 1, "Step:", 1);
        OLED_ShowNum(6, 6, (int)(stepSize), 3, 1);
        
        delay_ms(200);  // 防抖延时
        OLED_ShowNum(7, 1, (int)(anglePID.target), 3, 1);
        OLED_ShowNum(8, 1, (int)(CUR_YAW), 3, 1);
    }
    
    // 退出清理
    //OLED_CLS();
}


#include "system/board.h"
#include "communicate/iic.h"
//uint8_t io_addr=0x20;
void global_test(void){
    // io_addr=64;
    // uint8_t fuckkk;
    // while(1){
    //     delay_ms(500);
    //     lc_printf("helloFromLP\r\n");
    //     fuckkk=I2C_HW_applyData(io_addr,0xA0);
    //     lc_printf("data:%d",fuckkk);
    // }
    testpwm();

    go_circle1();



    test_angle();


    test_grey();
    setPWMwithkey();
    LED_PWM_KEY_test();
    UART_test();
    MPU_GREY_TIMint_test();
    TIMER_test();
}

void OLED_test(){
    OLED_CLS();
    OLED_ShowString(1,1,"OLED",2);
    OLED_ShowNum(3,1,1234567890,10,2);
    OLED_ShowBinNum(5,1,64,8,2);
    OLED_ShowString(7,1,"wait",2);
    delay_cycles(10*DELAY_10DIV_SEC);
    OLED_CLS();
}

void set_initAngle(void)//该函数操作，调用该函数后，按键4，获取当前角度并赋给initAngle，其余按键不做处理，按键4右1
{
    float angleTem=0;
    int choice=0;
    do{
        if(get_angle_Z(&angleTem)){
            OLED_ShowString(3,1,"fail-to-obtain",2);
            continue;
        }
        OLED_ShowSignedNum(5,1,(int)angleTem,3,2);
    }while(!scanKey());
    OLED_ShowString(1,1,"K4:Y else:N",2);
    do{
        choice=scanKey();
    }while(!choice);
    if(choice==4){
        initAngle=angleTem;
    }
    OLED_CLS();    
}

/**
 * @brief 通过按键调整两轮差速，并在屏幕上显示速度
 * @note 按键功能：
 *        KEY1: 左轮加速
 *        KEY2: 左轮减速
 *        KEY3: 右轮加速
 *        KEY4: 右轮减速
 */
void setPWMwithkey() {
    // 初始化变量
    int16_t leftSpeed = 500;   // 左轮速度（CCR值）
    int16_t rightSpeed = 500;   // 右轮速度（CCR值）
    bool isRunning = true;    // 控制循环退出
    
    // 屏幕初始化
    OLED_CLS();
    OLED_ShowString(1, 1, "DiffSpeed Ctrl", 2);
    OLED_ShowString(3, 1, "L:", 2);
    OLED_ShowString(5, 1, "R:", 2);

    // 电机初始化
    setORI(_FORWARD, _FORWARD);  // 默认正向
    setPWM_CCR(leftSpeed, rightSpeed);

    while (isRunning) {
        uint8_t key = scanKey();  // 扫描按键
        
        // 根据按键调整速度
        switch (key) {
            case 1:  // KEY1: 左轮加速
                leftSpeed += 10;
                LED_inv(1);
                break;
                
            case 2:  // KEY2: 左轮减速
                leftSpeed -= 10;
                LED_inv(2);
                break;
                
            case 3:  // KEY3: 右轮加速
                rightSpeed += 10;
                LED_inv(3);
                break;
                
            case 4:  // KEY4: 右轮减速
                rightSpeed -= 10;
                LED_inv(4);
                break;
                
            default:
                break;
        }

        // 限制速度范围（假设CCR最大值为1000）
        leftSpeed = (leftSpeed > 1000) ? 1000 : (leftSpeed < 0) ? 0 : leftSpeed;
        rightSpeed = (rightSpeed > 1000) ? 1000 : (rightSpeed < 0) ? 0 : rightSpeed;

        // 更新电机PWM输出
        setPWM_CCR(leftSpeed, rightSpeed);

        // 更新屏幕显示
        OLED_ShowNum(3, 3, leftSpeed, 4, 2);   // 显示左轮速度
        OLED_ShowNum(5, 3, rightSpeed, 4, 2);  // 显示右轮速度
        
        delay_ms(100);  // 防抖延时
    }
    // 退出清理
    OLED_CLS();
}

void LED_PWM_KEY_test(){
    OLED_ShowString(1,1,"LED-PWM-KEY!",2);
    OLED_ShowString(7,1,"pressKey4",2);

    setPWM_diffCCR(0);
    //setPWM_CCR(testVAL1,testVAL1);
    //pauseORI(false);

    while(testVal!=1){
        testInd=scanKey();
        OLED_ShowNum(3,1,testInd,1,2);
        
        switch(testInd){
            case 0:break;
            case 1:{
                testVAL1+=10;
                LED_inv(1);

                break;
            }
            case 2:{
                testVAL1-=10;
                LED_inv(2);

                break;
            }
            case 3:{
                testVAL2+=10;
                LED_inv(3);
                break;
            }
            case 4:{
                testVAL2-=10;
                LED_switchOFF(3);
                LED_switchOFF(2);
                LED_switchOFF(1);
                testVal=1;
                pauseORI(true);
            }
            
        }

        setPWM_diffCCR(0);
        setORI(_BACKWARD, _BACKWARD);

    }
    testInd=0;
    OLED_CLS();
}

void UART_test(void){
    //uart test
    uint8_t message[] = "Hello UART";

    OLED_ShowString(1,1,"UART",2);
    OLED_ShowString(7,1,"pressKey4",2);
    
    while(testInd!=4){
    OLED_ShowString(3,1,(char*)uart0_rx_data,2);
    UART_0_ready();
    testInd=scanKey();
    switch(testInd){
        case 0:break;
        case 1:{
            DL_UART_Main_transmitData(UART_0_INST, 'i');
            break;
        }
        case 2:{
            UART0_SendPacket(message, sizeof(message)-1); // 注意-1去掉原来的'\0'
            break;
        }
        case 3:{
            DL_UART_Main_transmitData(UART_0_INST, 'm');
            break;
        }
    }
    }
    testInd=0;
    OLED_CLS();
}
uint8_t adddr=0x98;
uint8_t cmmmd=0xAA;
uint8_t printContent[2];
float jy_a,jy_b,jy_c;
void MPU_GREY_TIMint_test(void){
    
    uint8_t vol=0,temp0;
    OLED_ShowString(1,1,"MPU-GREY-test",2);
    OLED_ShowString(7,1,"pressAnyKey",2);
    int tmp;
    setPWM_CCR(0, 0);
    while(!scanKey()){
        //灰度传感器
        OLED_ShowBinNum(3,1,getGREY(),8,2);
        //角度传感器
        Gyro_Struct *JY61P_Data = get_angle();
        jy_a=JY61P_Data->x;
        jy_b=JY61P_Data->y;
        jy_c=JY61P_Data->z;
        OLED_ShowSignedNum(5,1,(int)jy_c,4,2);
        delay_cycles(DELAY_10DIV_SEC);
    }
    OLED_CLS();
}

void TIMER_test(void){
    OLED_ShowString(1,1,"INTTERRPUT",2);
    OLED_ShowString(7,1,"pressAnyKey",2);
    ENABLE_SCAN_INTERRUPT();
    while(!scanKey()){
        OLED_ShowNum(5,1,interrupt_testFlag,8,2);
    }
    DISABLE_SCAN_INTERRUPT();
    OLED_CLS();
}




