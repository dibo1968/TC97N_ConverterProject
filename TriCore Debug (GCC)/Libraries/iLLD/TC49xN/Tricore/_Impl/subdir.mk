################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCan_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCanxl_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCpu_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxDre_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxEray_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxFlash_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxHsphy_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxHssl_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxI2c_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxLeth_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxMsc_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxPsi5_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxPsi5s_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxQspi_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxSdmmc_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxSent_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxStm_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxVmt_cfg.c \
../Libraries/iLLD/TC49xN/Tricore/_Impl/IfxXspi_cfg.c 

C_DEPS += \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCan_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCanxl_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCpu_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxDre_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxEray_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxFlash_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxHsphy_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxHssl_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxI2c_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxLeth_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxMsc_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxPsi5_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxPsi5s_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxQspi_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxSdmmc_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxSent_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxStm_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxVmt_cfg.d \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxXspi_cfg.d 

OBJS += \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCan_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCanxl_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCpu_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxDre_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxEray_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxFlash_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxHsphy_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxHssl_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxI2c_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxLeth_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxMsc_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxPsi5_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxPsi5s_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxQspi_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxSdmmc_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxSent_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxStm_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxVmt_cfg.o \
./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxXspi_cfg.o 


# Each subdirectory must supply rules for building sources it contributes
Libraries/iLLD/TC49xN/Tricore/_Impl/%.o: ../Libraries/iLLD/TC49xN/Tricore/_Impl/%.c Libraries/iLLD/TC49xN/Tricore/_Impl/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AURIX GCC Compiler'
	tricore-elf-gcc -std=c99 "@C:/Users/dinub/AURIX-v1.10.4-L-workspace/TC497N_ConverterProject/TriCore Debug (GCC)/AURIX_GCC_Compiler-Include_paths__-I_.opt" -Og -g3 -gdwarf-3 -Wall -c -fmessage-length=0 -fno-common -fstrict-volatile-bitfields -fdata-sections -ffunction-sections -mcpu=tc49xx -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-Libraries-2f-iLLD-2f-TC49xN-2f-Tricore-2f-_Impl

clean-Libraries-2f-iLLD-2f-TC49xN-2f-Tricore-2f-_Impl:
	-$(RM) ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCan_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCan_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCanxl_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCanxl_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCpu_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxCpu_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxDre_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxDre_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxEray_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxEray_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxFlash_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxFlash_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxHsphy_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxHsphy_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxHssl_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxHssl_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxI2c_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxI2c_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxLeth_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxLeth_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxMsc_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxMsc_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxPsi5_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxPsi5_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxPsi5s_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxPsi5s_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxQspi_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxQspi_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxSdmmc_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxSdmmc_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxSent_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxSent_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxStm_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxStm_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxVmt_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxVmt_cfg.o ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxXspi_cfg.d ./Libraries/iLLD/TC49xN/Tricore/_Impl/IfxXspi_cfg.o

.PHONY: clean-Libraries-2f-iLLD-2f-TC49xN-2f-Tricore-2f-_Impl

