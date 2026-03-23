CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -I include
MAIN = s21_cat.c
HEAD = head.h 
SRC = $(MAIN)
TARGET = s21_cat
PERMISSION = chmod +x main
CLANGFORMAT = clang-format

all: main permission run redact

main:
	$(CC) $(SRC) $(CFLAGS) -o $(TARGET) -lm

run:
	./$(TARGET) 

permission:
	chmod +x $(TARGET)

style:
	$(CLANGFORMAT) -n $(MAIN) $(HEAD)

redact:
	$(CLANGFORMAT) -i $(MAIN) $(HEAD) 

clean:
	rm -f $(TARGET)