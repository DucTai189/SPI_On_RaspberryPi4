CC = gcc
CFLAGS = -Wall -g
LIBS = -lgpiod

SRCS = main.c Dev_SPI.c
OBJS = $(SRCS:.c=.o)
TARGET = SPI_W25

ifdef DEBUG
    CFLAGS += -g -DDEBUG
else
    CFLAGS += -O2
endif

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS)	-o $@ $^ $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS)	-c	$<

clean:
	rm	-f $(OBJS) $(TARGET)
.PHONY: all clean