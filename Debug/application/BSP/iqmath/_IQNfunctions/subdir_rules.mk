################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
application/BSP/iqmath/_IQNfunctions/%.o: ../application/BSP/iqmath/_IQNfunctions/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"S:/ccs_20_1/ccs/tools/compiler/ti-cgt-armllvm_4.0.3.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/Debug" -I"C:/ti/mspm0_sdk_2_03_00_07/source/third_party/CMSIS/Core/Include" -I"C:/ti/mspm0_sdk_2_03_00_07/source" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/application/APP" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/application/TASK" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/application/BSP" -gdwarf-3 -MMD -MP -MF"application/BSP/iqmath/_IQNfunctions/$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


