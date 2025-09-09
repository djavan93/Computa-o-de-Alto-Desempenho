CC = gcc
CFLAGS = -fopenmp
TARGET = simulate
SRC = C/main.c C/simulation.c
HDR = C/simulation.h
LIBS = -lm

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC) $(HDR)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
	rm -rf C/output
