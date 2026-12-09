# -*- Makefile -*-
 
.PHONY : clean
CC = gcc
CFLAGS = -Wno-unused-parameter   \
         -Wall -Werror           \
         -fsanitize=address,leak \
         -fno-omit-frame-pointer \
         -g                      \

OBJS = out/main.o out/linked_list.o
TARGET = test

out/$(TARGET): $(OBJS) | out
	$(CC) $(CFLAGS) $(OBJS) -o $@

out/linked_list.o: src/linked_list.c | out
	$(CC) $(CFLAGS) -c $< -o $@

out/main.o: src/main.c | out
	$(CC) $(CFLAGS) -c $< -o $@

out:
	@mkdir -p out

clean:
	@rm -rf out

