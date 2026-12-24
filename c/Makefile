CC ?= gcc
CFLAGS ?= -O3 -Wall -Wextra

aes256: aes256.c
	$(CC) $(CFLAGS) -o $@ $< -lcrypto

clean:
	rm -f aes256

.PHONY: clean
