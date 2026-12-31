ifeq ($(strip $(DEVKITARM)),)
$(error Falta DEVKITARM. Usa la terminal de devkitPro o el contenedor de la guía)
endif

.DEFAULT_GOAL := all
GAME_TITLE := NyxDS
GAME_SUBTITLE1 := Foundation 0.3
GAME_SUBTITLE2 := Nyxclaw
LIBPATHS := -L$(DEVKITPRO)/libnds/lib
include $(DEVKITARM)/ds_rules

ARCH := -march=armv5te -mtune=arm946e-s
CXXFLAGS := $(ARCH) -std=gnu++17 -O2 -Wall -Wextra -fno-exceptions -fno-rtti \
            -ffunction-sections -fdata-sections -DARM9 -isystem $(LIBNDS)/include
LD := $(CXX)
LDFLAGS := -specs=ds_arm9.specs $(ARCH) -Wl,-Map,build/NyxDS.map
LIBS := -lnds9
OFILES := build/main.o build/display.o
DEPSDIR := .

.PHONY: all clean
all: build/NyxDS.nds
build/NyxDS.nds: build/NyxDS.elf
build/NyxDS.elf: $(OFILES)
$(OFILES): Makefile | build
build:
	mkdir -p build
build/%.o: %.cpp
	$(CXX) $(_EXTRADEFS) $(CXXFLAGS) -MMD -MP -c $< -o $@
clean:
	rm -f build/NyxDS.nds build/NyxDS.elf build/NyxDS.map NyxDS.lst $(OFILES) $(OFILES:.o=.d)
-include $(OFILES:.o=.d)
