# Perlu devkitARM, libctru, 3dstools; makerom dan bannertool untuk .cia
# Membuat ulang data: cd tools && QURAN_JSON=/lokasi/quran.json python3 build.py
ifeq ($(strip $(DEVKITARM)),)
$(error Atur DEVKITARM, mis. export DEVKITARM=/opt/devkitpro/devkitARM)
endif
CTRULIB ?= $(DEVKITPRO)/libctru
CC := $(DEVKITARM)/bin/arm-none-eabi-gcc
ARCH := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CFLAGS := -O2 -g -Wall -Wno-misleading-indentation -Wno-format-truncation -Wno-unused-function -mword-relocations -ffunction-sections $(ARCH) -D__3DS__ -I$(CTRULIB)/include $(EXTRA)
OBJ := $(addprefix build/,main.o app.o gambar.o)
all: Tilawah.3dsx Tilawah.cia
build/%.o: src/%.c $(wildcard src/*.h) ; @mkdir -p build; $(CC) $(CFLAGS) -c $< -o $@
build/Tilawah.elf: $(OBJ) ; $(CC) -specs=3dsx.specs -g $(ARCH) $^ -L$(CTRULIB)/lib -lctru -lm -o $@
build/icon.smdh: meta/icon.png ; bannertool makesmdh -s "Tilawah" -l "Tilawah: Al-Qur'an dan terjemahan Kemenag" -p "deavega" -i $< -o $@ -r regionfree
build/banner.bnr: meta/banner.png meta/hening.wav ; bannertool makebanner -i meta/banner.png -a meta/hening.wav -o $@
Tilawah.3dsx: build/Tilawah.elf build/icon.smdh romfs/quran.dat romfs/contoh.mur ; 3dsxtool $< $@ --smdh=build/icon.smdh --romfs=romfs
Tilawah.cia: build/Tilawah.elf build/icon.smdh build/banner.bnr meta/app.rsf romfs/quran.dat romfs/contoh.mur ; makerom -f cia -o $@ -elf $< -rsf meta/app.rsf -icon build/icon.smdh -banner build/banner.bnr -exefslogo -target t
clean: ; rm -rf build Tilawah.3dsx Tilawah.cia
.PHONY: all clean
