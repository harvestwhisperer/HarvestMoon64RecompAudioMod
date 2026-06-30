BUILD_DIR := build

RECOMPMODTOOL ?= RecompModTool
NATIVE_DIR := native
NATIVE_LIBS := music_loader.dll music_loader.so music_loader.dylib

HOSTCC ?= clang

ifeq ($(OS),Windows_NT)
    CC      := clang
    LD      := ld.lld
else ifneq ($(shell uname),Darwin)
    CC      := clang
    LD      := ld.lld
else
    CC      ?= clang
    LD      ?= ld.lld
endif

TARGET  := $(BUILD_DIR)/mod.elf

LDSCRIPT := mod.ld
ARCHFLAGS := -target mips -mips2 -mabi=32 -O2 -G0 -mno-abicalls -mno-odd-spreg -mno-check-zero-division \
             -fomit-frame-pointer -ffast-math -fno-unsafe-math-optimizations -fno-builtin-memset
WARNFLAGS := -Wall -Wextra -Wno-incompatible-library-redeclaration -Wno-unused-parameter -Wno-unknown-pragmas -Wno-unused-variable \
             -Wno-missing-braces -Wno-unsupported-floating-point-opt -Werror=section
CFLAGS   := $(ARCHFLAGS) $(WARNFLAGS) -D_LANGUAGE_C -nostdinc -ffunction-sections
CPPFLAGS := -DMIPS -DF3DEX_GBI_2 -DF3DEX_GBI_PL -DGBI_DOWHILE -I src -I include -I include/dummy_headers \
            -I hm64-decomp/include -I hm64-decomp -I hm64-decomp/src -I hm64-decomp/lib -I hm64-decomp/lib/nusys-1/include -I hm64-decomp/lib/libmus/include/PR -I hm64-decomp/lib/libultra/include/PR -I hm64-decomp/lib/libultra/include -I hm64-decomp/extracted/n64-us -idirafter include/libc -idirafter hm64-decomp/include/libc
LDFLAGS  := -nostdlib -T $(LDSCRIPT) -Map $(BUILD_DIR)/mod.map --unresolved-symbols=ignore-all --emit-relocs -e 0 --no-nmagic -gc-sections

rwildcard = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))
getdirs = $(sort $(dir $(1)))

C_SRCS := $(call rwildcard,src,*.c)
C_OBJS := $(addprefix $(BUILD_DIR)/, $(C_SRCS:.c=.o))
C_DEPS := $(addprefix $(BUILD_DIR)/, $(C_SRCS:.c=.d))

ALL_OBJS := $(C_OBJS)
ALL_DEPS := $(C_DEPS)
BUILD_DIRS := $(call getdirs,$(ALL_OBJS))

all: $(TARGET)

$(TARGET): $(ALL_OBJS) $(LDSCRIPT) | $(BUILD_DIR)
	$(LD) $(ALL_OBJS) $(LDFLAGS) -o $@

$(BUILD_DIR) $(BUILD_DIRS):
ifeq ($(OS),Windows_NT)
	if not exist "$(subst /,\,$@)" mkdir "$(subst /,\,$@)"
else
	mkdir -p $@
endif

$(C_OBJS): $(BUILD_DIR)/%.o : %.c | $(BUILD_DIRS)
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -MMD -MF $(@:.o=.d) -c -o $@

clean:
ifeq ($(OS),Windows_NT)
	if exist $(BUILD_DIR) rmdir /S /Q $(BUILD_DIR)
else
	rm -rf $(BUILD_DIR)
endif

native:
ifeq ($(OS),Windows_NT)
	$(HOSTCC) -shared -O2 -fvisibility=hidden -D_CRT_SECURE_NO_WARNINGS -o "$(NATIVE_DIR)/music_loader.dll" "$(NATIVE_DIR)/music_loader.c"
else ifeq ($(shell uname),Darwin)
	$(HOSTCC) -shared -fPIC -O2 -fvisibility=hidden -o "$(NATIVE_DIR)/music_loader.dylib" "$(NATIVE_DIR)/music_loader.c"
else
	$(HOSTCC) -shared -fPIC -O2 -fvisibility=hidden -o "$(NATIVE_DIR)/music_loader.so" "$(NATIVE_DIR)/music_loader.c"
endif

mod: native $(TARGET)
	$(RECOMPMODTOOL) mod.toml build
ifeq ($(OS),Windows_NT)
	@if exist "$(NATIVE_DIR)\music_loader.dll" copy /Y "$(NATIVE_DIR)\music_loader.dll" "$(BUILD_DIR)\" >nul
	@if exist "$(NATIVE_DIR)\music_loader.so" copy /Y "$(NATIVE_DIR)\music_loader.so" "$(BUILD_DIR)\" >nul
	@if exist "$(NATIVE_DIR)\music_loader.dylib" copy /Y "$(NATIVE_DIR)\music_loader.dylib" "$(BUILD_DIR)\" >nul
else
	@for f in $(NATIVE_LIBS); do if [ -f "$(NATIVE_DIR)/$$f" ]; then cp -f "$(NATIVE_DIR)/$$f" "$(BUILD_DIR)/"; fi; done
endif

-include $(ALL_DEPS)

.PHONY: clean all mod native

print-% : ; $(info $* is a $(flavor $*) variable set to [$($*)]) @true