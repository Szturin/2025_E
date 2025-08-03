################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"S:/ccs_20_1/ccs/tools/compiler/ti-cgt-armllvm_4.0.3.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/Debug" -I"C:/ti/mspm0_sdk_2_03_00_07/source/third_party/CMSIS/Core/Include" -I"C:/ti/mspm0_sdk_2_03_00_07/source" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/application/APP" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/application/TASK" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/application/BSP" -gdwarf-3 -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

build-358697359: ../main.syscfg
	@echo 'Building file: "$<"'
	@echo 'Invoking: SysConfig'
	"S:/ccs_20_1/ccs/utils/sysconfig_1.23.0/sysconfig_cli.bat" --script "S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/main.syscfg" -o "." -s "C:/ti/mspm0_sdk_2_03_00_07/.metadata/product.json" -d "MSPM0G350X" -p "LQFP-64(PM)" -r "Default" --context "system" --compiler ticlang
	@echo 'Finished building: "$<"'
	@echo ' '

device_linker.cmd: build-358697359 ../main.syscfg
device.opt: build-358697359
device.cmd.genlibs: build-358697359
ti_msp_dl_config.c: build-358697359
ti_msp_dl_config.h: build-358697359
Event.dot: build-358697359

%.o: ./%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"S:/ccs_20_1/ccs/tools/compiler/ti-cgt-armllvm_4.0.3.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/Debug" -I"C:/ti/mspm0_sdk_2_03_00_07/source/third_party/CMSIS/Core/Include" -I"C:/ti/mspm0_sdk_2_03_00_07/source" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/application/APP" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/application/TASK" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/application/BSP" -gdwarf-3 -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

startup_mspm0g350x_ticlang.o: C:/ti/mspm0_sdk_2_03_00_07/source/ti/devices/msp/m0p/startup_system_files/ticlang/startup_mspm0g350x_ticlang.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"S:/ccs_20_1/ccs/tools/compiler/ti-cgt-armllvm_4.0.3.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/Debug" -I"C:/ti/mspm0_sdk_2_03_00_07/source/third_party/CMSIS/Core/Include" -I"C:/ti/mspm0_sdk_2_03_00_07/source" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/application/APP" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/application/TASK" -I"S:/1_CCS_project/2025_e_Test1/mspm0-g3507_-robo-car-master/application/BSP" -gdwarf-3 -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


