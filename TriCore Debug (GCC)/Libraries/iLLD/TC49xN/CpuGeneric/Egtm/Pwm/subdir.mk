################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Libraries/iLLD/TC49xN/CpuGeneric/Egtm/Pwm/IfxEgtm_Pwm.c 

C_DEPS += \
./Libraries/iLLD/TC49xN/CpuGeneric/Egtm/Pwm/IfxEgtm_Pwm.d 

OBJS += \
./Libraries/iLLD/TC49xN/CpuGeneric/Egtm/Pwm/IfxEgtm_Pwm.o 


# Each subdirectory must supply rules for building sources it contributes
Libraries/iLLD/TC49xN/CpuGeneric/Egtm/Pwm/%.o: ../Libraries/iLLD/TC49xN/CpuGeneric/Egtm/Pwm/%.c Libraries/iLLD/TC49xN/CpuGeneric/Egtm/Pwm/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AURIX GCC Compiler'
	tricore-elf-gcc -std=c99 "@C:/Users/dinub/AURIX-v1.10.4-L-workspace/tc497N_Prj/TriCore Debug (GCC)/AURIX_GCC_Compiler-Include_paths__-I_.opt" -Og -g3 -gdwarf-3 -Wall -c -fmessage-length=0 -fno-common -fstrict-volatile-bitfields -fdata-sections -ffunction-sections -mcpu=tc49xx -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-Libraries-2f-iLLD-2f-TC49xN-2f-CpuGeneric-2f-Egtm-2f-Pwm

clean-Libraries-2f-iLLD-2f-TC49xN-2f-CpuGeneric-2f-Egtm-2f-Pwm:
	-$(RM) ./Libraries/iLLD/TC49xN/CpuGeneric/Egtm/Pwm/IfxEgtm_Pwm.d ./Libraries/iLLD/TC49xN/CpuGeneric/Egtm/Pwm/IfxEgtm_Pwm.o

.PHONY: clean-Libraries-2f-iLLD-2f-TC49xN-2f-CpuGeneric-2f-Egtm-2f-Pwm

