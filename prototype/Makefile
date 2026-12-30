CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -Werror -pedantic -O2
.PHONY: test clean
test: test_defense
	./test_defense
test_defense: defense.c defense.h test_defense.c
	$(CC) $(CFLAGS) defense.c test_defense.c -o $@
clean:
	rm -f test_defense
