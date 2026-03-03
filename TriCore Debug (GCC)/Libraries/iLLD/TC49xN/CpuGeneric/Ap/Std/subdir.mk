################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/IfxApApu.c \
../Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/IfxApProt.c 

C_DEPS += \
./Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/IfxApApu.d \
./Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/IfxApProt.d 

OBJS += \
./Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/IfxApApu.o \
./Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/IfxApProt.o 


# Each subdirectory must supply rules for building sources it contributes
Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/%.o: ../Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/%.c Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AURIX GCC Compiler'
	tricore-elf-gcc -std=c99 "@C:/Users/dinub/AURIX-v1.10.4-L-workspace/TC497N_ConverterProject/TriCore Debug (GCC)/AURIX_GCC_Compiler-Include_paths__-I_.opt" -Og -g3 -gdwarf-3 -Wall -c -fmessage-length=0 -fno-common -fstrict-volatile-bitfields -fdata-sections -ffunction-sections -mcpu=tc49xx -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-Libraries-2f-iLLD-2f-TC49xN-2f-CpuGeneric-2f-Ap-2f-Std

clean-Libraries-2f-iLLD-2f-TC49xN-2f-CpuGeneric-2f-Ap-2f-Std:
	-$(RM) ./Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/IfxApApu.d ./Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/IfxApApu.o ./Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/IfxApProt.d ./Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/IfxApProt.o

.PHONY: clean-Libraries-2f-iLLD-2f-TC49xN-2f-CpuGeneric-2f-Ap-2f-Std

