# Host regression for the published iGame corrections.
# Run from WSL or another Unix host: make -C tests/host run
CC = gcc
CFLAGS = -std=c99 -Wall -Wno-unused-parameter \
	-Wno-implicit-function-declaration -Wno-int-conversion \
	-Wno-incompatible-pointer-types -Wno-pointer-sign \
	-Iinclude -I../../src -include include/host-prefix.h \
	-fsanitize=address,undefined -fno-omit-frame-pointer -g \
	-DIGAME_HOST_TEST
LDFLAGS = -fsanitize=address,undefined

SRC = ../../src/strfuncs.c ../../src/fsfuncs.c ../../src/funcs.c
HOST = check.c stubs.c undefs.c

.PHONY: run before clean

run: igame-host
	./igame-host

igame-host: $(SRC) $(HOST) include/host-prefix.h include/iGame_strings.h
	$(CC) $(CFLAGS) -o $@ $(HOST) $(SRC) $(LDFLAGS)

before: igame-before
	./igame-before; test $$? -ne 0

igame-before: before.c ../../src/strfuncs.c stubs.c
	$(CC) $(CFLAGS) -o $@ before.c ../../src/strfuncs.c stubs.c $(LDFLAGS)

clean:
	rm -f igame-host igame-before *.o
