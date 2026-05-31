CC      = gcc
CFLAGS  = -O3 -march=native -mfma -Wall -Wextra
LDFLAGS = -lm

TARGET  = gauss
SRCS    = ge_ref.c ge_opt.c main.c

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS) common.h
	$(CC) $(CFLAGS) -o $@ $(SRCS) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

asm: $(SRCS)
	$(CC) $(CFLAGS) -S ge_opt.c -o ge_opt.s

clean:
	rm -f $(TARGET) ge_opt.s
