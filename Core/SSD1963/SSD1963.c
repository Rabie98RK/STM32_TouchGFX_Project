/*
 * SSD1963.c
 *
 *  Created on: Jun 17, 2026
 *      Author: R.K
 */

#include "SSD1963.h"





// دالة إرسال أمر للشاشة
void SSD1963_WriteCommand(uint16_t cmd) {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_RESET); // RS = 0 (Command)
    GPIOB->ODR = cmd;                                     // ضع الأمر على ناقل البيانات
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_RESET); // WR = 0
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_SET);   // WR = 1
}

// دالة إرسال بيانات للشاشة
void SSD1963_WriteData(uint16_t data) {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_SET);   // RS = 1 (Data)
    GPIOB->ODR = data;                                    // وضع البيانات على الناقل
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_RESET); // WR = 0
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_SET);   // WR = 1
}

// دالة تحديد مساحة الرسم (Window)
void SSD1963_SetAddressWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2) {
    SSD1963_WriteCommand(0x002A); // Set Column Address
    SSD1963_WriteData(x1 >> 8);
    SSD1963_WriteData(x1 & 0xFF);
    SSD1963_WriteData(x2 >> 8);
    SSD1963_WriteData(x2 & 0xFF);

    SSD1963_WriteCommand(0x002B); // Set Page Address
    SSD1963_WriteData(y1 >> 8);
    SSD1963_WriteData(y1 & 0xFF);
    SSD1963_WriteData(y2 >> 8);
    SSD1963_WriteData(y2 & 0xFF);

    SSD1963_WriteCommand(0x002C); // Memory Write Start
}

void SSD1963_Init(void) {
    // 1. نبضة ريست عتادية لإيقاظ الشاشة وإعادة ضبط مسجلاتها داخلياً
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_RESET); // RST = 0
    HAL_Delay(50);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_SET);   // RST = 1
    HAL_Delay(50);

    // تفعيل خطوط التحكم الابتدائية
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_2, GPIO_PIN_RESET); // CS = 0 (تفعيل الشاشة)
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, GPIO_PIN_SET);   // RD = 1 (تعطيل القراءة)

    // 2. إعدادات الـ PLL والتردد الداخلي للمتحكم
    SSD1963_WriteCommand(0xE2);     // Set PLL mn
    SSD1963_WriteData(0x23);    // Multiplier = 36
    SSD1963_WriteData(0x02);    // Divider = 2
    SSD1963_WriteData(0x54);    // Effect Amp

    SSD1963_WriteCommand(0xE0);     // Start PLL
    SSD1963_WriteData(0x01);    // Enable PLL
    HAL_Delay(10);

    SSD1963_WriteCommand(0xE0);     // Switch to PLL
    SSD1963_WriteData(0x03);    // Lock PLL
    HAL_Delay(10);

    SSD1963_WriteCommand(0x01);     // Software Reset
    HAL_Delay(10);

    // 3. الخطوة الجوهرية: إجبار الشاشة على نمط الـ 16-بت (RGB565) لمنع الألوان الباهتة
    SSD1963_WriteCommand(0xF0);     // Set Pixel Data Interface
    SSD1963_WriteData(0x03);    // 0x03 تعني ناقل 16-بت بصيغة RGB565 للبيانات

    SSD1963_WriteCommand(0x3A);     // Set Pixel Format
    SSD1963_WriteData(0x50);    // ضبط عمق اللون داخلياً على 16-bit/pixel

    SSD1963_WriteCommand(0x36);     // Set Address Mode (ترتيب الألوان واتجاه المسح)
    SSD1963_WriteData(0x00);    // إذا ظهر الأحمر مكان الأزرق لاحقاً، غير هذه القيمة إلى 0x08 لقلب الـ BGR

    // 4. ضبط نبضات البكسل (Pixel Clock) وتردد التحديث
    SSD1963_WriteCommand(0xE6);     // Set PCLK
    SSD1963_WriteData(0x03);
    SSD1963_WriteData(0x33);
    SSD1963_WriteData(0x33);

    // 5. ضبط نمط لوحة الـ LCD وأبعادها الفيزيائية
    SSD1963_WriteCommand(0xB0);     // Set LCD Mode
    SSD1963_WriteData(0x20);    // لوحة TFT عريضة 24-بت
    SSD1963_WriteData(0x00);    // Hsync/Vsync mode
    SSD1963_WriteData((SSD1963_WIDTH - 1) >> 8);
    SSD1963_WriteData((SSD1963_WIDTH - 1) & 0xFF);
    SSD1963_WriteData((SSD1963_HEIGHT - 1) >> 8);
    SSD1963_WriteData((SSD1963_HEIGHT - 1) & 0xFF);
    SSD1963_WriteData(0x00);    // RGB sequence

    // 6. ضبط توقيتات المسح الأفقي (Horizontal Timings)
    SSD1963_WriteCommand(0xB4);     // Set HPERIOD
    SSD1963_WriteData(0x03);    // HT (Horizontal Total)
    SSD1963_WriteData(0xA0);
    SSD1963_WriteData(0x00);    // HPS (Horizontal Sync Start)
    SSD1963_WriteData(0x2E);
    SSD1963_WriteData(0x30);    // HPW (Horizontal Sync Pulse Width)
    SSD1963_WriteData(0x00);    // LPS (Horizontal Display Start)
    SSD1963_WriteData(0x10);
    SSD1963_WriteData(0x00);

    // 7. ضبط توقيتات المسح العمودي (Vertical Timings)
    SSD1963_WriteCommand(0xB6);     // Set VPERIOD
    SSD1963_WriteData(0x02);    // VT (Vertical Total)
    SSD1963_WriteData(0x0D);
    SSD1963_WriteData(0x00);    // VPS (Vertical Sync Start)
    SSD1963_WriteData(0x10);
    SSD1963_WriteData(0x10);    // VPW (Vertical Sync Pulse Width)
    SSD1963_WriteData(0x00);    // FPS (Vertical Display Start)
    SSD1963_WriteData(0x04);

    // 8. تهيئة تنسيق البيانات النهائي وتفعيل العرض
    SSD1963_WriteCommand(0xBA);     // Set Post Data Format
    SSD1963_WriteData(0x0F);    // تفعيل الـ 16-bit configuration بالكامل

    SSD1963_WriteCommand(0x29);     // Display ON (الأمر السحري لتشغيل الشاشة الفعلي)
}

