################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../MBEDTLS/Target/hardware_rng.c 

OBJS += \
./MBEDTLS/Target/hardware_rng.o 

C_DEPS += \
./MBEDTLS/Target/hardware_rng.d 


# Each subdirectory must supply rules for building sources it contributes
MBEDTLS/Target/%.o MBEDTLS/Target/%.su MBEDTLS/Target/%.cyclo: ../MBEDTLS/Target/%.c MBEDTLS/Target/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F429xx '-DMBEDTLS_CONFIG_FILE=<mbedtls_config.h>' -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../MBEDTLS/App -I../Middlewares/Third_Party/mbedTLS/include/mbedtls -I../Middlewares/Third_Party/mbedTLS/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-MBEDTLS-2f-Target

clean-MBEDTLS-2f-Target:
	-$(RM) ./MBEDTLS/Target/hardware_rng.cyclo ./MBEDTLS/Target/hardware_rng.d ./MBEDTLS/Target/hardware_rng.o ./MBEDTLS/Target/hardware_rng.su

.PHONY: clean-MBEDTLS-2f-Target

