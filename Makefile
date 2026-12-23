include $(DEVKITPRO)/libnx/switch_rules

ARCH := -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE
CXXFLAGS := -O2 -Wall -std=gnu++17 -fno-exceptions -fno-rtti -ffunction-sections $(ARCH) -D__SWITCH__ -isystem $(LIBNX)/include
OUT := out/atmosphere/contents/4200000000D4EAD0

all:
	mkdir -p build/exefs $(OUT)/flags
	$(CXX) $(CXXFLAGS) -c source/main.cpp -o build/main.o
	$(CXX) -specs=$(LIBNX)/switch.specs $(ARCH) build/main.o -L$(LIBNX)/lib -lnx -o build/dreadmap.elf
	elf2nso build/dreadmap.elf build/exefs/main
	npdmtool dreadmap.json build/exefs/main.npdm
	build_pfs0 build/exefs $(OUT)/exefs.nsp
	touch $(OUT)/flags/boot2.flag

clean:
	rm -rf build out
