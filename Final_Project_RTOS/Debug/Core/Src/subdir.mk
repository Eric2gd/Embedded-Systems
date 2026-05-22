################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/adc_manager.c \
../Core/Src/alarm_manager.c \
../Core/Src/filter.c \
../Core/Src/freertos.c \
../Core/Src/heartbeat.c \
../Core/Src/main.c \
../Core/Src/pwm_controller.c \
../Core/Src/stm32f0xx_hal_msp.c \
../Core/Src/stm32f0xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_config.c \
../Core/Src/system_stm32f0xx.c \
../Core/Src/usart_comm.c \
../Core/Src/watchdog_manager.c 

OBJS += \
./Core/Src/adc_manager.o \
./Core/Src/alarm_manager.o \
./Core/Src/filter.o \
./Core/Src/freertos.o \
./Core/Src/heartbeat.o \
./Core/Src/main.o \
./Core/Src/pwm_controller.o \
./Core/Src/stm32f0xx_hal_msp.o \
./Core/Src/stm32f0xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_config.o \
./Core/Src/system_stm32f0xx.o \
./Core/Src/usart_comm.o \
./Core/Src/watchdog_manager.o 

C_DEPS += \
./Core/Src/adc_manager.d \
./Core/Src/alarm_manager.d \
./Core/Src/filter.d \
./Core/Src/freertos.d \
./Core/Src/heartbeat.d \
./Core/Src/main.d \
./Core/Src/pwm_controller.d \
./Core/Src/stm32f0xx_hal_msp.d \
./Core/Src/stm32f0xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_config.d \
./Core/Src/system_stm32f0xx.d \
./Core/Src/usart_comm.d \
./Core/Src/watchdog_manager.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F091xC -c -I../Core/Inc -I../Drivers/STM32F0xx_HAL_Driver/Inc -I../Drivers/STM32F0xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F0xx/Include -I../Drivers/CMSIS/Include -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM0 -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/adc_manager.cyclo ./Core/Src/adc_manager.d ./Core/Src/adc_manager.o ./Core/Src/adc_manager.su ./Core/Src/alarm_manager.cyclo ./Core/Src/alarm_manager.d ./Core/Src/alarm_manager.o ./Core/Src/alarm_manager.su ./Core/Src/filter.cyclo ./Core/Src/filter.d ./Core/Src/filter.o ./Core/Src/filter.su ./Core/Src/freertos.cyclo ./Core/Src/freertos.d ./Core/Src/freertos.o ./Core/Src/freertos.su ./Core/Src/heartbeat.cyclo ./Core/Src/heartbeat.d ./Core/Src/heartbeat.o ./Core/Src/heartbeat.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/pwm_controller.cyclo ./Core/Src/pwm_controller.d ./Core/Src/pwm_controller.o ./Core/Src/pwm_controller.su ./Core/Src/stm32f0xx_hal_msp.cyclo ./Core/Src/stm32f0xx_hal_msp.d ./Core/Src/stm32f0xx_hal_msp.o ./Core/Src/stm32f0xx_hal_msp.su ./Core/Src/stm32f0xx_it.cyclo ./Core/Src/stm32f0xx_it.d ./Core/Src/stm32f0xx_it.o ./Core/Src/stm32f0xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_config.cyclo ./Core/Src/system_config.d ./Core/Src/system_config.o ./Core/Src/system_config.su ./Core/Src/system_stm32f0xx.cyclo ./Core/Src/system_stm32f0xx.d ./Core/Src/system_stm32f0xx.o ./Core/Src/system_stm32f0xx.su ./Core/Src/usart_comm.cyclo ./Core/Src/usart_comm.d ./Core/Src/usart_comm.o ./Core/Src/usart_comm.su ./Core/Src/watchdog_manager.cyclo ./Core/Src/watchdog_manager.d ./Core/Src/watchdog_manager.o ./Core/Src/watchdog_manager.su

.PHONY: clean-Core-2f-Src

