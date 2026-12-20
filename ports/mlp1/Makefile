# Joe's Calibrage MLP1/RGDSPlus cross-build. Runs inside the xylem-toolchain container.
TC       := $(or $(TOOLCHAIN_DIR),/opt/xylem-toolchain)
CC       := $(TC)/bin/aarch64-buildroot-linux-gnu-gcc
SYSROOT  := $(TC)/aarch64-buildroot-linux-gnu/sysroot
PLATFORM ?= mlp1
APP      ?= /workspace/joes-calibrage
CATA     ?= /workspace/Catastrophe
# Catastrophe's stylesheet loader needs cJSON (bundled in Catastrophe, else Jawaka sibling).
CJSON    ?= $(if $(wildcard $(CATA)/include/cjson/cJSON.c),$(CATA)/include/cjson,/workspace/Jawaka/third_party/cjson)
ifeq ($(PLATFORM),rgdsplus)
OUT      := $(APP)/build/rgdsplus/bin/joes-calibrage
PLATFORM_DEFINE := -DPLATFORM_RGDSPLUS
else
OUT      := $(APP)/ports/mlp1/pak/bin/joes-calibrage
PLATFORM_DEFINE := -DPLATFORM_MLP1
endif
SRC      := $(wildcard $(APP)/src/*.c)
MLP1_BUILD_PROFILE ?= release
MLP1_FLAGS_MK ?= $(firstword $(wildcard $(or $(TOOLCHAIN_DIR),/opt/xylem-toolchain)/umrk/mlp1-build-flags.mk /workspace/xylem-toolchain/flags/umrk-build-flags.mk ../xylem-toolchain/flags/umrk-build-flags.mk))
ifneq ($(MLP1_FLAGS_MK),)
include $(MLP1_FLAGS_MK)
else
UMRK_MLP1_PROFILE_CFLAGS ?= -O2 -mcpu=cortex-a55 -mtune=cortex-a55 -ffunction-sections -fdata-sections -DNDEBUG
UMRK_MLP1_PROFILE_LDFLAGS ?= -Wl,--gc-sections
endif

CFLAGS  := -std=gnu11 $(UMRK_MLP1_PROFILE_CFLAGS) -Wall -Wextra -Wno-unused-parameter $(PLATFORM_DEFINE) \
           -I$(APP)/src -I$(CATA)/include -I$(CJSON) \
           -I$(SYSROOT)/usr/include -I$(SYSROOT)/usr/include/SDL2
LDFLAGS := $(UMRK_MLP1_PROFILE_LDFLAGS) -L$(SYSROOT)/usr/lib -lSDL2 -lSDL2_ttf -lSDL2_image -lGLESv2 -lEGL -lm -lpthread

.PHONY: all clean
all:
	mkdir -p $(dir $(OUT))
	$(CC) $(CFLAGS) -o $(OUT) $(SRC) $(CJSON)/cJSON.c $(LDFLAGS)
clean:
	rm -f $(OUT)
