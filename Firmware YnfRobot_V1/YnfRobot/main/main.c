#include <stdio.h>
#include "lcd_demo.h"
#include "lcd.h"
#include "lcd_init.h"
#include "cst816.h"
#include "jpeg_decoder.h"
#include "esp_system.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "dify_chat.h"
#include "tts_sst_demo.h"
#include "servo_control.h"

// 包含生成的RGB565图片 - 机器人模式
#include "idle_rgb565.h"
#include "haqi_rgb565.h"
#include "angry_rgb565.h"
#include "closeeye_rgb565.h"
#include "smile_rgb565.h"

// 包含YNF模式图片
#include "ynfidle_rgb565.h"
#include "ynfhaqi_rgb565.h"
#include "ynfangry_rgb565.h"

void app_main(void)
{
    printf("\n\n========================================\n");
    printf("ESP32-S3 LCD Display Demo\n");
    printf("========================================\n");
    
    esp_chip_info_t chip_info;
    esp_chip_info(&chip_info);
    printf("Chip: %s with %d CPU cores, WiFi%s%s\n",
           CONFIG_IDF_TARGET,
           chip_info.cores,
           (chip_info.features & CHIP_FEATURE_BT) ? "/BT" : "",
           (chip_info.features & CHIP_FEATURE_BLE) ? "/BLE" : "");
    
    uint32_t flash_size;
    esp_flash_get_size(NULL, &flash_size);
    printf("Flash: %lu MB\n", flash_size / (1024 * 1024));
    printf("========================================\n\n");
    
    // 初始化LCD
    LCD_Init();
    LCD_BLK_Set();
    
    // 初始化触摸控制器
    printf("Initializing touch controller...\n");
    CST816_Init();
    CST816_Config_MotionMask(M_ALLENABLE); // 启用所有手势
    
    // 测试触摸读取
    printf("Testing touch screen communication...\n");
    for(int i = 0; i < 3; i++) {
        uint8_t finger = CST816_Get_FingerNum();
        uint8_t gesture = CST816_IIC_ReadREG(0x01);  // GestureID
        printf("  Test %d: FingerNum=0x%02X, Gesture=0x%02X\n", i+1, finger, gesture);
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    printf("Touch controller initialized\n\n");

    // 显示静态表情（在初始化其他硬件之前）
    printf("\n显示静态表情: Idle\n");
    LCD_ShowPicture(0, 0, IDLE_WIDTH, IDLE_HEIGHT, idle_rgb565);
    printf("LCD显示完成\n\n");
    
    // 初始化舵机
    printf("Initializing servo motor...\n");
    if (servo_init() == ESP_OK) {
        printf("Servo initialized successfully\n");
        
        // 启动舵机随机运动
        // 参数说明：
        // - 角度范围: 30° - 150° (避免极限位置)
        // - 运动时间: 1000-2500ms (较慢的运动速度)
        // - 停顿时间: 500-2000ms (每次运动后的停顿)
        servo_start_random_motion(30.0f, 150.0f, 1000, 2500, 500, 2000);
        printf("Servo random motion started\n\n");
    } else {
        printf("Failed to initialize servo\n\n");
    }
    
    // 初始化Dify聊天 (暂时注释，改为直接启动 TTS/SST 测试)
    // init_dify_chat();
    // dify_chat_loop();

    // 直接启动 TTS/SST demo，用于麦克风与扬声器快速测试
    // printf("\n=== 启动麦克风测试模式 ===\n");
    // start_tts_sst_demo();
    
    // printf("音频捕获任务正在后台运行\n");
    // printf("对着麦克风说话，观察日志中的 RMS 和 Peak 值变化\n\n");
    
    // 暂时注释掉表情交互系统，专注于音频测试
    // 双模式交互式表情切换（机器人模式 + YNF模式）
    RGB565_DualModeInteractive(
        // 机器人模式图片
        idle_rgb565, IDLE_WIDTH, IDLE_HEIGHT,
        closeeye_rgb565, CLOSEEYE_WIDTH, CLOSEEYE_HEIGHT,
        smile_rgb565, SMILE_WIDTH, SMILE_HEIGHT,
        haqi_rgb565, HAQI_WIDTH, HAQI_HEIGHT,
        angry_rgb565, ANGRY_WIDTH, ANGRY_HEIGHT,
        // YNF模式图片
        ynfidle_rgb565, YNFIDLE_WIDTH, YNFIDLE_HEIGHT,
        ynfhaqi_rgb565, YNFHAQI_WIDTH, YNFHAQI_HEIGHT,
        ynfangry_rgb565, YNFANGRY_WIDTH, YNFANGRY_HEIGHT
    );
    
    // app_main 不能返回，需要保持运行
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}