################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Sources/Api/ApiDab.c 

C_DEPS += \
./Sources/Api/ApiDab.d 

OBJS += \
./Sources/Api/ApiDab.o 


# Each subdirectory must supply rules for building sources it contributes
Sources/Api/%.o: ../Sources/Api/%.c Sources/Api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AURIX GCC Compiler'
	tricore-elf-gcc -std=c99 "@C:/Users/dinub/AURIX-v1.10.4-L-workspace/TC497N_ConverterProject/TriCore Debug (GCC)/AURIX_GCC_Compiler-Include_paths__-I_.opt" -Og -g3 -gdwarf-3 -Wall -c -fmessage-length=0 -fno-common -fstrict-volatile-bitfields -fdata-sections -ffunction-sections -mcpu=tc49xx -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-Sources-2f-Api

clean-Sources-2f-Api:
	-$(RM) ./Sources/Api/ApiDab.d ./Sources/Api/ApiDab.o

.PHONY: clean-Sources-2f-Api

