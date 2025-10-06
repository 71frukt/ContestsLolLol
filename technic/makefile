CC 		  = gcc
CFLAGS    = -Wall -Wextra -std=c99
SRC_DIR   = src
BUILD_DIR = build

DEBUG_ ?= 1

FLAGS =	-Wall -Wextra -Waggressive-loop-optimizations 												\
		-Wmissing-declarations -Wcast-align -Wcast-qual -Wchar-subscripts 							\
		-Wconversion -Wempty-body -Wfloat-equal 													\
		-Wformat-nonliteral -Wformat-security -Wformat-signedness -Wformat=2 -Winline -Wlogical-op 	\
		-Wopenmp-simd -Wpacked -Wpointer-arith -Winit-self 											\
		-Wredundant-decls -Wshadow -Wsign-conversion 												\
		-Wstrict-overflow=2 -Wsuggest-attribute=noreturn -Wsuggest-final-methods 					\
		-Wsuggest-final-types -Wswitch-default -Wswitch-enum -Wsync-nand 							\
		-Wundef -Wunreachable-code -Wunused -Wvariadic-macros 										\
		-Wno-missing-field-initializers -Wno-narrowing -Wno-varargs 								\
		-Wstack-protector -fcheck-new -fstack-protector -fstrict-overflow 							\
		-flto-odr-type-merging -fno-omit-frame-pointer -Wlarger-than=81920 -Wstack-usage=81920 -pie \
		-fPIE -Werror=vla 																			\

SANITIZER = -fsanitize=address,alignment,bool,bounds,enum,float-cast-overflow,float-divide-by-zero,$\
		integer-divide-by-zero,leak,nonnull-attribute,null,object-size,return,returns-nonnull-attribute,$\
		shift,signed-integer-overflow,undefined,unreachable,vla-bound,vptr

DEBUG_FLAGS   = -D _DEBUG  -ggdb -Og -g3 -D_FORTIFY_SOURCES=3 $(SANITIZER)
RELEASE_FLAGS = -DNDEBUG -O2

ifneq ($(DEBUG_),0)
FLAGS += $(DEBUG_FLAGS)
else
FLAGS += $(RELEASE_FLAGS)
endif

SRC_FILES   = $(wildcard $(SRC_DIR)/*.c)
EXECUTABLES = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%,$(SRC_FILES))

all: $(BUILD_DIR) $(EXECUTABLES)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf $(BUILD_DIR)

rebuild: clean all

.PHONY: all clean rebuild