################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Sources/Bsw/Dma.c \
../Sources/Bsw/Dsadc.c \
../Sources/Bsw/Fcc.c \
../Sources/Bsw/TMAdc.c \
../Sources/Bsw/eGtm.c 

C_DEPS += \
./Sources/Bsw/Dma.d \
./Sources/Bsw/Dsadc.d \
./Sources/Bsw/Fcc.d \
./Sources/Bsw/TMAdc.d \
./Sources/Bsw/eGtm.d 

OBJS += \
./Sources/Bsw/Dma.o \
./Sources/Bsw/Dsadc.o \
./Sources/Bsw/Fcc.o \
./Sources/Bsw/TMAdc.o \
./Sources/Bsw/eGtm.o 


# Each subdirectory must supply rules for building sources it contributes
Sources/Bsw/%.o: ../Sources/Bsw/%.c Sources/Bsw/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AURIX GCC Compiler'
	tricore-elf-gcc -std=c99 "@C:/Users/dinub/AURIX-v1.10.4-L-workspace/TC497N_ConverterProject/TriCore Debug (GCC)/AURIX_GCC_Compiler-Include_paths__-I_.opt" -Og -g3 -gdwarf-3 -Wall -c -fmessage-length=0 -fno-common -fstrict-volatile-bitfields -fdata-sections -ffunction-sections -mcpu=tc49xx -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-Sources-2f-Bsw

clean-Sources-2f-Bsw:
	-$(RM) ./Sources/Bsw/Dma.d ./Sources/Bsw/Dma.o ./Sources/Bsw/Dsadc.d ./Sources/Bsw/Dsadc.o ./Sources/Bsw/Fcc.d ./Sources/Bsw/Fcc.o ./Sources/Bsw/TMAdc.d ./Sources/Bsw/TMAdc.o ./Sources/Bsw/eGtm.d ./Sources/Bsw/eGtm.o

.PHONY: clean-Sources-2f-Bsw

