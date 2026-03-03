################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Sources/Model/DAB_PWMTask.c 

C_DEPS += \
./Sources/Model/DAB_PWMTask.d 

OBJS += \
./Sources/Model/DAB_PWMTask.o 


# Each subdirectory must supply rules for building sources it contributes
Sources/Model/%.o: ../Sources/Model/%.c Sources/Model/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AURIX GCC Compiler'
	tricore-elf-gcc -std=c99 "@C:/Users/dinub/AURIX-v1.10.4-L-workspace/TC497N_ConverterProject/TriCore Debug (GCC)/AURIX_GCC_Compiler-Include_paths__-I_.opt" -Og -g3 -gdwarf-3 -Wall -c -fmessage-length=0 -fno-common -fstrict-volatile-bitfields -fdata-sections -ffunction-sections -mcpu=tc49xx -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-Sources-2f-Model

clean-Sources-2f-Model:
	-$(RM) ./Sources/Model/DAB_PWMTask.d ./Sources/Model/DAB_PWMTask.o

.PHONY: clean-Sources-2f-Model

