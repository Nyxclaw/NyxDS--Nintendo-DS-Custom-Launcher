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
COMMON := build/eclipse.o build/controls.o build/library.o build/search.o
ECLIPSE := build/eclipse_main.o $(COMMON)
ARCHIVE := build/archive_main.o build/storage.o build/keyboard.o build/catalog.o $(COMMON)
BRIDGE := build/bridge_main.o build/bridge.o $(filter-out build/archive_main.o,$(ARCHIVE))
OBJECTS := $(sort $(FOUNDATION) $(ECLIPSE) $(ARCHIVE) $(BRIDGE))
DEPSDIR := .

.PHONY: all clean foundation eclipse archive bridge
all: foundation eclipse archive bridge
bridge: build/NyxDS-Bridge.nds
build/NyxDS-Bridge.nds: GAME_SUBTITLE1 := Bridge 0.6
build/NyxDS-Bridge.nds: build/NyxDS-Bridge.elf
build/NyxDS-Bridge.elf: OFILES := $(BRIDGE)
build/NyxDS-Bridge.elf: LIBS := -lfat -lnds9
build/NyxDS-Bridge.elf: $(BRIDGE)
build/bridge_main.o: eclipse_main.cpp
	$(CXX) $(_EXTRADEFS) $(CXXFLAGS) -DNYX_ARCHIVE -DNYX_BRIDGE -MMD -MP -c $< -o $@
archive: build/NyxDS-Archive.nds
build/NyxDS-Archive.nds: GAME_SUBTITLE1 := Archive 0.5
build/NyxDS-Archive.nds: build/NyxDS-Archive.elf
build/NyxDS-Archive.elf: OFILES := $(ARCHIVE)
build/NyxDS-Archive.elf: LIBS := -lfat -lnds9
build/NyxDS-Archive.elf: $(ARCHIVE)
build/archive_main.o: eclipse_main.cpp
	$(CXX) $(_EXTRADEFS) $(CXXFLAGS) -DNYX_ARCHIVE -MMD -MP -c $< -o $@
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
vpath %.cpp ../../core
build/%.o: %.cpp
	$(CXX) $(_EXTRADEFS) $(CXXFLAGS) -MMD -MP -c $< -o $@
clean:
	rm -f build/NyxDS.nds build/NyxDS.elf build/NyxDS.map NyxDS.lst $(OBJECTS) $(OBJECTS:.o=.d)
	rm -f build/NyxDS-Eclipse.nds build/NyxDS-Eclipse.elf build/NyxDS-Eclipse.map NyxDS-Eclipse.lst
	rm -f build/NyxDS-Archive.nds build/NyxDS-Archive.elf build/NyxDS-Archive.map NyxDS-Archive.lst
	rm -f build/NyxDS-Bridge.nds build/NyxDS-Bridge.elf build/NyxDS-Bridge.map NyxDS-Bridge.lst
-include $(OBJECTS:.o=.d)
