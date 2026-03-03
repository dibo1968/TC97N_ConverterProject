################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Libraries/iLLD/TC49xN/CpuGeneric/Adc/Dsadc/IfxAdc_Dsadc.c 

C_DEPS += \
./Libraries/iLLD/TC49xN/CpuGeneric/Adc/Dsadc/IfxAdc_Dsadc.d 

OBJS += \
./Libraries/iLLD/TC49xN/CpuGeneric/Adc/Dsadc/IfxAdc_Dsadc.o 


# Each subdirectory must supply rules for building sources it contributes
Libraries/iLLD/TC49xN/CpuGeneric/Adc/Dsadc/%.o: ../Libraries/iLLD/TC49xN/CpuGeneric/Adc/Dsadc/%.c Libraries/iLLD/TC49xN/CpuGeneric/Adc/Dsadc/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AURIX GCC Compiler'
	tricore-elf-gcc -std=c99 "@C:/Users/dinub/AURIX-v1.10.4-L-workspace/TC497N_ConverterProject/TriCore Debug (GCC)/AURIX_GCC_Compiler-Include_paths__-I_.opt" -Og -g3 -gdwarf-3 -Wall -c -fmessage-length=0 -fno-common -fstrict-volatile-bitfields -fdata-sections -ffunction-sections -mcpu=tc49xx -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-Libraries-2f-iLLD-2f-TC49xN-2f-CpuGeneric-2f-Adc-2f-Dsadc

clean-Libraries-2f-iLLD-2f-TC49xN-2f-CpuGeneric-2f-Adc-2f-Dsadc:
	-$(RM) ./Libraries/iLLD/TC49xN/CpuGeneric/Adc/Dsadc/IfxAdc_Dsadc.d ./Libraries/iLLD/TC49xN/CpuGeneric/Adc/Dsadc/IfxAdc_Dsadc.o

.PHONY: clean-Libraries-2f-iLLD-2f-TC49xN-2f-CpuGeneric-2f-Adc-2f-Dsadc

