#CC=clang
CFLAGS ?= -Wall -Wextra -pthread -g -O2

all: dpinger

dpinger: dpinger.c recovery.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ dpinger.c $(LDLIBS) -lm

.PHONY: test
test:
	$(CC) $(CFLAGS) -o test_recovery test_recovery.c -lm
	./test_recovery

.PHONY: clean
clean:
	rm -f dpinger test_recovery
