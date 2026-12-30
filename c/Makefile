CC ?= cc
CFLAGS ?= -O3 -std=c99 -Wall -Wextra
PARTS = pace.h net.h tables.h base.inc front.inc search.inc rx.inc call.inc pause.inc
all: pace libpace.a
pace.o: pace.c $(PARTS)
	$(CC) $(CFLAGS) -fPIC -c pace.c -o $@
net.o: net.c net.h
	$(CC) $(CFLAGS) -fPIC -c net.c -o $@
libpace.a: pace.o net.o
	rm -f $@
	$(AR) rcs $@ pace.o net.o
pace: main.c pace.h libpace.a
	$(CC) $(CFLAGS) main.c libpace.a -lm -o $@
check: pace
	./pace tx -w ../weights/pace.bin -c W1AW ../example/speech.wav check_air.wav
	./pace rx -w ../weights/pace.bin check_air.wav check_out.wav | tee check.txt
	grep -q "heard W1AW" check.txt && echo "check passed"
	rm -f check_air.wav check_out.wav check.txt
clean:
	rm -f *.o libpace.a pace check_air.wav check_out.wav check.txt
.PHONY: all check clean