void SSD1963_Clear(uint16_t color) {
    uint32_t i;
    uint32_t total_pixels = (uint32_t)SSD1963_WIDTH * SSD1963_HEIGHT;

    // 1. تفعيل الشاشة مباشرة عبر السجلات (CS = 0) -> عن طريق الجزء العلوي من سجل BSRR للـ Reset
    GPIOC->BSRR = (GPIO_PIN_2 << 16);

    // 2. إرسال إعدادات النافذة (تُستدعى لمرة واحدة فلا بأس بتركها كما هي)
    SSD1963_SetAddressWindow(0, 0, SSD1963_WIDTH - 1, SSD1963_HEIGHT - 1);

    // 3. تجهيز خط البيانات (RS = 1) لمرة واحدة قبل الدخول في الحلقة السريعة
    GPIOC->BSRR = GPIO_PIN_0;

    // 4. وضع قيمة اللون على ناقل البيانات لمرة واحدة (بما أن اللون ثابت طوال عملية المسح)
    GPIOB->ODR = color;

    // 5. الحلقة الفائقة: توليد نبضات الكتابة فقط بأسرع ما يمكن للمعالج
    for(i = 0; i < total_pixels; i++) {
        GPIOC->BSRR = (GPIO_PIN_1 << 16); // WR = 0 (تنزل النبضة)
        __NOP();                           // تأخير مجهري بمقدار نبضة ساعة واحدة لضمان استقرار الإشارة
        GPIOC->BSRR = GPIO_PIN_1;         // WR = 1 (ترتفع النبضة ويتم الحفظ)
    }

    // 6. إلغاء تفعيل الشاشة (CS = 1) بعد انتهاء العمل بالكامل
    GPIOC->BSRR = GPIO_PIN_2;
}


// دالة لتلوين مستطيل صغير بمكان محدد على الشاشة
void SSD1963_DrawRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color) {
    uint32_t i;
    uint32_t total_pixels = (uint32_t)width * height;

    // تفعيل الشاشة
    GPIOC->BSRR = (GPIO_PIN_2 << 16);

    // تحديد أبعاد المستطيل الصغير فقط وليس الشاشة كاملة
    SSD1963_SetAddressWindow(x, y, x + width - 1, y + height - 1);

    GPIOC->BSRR = GPIO_PIN_0; // RS = 1 (Data)
    GPIOB->ODR = color;       // وضع اللون

    for(i = 0; i < total_pixels; i++) {
        GPIOC->BSRR = (GPIO_PIN_1 << 16); // WR = 0
        __NOP();
        GPIOC->BSRR = GPIO_PIN_1;         // WR = 1
    }

    // إلغاء تفعيل الشاشة
    GPIOC->BSRR = GPIO_PIN_2;
}

//void SSD1963_WriteDataStream(uint16_t* buffer, uint32_t count) {
//    uint32_t i;
//
//    // تفعيل الشاشة (CS = 0) وخط البيانات (RS = 1) لمرة واحدة
//    GPIOC->BSRR = (GPIO_PIN_2 << 16);
//    GPIOC->BSRR = GPIO_PIN_0;
//
//    for(i = 0; i < count; i++) {
//        GPIOB->ODR = buffer[i];           // ضع اللون مباشرة
//        GPIOC->BSRR = (GPIO_PIN_1 << 16); // WR = 0
//        __NOP();
//        GPIOC->BSRR = GPIO_PIN_1;         // WR = 1
//    }
//
//    GPIOC->BSRR = GPIO_PIN_2; // CS = 1
//}

void SSD1963_WriteDataStream(uint16_t* buffer, uint32_t count) {
    uint32_t i;

    // 1. تفعيل الشاشة (CS = 0)
    GPIOC->BSRR = (GPIO_PIN_2 << 16);

    // 2. إرسال أمر "Write Memory Start" (0x2C)
    // أولاً: RS = 0 (لأننا نرسل أمراً)
    GPIOC->BSRR = (GPIO_PIN_0 << 16);
    GPIOB->ODR = 0x2C;
    GPIOC->BSRR = (GPIO_PIN_1 << 16); // WR = 0
    __NOP();
    GPIOC->BSRR = GPIO_PIN_1;         // WR = 1

    // 3. الآن نبدأ بإرسال البيانات (RS = 1)
    GPIOC->BSRR = GPIO_PIN_0;         // RS = 1

    for(i = 0; i < count; i++) {
        GPIOB->ODR = buffer[i];           // ضع اللون
        GPIOC->BSRR = (GPIO_PIN_1 << 16); // WR = 0
        __NOP();
        GPIOC->BSRR = GPIO_PIN_1;         // WR = 1
    }

    // 4. تعطيل الشاشة (CS = 1)
    GPIOC->BSRR = GPIO_PIN_2;
}
