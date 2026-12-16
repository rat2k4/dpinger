#CC=gcc
#WARNINGS=-Wall -Wextra -Wformat=2 -Wno-unused-result

CC=clang
WARNINGS=-Weverything -Wno-padded -Wno-disabled-macro-expansion -Wno-reserved-id-macro

CFLAGS=${WARNINGS} -pthread -g -O2

all: dpinger

dpinger: dpinger.c recovery.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ dpinger.c $(LDLIBS)

.PHONY: test
test:
	$(CC) $(CFLAGS) -o test_recovery test_recovery.c
	./test_recovery
