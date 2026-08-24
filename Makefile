CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -pedantic
LDLIBS ?= -lm
SOURCES := $(wildcard *.c)
PROGRAMS := $(patsubst %.c,build/%,$(SOURCES))

.PHONY: all check list clean

all: $(PROGRAMS)

build/%: %.c
	@mkdir -p build
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

check: all
	@echo "Compiled $(words $(PROGRAMS)) standalone programs."

list:
	@printf '%s\n' $(PROGRAMS)

clean:
	@rm -rf build
