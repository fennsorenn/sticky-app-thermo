# app-thermo
#
#   make                    build the loadable app: build/thermo.app.elf
#   make install SLOT=4     write it to the Sticky (apps slot 4)
#   make APP_LANG=en        English UI (default: German)
#   make test               host-side unit tests of the core
#   make check-symbols      fail if the app needs symbols the host does not provide

APP     := thermo
SRCS    := src/main.c src/thermo_core.c
SDK_UI  := 1
SLOT    ?= 4
SDK_DIR ?= ../sdk
include $(SDK_DIR)/mk/app.mk

HOSTCC := cc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined -g

test: build/test_thermo_core
	./build/test_thermo_core

build/test_thermo_core: test/test_thermo_core.c src/thermo_core.c src/thermo_core.h
	@mkdir -p build
	$(HOSTCC) -Isrc -o $@ test/test_thermo_core.c src/thermo_core.c

.PHONY: test
