################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Sources/Model/subdir.mk
-include Sources/Bsw/subdir.mk
-include Sources/Api/subdir.mk
-include Libraries/iLLD/TC49xN/Tricore/_Lib/DataHandling/subdir.mk
-include Libraries/iLLD/TC49xN/Tricore/_Impl/subdir.mk
-include Libraries/iLLD/TC49xN/Tricore/Wtu/Std/subdir.mk
-include Libraries/iLLD/TC49xN/Tricore/Vmt/Std/subdir.mk
-include Libraries/iLLD/TC49xN/Tricore/Stm/Timer/subdir.mk
-include Libraries/iLLD/TC49xN/Tricore/Stm/Std/subdir.mk
-include Libraries/iLLD/TC49xN/Tricore/Smu/Std/subdir.mk
-include Libraries/iLLD/TC49xN/Tricore/Smm/Std/subdir.mk
-include Libraries/iLLD/TC49xN/Tricore/Pms/Std/subdir.mk
-include Libraries/iLLD/TC49xN/Tricore/Cpu/Trap/subdir.mk
-include Libraries/iLLD/TC49xN/Tricore/Cpu/Std/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/_PinMap/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/_Impl/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Src/Std/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Port/Std/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Gtm/Std/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Egtm/Trigger/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Egtm/Std/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Egtm/Atom/Pwm/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Dma/Std/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Dma/Dma/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Clock/Std/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Asclin/Std/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Asclin/Asc/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Ap/Std/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Adc/Tmadc/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Adc/Std/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Adc/Fcc/subdir.mk
-include Libraries/iLLD/TC49xN/CpuGeneric/Adc/Dsadc/subdir.mk
-include Libraries/Service/CpuGeneric/SysSe/Time/subdir.mk
-include Libraries/Service/CpuGeneric/SysSe/Math/subdir.mk
-include Libraries/Service/CpuGeneric/SysSe/General/subdir.mk
-include Libraries/Service/CpuGeneric/SysSe/Comm/subdir.mk
-include Libraries/Service/CpuGeneric/SysSe/Bsp/subdir.mk
-include Libraries/Service/CpuGeneric/StdIf/subdir.mk
-include Libraries/Service/CpuGeneric/If/subdir.mk
-include Libraries/Infra/Ssw/TC49xN/Tricore/subdir.mk
-include Libraries/Infra/Platform/Tricore/Compilers/subdir.mk
-include Libraries/Infra/Ipc/Tricore/ipc/src/subdir.mk
-include Configurations/subdir.mk
-include subdir.mk
ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := TC497N_ConverterProject
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
TC497N_ConverterProject.hex \

SECONDARY_LIST += \
TC497N_ConverterProject.lst \

SECONDARY_SIZE += \
TC497N_ConverterProject.siz \


# All Target
all: main-build

# Main-build Target
main-build: TC497N_ConverterProject.elf secondary-outputs

# Tool invocations
TC497N_ConverterProject.elf: $(OBJS) ../Lcf_Gnuc_Tricore_Tc.lsl makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Building target: $@'
	@echo 'Invoking: AURIX GCC Linker'
	tricore-elf-gcc -T"../Lcf_Gnuc_Tricore_Tc.lsl" -nocrt0 -Wl,--gc-sections -mcpu=tc49xx -o "TC497N_ConverterProject.elf" $(OBJS)
	@echo 'Finished building target: $@'
	@echo ' '

TC497N_ConverterProject.hex: TC497N_ConverterProject.elf makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: AURIX Object Copy'
	tricore-elf-objcopy -O ihex "TC497N_ConverterProject.elf" "TC497N_ConverterProject.hex"
	@echo 'Finished building: $@'
	@echo ' '

TC497N_ConverterProject.lst: TC497N_ConverterProject.elf makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: AURIX Create Listing'
	tricore-elf-objdump -h -S "TC497N_ConverterProject.elf" > "TC497N_ConverterProject.lst"
	@echo 'Finished building: $@'
	@echo ' '

TC497N_ConverterProject.siz: TC497N_ConverterProject.elf makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: AURIX Print Size'
	tricore-elf-size  --format=berkeley "TC497N_ConverterProject.elf"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) TC497N_ConverterProject.elf TC497N_ConverterProject.hex TC497N_ConverterProject.lst TC497N_ConverterProject.siz
	-@echo ' '

secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents main-build

-include ../makefile.targets
