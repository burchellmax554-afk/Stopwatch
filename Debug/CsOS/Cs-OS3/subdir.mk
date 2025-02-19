################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CsOS/Cs-OS3/os_cfg_app.c \
../CsOS/Cs-OS3/os_core.c \
../CsOS/Cs-OS3/os_data.c \
../CsOS/Cs-OS3/os_dbg.c \
../CsOS/Cs-OS3/os_flag.c \
../CsOS/Cs-OS3/os_mem.c \
../CsOS/Cs-OS3/os_msg.c \
../CsOS/Cs-OS3/os_mutex.c \
../CsOS/Cs-OS3/os_prio.c \
../CsOS/Cs-OS3/os_q.c \
../CsOS/Cs-OS3/os_sem.c \
../CsOS/Cs-OS3/os_stat.c \
../CsOS/Cs-OS3/os_task.c \
../CsOS/Cs-OS3/os_tick.c \
../CsOS/Cs-OS3/os_time.c \
../CsOS/Cs-OS3/os_tmr.c \
../CsOS/Cs-OS3/os_var.c 

C_DEPS += \
./CsOS/Cs-OS3/os_cfg_app.d \
./CsOS/Cs-OS3/os_core.d \
./CsOS/Cs-OS3/os_data.d \
./CsOS/Cs-OS3/os_dbg.d \
./CsOS/Cs-OS3/os_flag.d \
./CsOS/Cs-OS3/os_mem.d \
./CsOS/Cs-OS3/os_msg.d \
./CsOS/Cs-OS3/os_mutex.d \
./CsOS/Cs-OS3/os_prio.d \
./CsOS/Cs-OS3/os_q.d \
./CsOS/Cs-OS3/os_sem.d \
./CsOS/Cs-OS3/os_stat.d \
./CsOS/Cs-OS3/os_task.d \
./CsOS/Cs-OS3/os_tick.d \
./CsOS/Cs-OS3/os_time.d \
./CsOS/Cs-OS3/os_tmr.d \
./CsOS/Cs-OS3/os_var.d 

OBJS += \
./CsOS/Cs-OS3/os_cfg_app.o \
./CsOS/Cs-OS3/os_core.o \
./CsOS/Cs-OS3/os_data.o \
./CsOS/Cs-OS3/os_dbg.o \
./CsOS/Cs-OS3/os_flag.o \
./CsOS/Cs-OS3/os_mem.o \
./CsOS/Cs-OS3/os_msg.o \
./CsOS/Cs-OS3/os_mutex.o \
./CsOS/Cs-OS3/os_prio.o \
./CsOS/Cs-OS3/os_q.o \
./CsOS/Cs-OS3/os_sem.o \
./CsOS/Cs-OS3/os_stat.o \
./CsOS/Cs-OS3/os_task.o \
./CsOS/Cs-OS3/os_tick.o \
./CsOS/Cs-OS3/os_time.o \
./CsOS/Cs-OS3/os_tmr.o \
./CsOS/Cs-OS3/os_var.o 


# Each subdirectory must supply rules for building sources it contributes
CsOS/Cs-OS3/%.o: ../CsOS/Cs-OS3/%.c CsOS/Cs-OS3/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -DCPU_MCXN947VDF -DCPU_MCXN947VDF_cm33 -DCPU_MCXN947VDF_cm33_core0 -DSDK_DEBUGCONSOLE=1 -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -DSERIAL_PORT_TYPE_UART=1 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -D__REDLIB__ -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/board" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/source" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/device" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/CMSIS" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/startup" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/CsOS/Cs-CFG" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/CsOS/Cs-CPU" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/CsOS/Cs-LIB" -I"/Users/maxburrchell/Library/CloudStorage/OneDrive-WesternWashingtonUniversity/EECE444/mbLab2Repo/mbLab2Project/CsOS/Cs-OS3" -O0 -fno-common -g3 -gdwarf-4 -pedantic -Wall -Wextra -Wconversion -Wlogical-op -Wmissing-declarations -Wredundant-decls -Wshadow -Wswitch-default -Wundef -Wfloat-equal -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -Wstrict-prototypes -Wunused-parameter -v -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -mcmse -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-CsOS-2f-Cs-2d-OS3

clean-CsOS-2f-Cs-2d-OS3:
	-$(RM) ./CsOS/Cs-OS3/os_cfg_app.d ./CsOS/Cs-OS3/os_cfg_app.o ./CsOS/Cs-OS3/os_core.d ./CsOS/Cs-OS3/os_core.o ./CsOS/Cs-OS3/os_data.d ./CsOS/Cs-OS3/os_data.o ./CsOS/Cs-OS3/os_dbg.d ./CsOS/Cs-OS3/os_dbg.o ./CsOS/Cs-OS3/os_flag.d ./CsOS/Cs-OS3/os_flag.o ./CsOS/Cs-OS3/os_mem.d ./CsOS/Cs-OS3/os_mem.o ./CsOS/Cs-OS3/os_msg.d ./CsOS/Cs-OS3/os_msg.o ./CsOS/Cs-OS3/os_mutex.d ./CsOS/Cs-OS3/os_mutex.o ./CsOS/Cs-OS3/os_prio.d ./CsOS/Cs-OS3/os_prio.o ./CsOS/Cs-OS3/os_q.d ./CsOS/Cs-OS3/os_q.o ./CsOS/Cs-OS3/os_sem.d ./CsOS/Cs-OS3/os_sem.o ./CsOS/Cs-OS3/os_stat.d ./CsOS/Cs-OS3/os_stat.o ./CsOS/Cs-OS3/os_task.d ./CsOS/Cs-OS3/os_task.o ./CsOS/Cs-OS3/os_tick.d ./CsOS/Cs-OS3/os_tick.o ./CsOS/Cs-OS3/os_time.d ./CsOS/Cs-OS3/os_time.o ./CsOS/Cs-OS3/os_tmr.d ./CsOS/Cs-OS3/os_tmr.o ./CsOS/Cs-OS3/os_var.d ./CsOS/Cs-OS3/os_var.o

.PHONY: clean-CsOS-2f-Cs-2d-OS3

