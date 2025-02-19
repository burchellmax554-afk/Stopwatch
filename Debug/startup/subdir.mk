################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../startup/boot_multicore_slave.c \
../startup/startup_mcxn947_cm33_core0.c 

C_DEPS += \
./startup/boot_multicore_slave.d \
./startup/startup_mcxn947_cm33_core0.d 

OBJS += \
./startup/boot_multicore_slave.o \
./startup/startup_mcxn947_cm33_core0.o 


# Each subdirectory must supply rules for building sources it contributes
startup/%.o: ../startup/%.c startup/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -DCPU_MCXN947VDF -DCPU_MCXN947VDF_cm33 -DCPU_MCXN947VDF_cm33_core0 -DSDK_DEBUGCONSOLE=1 -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -DSERIAL_PORT_TYPE_UART=1 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -D__REDLIB__ -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/board" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/source" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/device" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/CMSIS" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/startup" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/CsOS/Cs-CFG" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/CsOS/Cs-CPU" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/CsOS/Cs-LIB" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/CsOS/Cs-OS3" -O0 -fno-common -g3 -gdwarf-4 -pedantic -Wall -Wextra -Wconversion -Wlogical-op -Wmissing-declarations -Wredundant-decls -Wshadow -Wswitch-default -Wundef -Wfloat-equal -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -Wstrict-prototypes -Wunused-parameter -v -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -mcmse -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-startup

clean-startup:
	-$(RM) ./startup/boot_multicore_slave.d ./startup/boot_multicore_slave.o ./startup/startup_mcxn947_cm33_core0.d ./startup/startup_mcxn947_cm33_core0.o

.PHONY: clean-startup

