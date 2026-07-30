################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_off_normal.cpp \
../TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_action.cpp \
../TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_active.cpp \
../TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_add_task_50_50_0C485C.svg.cpp \
../TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_arrow_right_alt_50_50_CEE5ED.svg.cpp \
../TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_delete_forever_50_50_0A4557.svg.cpp \
../TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_done_50_50_E8F6FB.svg.cpp \
../TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_left_50_50_E8F6FB.svg.cpp \
../TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_right_50_50_E8F6FB.svg.cpp \
../TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_return_50_50_E8F6FB.svg.cpp 

OBJS += \
./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_off_normal.o \
./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_action.o \
./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_active.o \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_add_task_50_50_0C485C.svg.o \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_arrow_right_alt_50_50_CEE5ED.svg.o \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_delete_forever_50_50_0A4557.svg.o \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_done_50_50_E8F6FB.svg.o \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_left_50_50_E8F6FB.svg.o \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_right_50_50_E8F6FB.svg.o \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_return_50_50_E8F6FB.svg.o 

CPP_DEPS += \
./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_off_normal.d \
./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_action.d \
./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_active.d \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_add_task_50_50_0C485C.svg.d \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_arrow_right_alt_50_50_CEE5ED.svg.d \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_delete_forever_50_50_0A4557.svg.d \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_done_50_50_E8F6FB.svg.d \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_left_50_50_E8F6FB.svg.d \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_right_50_50_E8F6FB.svg.d \
./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_return_50_50_E8F6FB.svg.d 


# Each subdirectory must supply rules for building sources it contributes
TouchGFX/generated/images/src/__generated/%.o TouchGFX/generated/images/src/__generated/%.su TouchGFX/generated/images/src/__generated/%.cyclo: ../TouchGFX/generated/images/src/__generated/%.cpp TouchGFX/generated/images/src/__generated/subdir.mk
	arm-none-eabi-g++ "$<" -mcpu=cortex-m4 -std=gnu++14 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32L476xx -c -I"C:/Users/R.K/STM32CubeIDE/workspace_2.1.0/touch_screen_with_max485_once_v1/Core/RS485" -I"C:/Users/R.K/STM32CubeIDE/workspace_2.1.0/touch_screen_with_max485_once_v1/Core/XPT2046" -I"C:/Users/R.K/STM32CubeIDE/workspace_2.1.0/touch_screen_with_max485_once_v1/Core/SSD1963" -I"C:/Users/R.K/STM32CubeIDE/workspace_2.1.0/touch_screen_with_max485_once_v1/Core/Inc" -I"C:/Users/R.K/STM32Cube/Repository/Packs/STMicroelectronics/X-CUBE-TOUCHGFX/4.26.1/Projects/STM32F746G-DISCO/Applications/DynamicGraph/Middlewares/ST/touchgfx/framework/include" -I../TouchGFX/App -I../TouchGFX/target/generated -I../TouchGFX/target -I../Drivers/STM32L4xx_HAL_Driver/Inc -I../Drivers/STM32L4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32L4xx/Include -I../Drivers/CMSIS/Include -I../Middlewares/ST/touchgfx/framework/include -I../TouchGFX/generated/fonts/include -I../TouchGFX/generated/gui_generated/include -I../TouchGFX/generated/images/include -I../TouchGFX/generated/texts/include -I../TouchGFX/generated/videos/include -I../TouchGFX/gui/include -I../Core/Inc -I../Core/RS485 -I../Core/XPT2046 -I../Core/SSD1963 -O0 -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-use-cxa-atexit -Wall -femit-class-debug-always -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-TouchGFX-2f-generated-2f-images-2f-src-2f-__generated

clean-TouchGFX-2f-generated-2f-images-2f-src-2f-__generated:
	-$(RM) ./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_off_normal.cyclo ./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_off_normal.d ./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_off_normal.o ./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_off_normal.su ./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_action.cyclo ./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_action.d ./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_action.o ./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_action.su ./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_active.cyclo ./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_active.d ./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_active.o ./TouchGFX/generated/images/src/__generated/image_alternate_theme_images_widgets_togglebutton_medium_round_text_on_active.su ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_add_task_50_50_0C485C.svg.cyclo ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_add_task_50_50_0C485C.svg.d ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_add_task_50_50_0C485C.svg.o ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_add_task_50_50_0C485C.svg.su ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_arrow_right_alt_50_50_CEE5ED.svg.cyclo ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_arrow_right_alt_50_50_CEE5ED.svg.d ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_arrow_right_alt_50_50_CEE5ED.svg.o ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_arrow_right_alt_50_50_CEE5ED.svg.su ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_delete_forever_50_50_0A4557.svg.cyclo ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_delete_forever_50_50_0A4557.svg.d ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_delete_forever_50_50_0A4557.svg.o ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_delete_forever_50_50_0A4557.svg.su ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_done_50_50_E8F6FB.svg.cyclo ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_done_50_50_E8F6FB.svg.d ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_done_50_50_E8F6FB.svg.o ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_action_done_50_50_E8F6FB.svg.su ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_left_50_50_E8F6FB.svg.cyclo ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_left_50_50_E8F6FB.svg.d ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_left_50_50_E8F6FB.svg.o ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_left_50_50_E8F6FB.svg.su ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_right_50_50_E8F6FB.svg.cyclo ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_right_50_50_E8F6FB.svg.d ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_right_50_50_E8F6FB.svg.o ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_arrow_right_50_50_E8F6FB.svg.su ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_return_50_50_E8F6FB.svg.cyclo ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_return_50_50_E8F6FB.svg.d ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_return_50_50_E8F6FB.svg.o ./TouchGFX/generated/images/src/__generated/image_icon_theme_images_hardware_keyboard_return_50_50_E8F6FB.svg.su

.PHONY: clean-TouchGFX-2f-generated-2f-images-2f-src-2f-__generated

