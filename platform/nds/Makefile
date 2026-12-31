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
            -ffunction-sections -fdata-sections -DARM9 -isystem $(LIBNDS)/include -I../../core
LD := $(CXX)
LDFLAGS = -specs=ds_arm9.specs $(ARCH) -Wl,-Map,$(@:.elf=.map)
LIBS := -lnds9
FOUNDATION := build/main.o build/display.o
ECLIPSE := build/eclipse_main.o build/eclipse.o build/controls.o build/library.o
OBJECTS := $(FOUNDATION) $(ECLIPSE)
DEPSDIR := .

.PHONY: all clean foundation eclipse
all: foundation eclipse
foundation: build/NyxDS.nds
eclipse: build/NyxDS-Eclipse.nds
build/NyxDS.nds: build/NyxDS.elf
build/NyxDS.elf: OFILES := $(FOUNDATION)
build/NyxDS.elf: $(FOUNDATION)
build/NyxDS-Eclipse.nds: GAME_SUBTITLE1 := Eclipse 0.4
build/NyxDS-Eclipse.nds: build/NyxDS-Eclipse.elf
build/NyxDS-Eclipse.elf: OFILES := $(ECLIPSE)
build/NyxDS-Eclipse.elf: $(ECLIPSE)
$(OBJECTS): Makefile | build
build:
	mkdir -p build
vpath library.cpp ../../core
build/%.o: %.cpp
	$(CXX) $(_EXTRADEFS) $(CXXFLAGS) -MMD -MP -c $< -o $@
clean:
	rm -f build/NyxDS.nds build/NyxDS.elf build/NyxDS.map NyxDS.lst $(OBJECTS) $(OBJECTS:.o=.d)
	rm -f build/NyxDS-Eclipse.nds build/NyxDS-Eclipse.elf build/NyxDS-Eclipse.map NyxDS-Eclipse.lst
-include $(OBJECTS:.o=.d)
