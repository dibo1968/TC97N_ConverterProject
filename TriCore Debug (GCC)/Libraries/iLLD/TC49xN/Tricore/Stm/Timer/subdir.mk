################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Libraries/iLLD/TC49xN/Tricore/Stm/Timer/IfxStm_Timer.c 

C_DEPS += \
./Libraries/iLLD/TC49xN/Tricore/Stm/Timer/IfxStm_Timer.d 

OBJS += \
./Libraries/iLLD/TC49xN/Tricore/Stm/Timer/IfxStm_Timer.o 


# Each subdirectory must supply rules for building sources it contributes
Libraries/iLLD/TC49xN/Tricore/Stm/Timer/%.o: ../Libraries/iLLD/TC49xN/Tricore/Stm/Timer/%.c Libraries/iLLD/TC49xN/Tricore/Stm/Timer/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AURIX GCC Compiler'
	tricore-elf-gcc -std=c99 "@C:/Users/dinub/AURIX-v1.10.4-L-workspace/TC497N_ConverterProject/TriCore Debug (GCC)/AURIX_GCC_Compiler-Include_paths__-I_.opt" -Og -g3 -gdwarf-3 -Wall -c -fmessage-length=0 -fno-common -fstrict-volatile-bitfields -fdata-sections -ffunction-sections -mcpu=tc49xx -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-Libraries-2f-iLLD-2f-TC49xN-2f-Tricore-2f-Stm-2f-Timer

clean-Libraries-2f-iLLD-2f-TC49xN-2f-Tricore-2f-Stm-2f-Timer:
	-$(RM) ./Libraries/iLLD/TC49xN/Tricore/Stm/Timer/IfxStm_Timer.d ./Libraries/iLLD/TC49xN/Tricore/Stm/Timer/IfxStm_Timer.o

.PHONY: clean-Libraries-2f-iLLD-2f-TC49xN-2f-Tricore-2f-Stm-2f-Timer

