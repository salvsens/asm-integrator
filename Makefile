CFLAGS ?= -O2 -g

CFLAGS += -std=gnu99

CFLAGS += -Wall -Werror -Wformat-security -Wignored-qualifiers -Winit-self \
	-Wswitch-default -Wpointer-arith -Wtype-limits -Wempty-body \
	-Wstrict-prototypes -Wold-style-declaration -Wold-style-definition \
	-Wmissing-parameter-type -Wmissing-field-initializers -Wnested-externs \
	-Wstack-usage=4096 -Wmissing-prototypes -Wfloat-equal -Wabsolute-value

CFLAGS += -fsanitize=undefined -fsanitize-undefined-trap-on-error

CC += -m32 -no-pie -fno-pie
ASM = nasm
NFLAGS = -f elf32

LDLIBS = -lm

OBJS = main.o integral.o root.o functions.o

.PHONY: all clean test

all: integral

integral: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

main.o: main.c functions.h root.h integral.h
	$(CC) $(CFLAGS) -c -o $@ $<

integral.o: integral.c integral.h functions.h
	$(CC) $(CFLAGS) -c -o $@ $<

root.o: root.c root.h functions.h
	$(CC) $(CFLAGS) -c -o $@ $<

functions.o: functions.asm
	$(ASM) $(NFLAGS) -o $@ $<

test: integral
	./integral --test-root      4:5:-2.0:0.0:0.0001:-1.0
	./integral --test-root      5:6:0.0:2.0:0.0001:1.0
	./integral --test-root      4:6:1.0:2.0:0.0001:1.73205
	./integral --test-integral  4:0.0:3.0:0.0001:3.0
	./integral --test-integral  5:0.0:2.0:0.0001:2.0
	./integral --test-integral  6:0.0:1.0:0.0001:1.0

clean:
	rm -f $(OBJS) integral
