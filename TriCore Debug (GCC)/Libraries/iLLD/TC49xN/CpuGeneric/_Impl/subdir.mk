################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAdcCdspFw_cfg.c \
../Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAp_cfg.c \
../Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAsclin_cfg.c \
../Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxDma_cfg.c \
../Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxEgtm_cfg.c \
../Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxGpt12_cfg.c \
../Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxGtm_cfg.c \
../Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxPort_cfg.c 

C_DEPS += \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAdcCdspFw_cfg.d \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAp_cfg.d \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAsclin_cfg.d \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxDma_cfg.d \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxEgtm_cfg.d \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxGpt12_cfg.d \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxGtm_cfg.d \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxPort_cfg.d 

OBJS += \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAdcCdspFw_cfg.o \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAp_cfg.o \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAsclin_cfg.o \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxDma_cfg.o \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxEgtm_cfg.o \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxGpt12_cfg.o \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxGtm_cfg.o \
./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxPort_cfg.o 


# Each subdirectory must supply rules for building sources it contributes
Libraries/iLLD/TC49xN/CpuGeneric/_Impl/%.o: ../Libraries/iLLD/TC49xN/CpuGeneric/_Impl/%.c Libraries/iLLD/TC49xN/CpuGeneric/_Impl/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AURIX GCC Compiler'
	tricore-elf-gcc -std=c99 "@C:/Users/dinub/AURIX-v1.10.4-L-workspace/TC497N_ConverterProject/TriCore Debug (GCC)/AURIX_GCC_Compiler-Include_paths__-I_.opt" -Og -g3 -gdwarf-3 -Wall -c -fmessage-length=0 -fno-common -fstrict-volatile-bitfields -fdata-sections -ffunction-sections -mcpu=tc49xx -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-Libraries-2f-iLLD-2f-TC49xN-2f-CpuGeneric-2f-_Impl

clean-Libraries-2f-iLLD-2f-TC49xN-2f-CpuGeneric-2f-_Impl:
	-$(RM) ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAdcCdspFw_cfg.d ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAdcCdspFw_cfg.o ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAp_cfg.d ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAp_cfg.o ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAsclin_cfg.d ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxAsclin_cfg.o ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxDma_cfg.d ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxDma_cfg.o ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxEgtm_cfg.d ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxEgtm_cfg.o ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxGpt12_cfg.d ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxGpt12_cfg.o ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxGtm_cfg.d ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxGtm_cfg.o ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxPort_cfg.d ./Libraries/iLLD/TC49xN/CpuGeneric/_Impl/IfxPort_cfg.o

.PHONY: clean-Libraries-2f-iLLD-2f-TC49xN-2f-CpuGeneric-2f-_Impl

