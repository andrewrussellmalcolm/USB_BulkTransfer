################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/USBD_Vendor/Src/usbd_vendor.c 

OBJS += \
./Drivers/USBD_Vendor/Src/usbd_vendor.o 

C_DEPS += \
./Drivers/USBD_Vendor/Src/usbd_vendor.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/USBD_Vendor/Src/%.o Drivers/USBD_Vendor/Src/%.su Drivers/USBD_Vendor/Src/%.cyclo: ../Drivers/USBD_Vendor/Src/%.c Drivers/USBD_Vendor/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32L476xx -c -I../Core/Inc -I../Drivers/STM32L4xx_HAL_Driver/Inc -I../Drivers/STM32L4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32L4xx/Include -I../Drivers/CMSIS/Include -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CustomHID/Inc -I"/home/andrew/STM32CubeIDE/workspace_1.19.0/USB_BulkTransfer/Drivers/USBD_Vendor" -I"/home/andrew/STM32CubeIDE/workspace_1.19.0/USB_BulkTransfer/Drivers/USBD_Vendor/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-USBD_Vendor-2f-Src

clean-Drivers-2f-USBD_Vendor-2f-Src:
	-$(RM) ./Drivers/USBD_Vendor/Src/usbd_vendor.cyclo ./Drivers/USBD_Vendor/Src/usbd_vendor.d ./Drivers/USBD_Vendor/Src/usbd_vendor.o ./Drivers/USBD_Vendor/Src/usbd_vendor.su

.PHONY: clean-Drivers-2f-USBD_Vendor-2f-Src

