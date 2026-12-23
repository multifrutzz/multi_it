CC = gcc
CFLAGS = -std=c11 -Wall -Wextra

PR1 = pr1/program1 pr1/program2 pr1/program3
PR2 = pr2/program1 pr2/program2 pr2/program3
PR3_LIBS = pr3/libarray.so pr3/libmatrix.so

.PHONY: all pr1 pr2 pr3 clean

all: pr1 pr2 pr3

pr1: $(PR1)
pr2: $(PR2)
pr3: pr3/pr3

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

pr1/program1 pr2/program1 pr2/program2: %: %.o
	$(CC) $< -o $@

pr1/program2 pr1/program3: %: %.o pr1/libarraywork.a
	$(CC) $^ -o $@ -lm

pr1/libarraywork.a: pr1/array_io.o pr1/array_process.o
	$(AR) crs $@ $^

pr1/program2.o pr1/program3.o: pr1/array_io.h pr1/array_process.h
pr1/array_io.o: pr1/array_io.h
pr1/array_process.o: pr1/array_process.h

pr2/program3: pr2/program3.o pr2/libtextio.a
	$(CC) $^ -o $@

pr2/libtextio.a: pr2/text_io.o
	$(AR) crs $@ $^

pr2/program3.o pr2/text_io.o: pr2/text_io.h

pr3/array.o pr3/matrix.o: pr3/%.o: pr3/%.c
	$(CC) $(CFLAGS) -fPIC -c $< -o $@

$(PR3_LIBS): pr3/lib%.so: pr3/%.o
	$(CC) -shared $< -o $@

pr3/pr3: pr3/main.o | $(PR3_LIBS)
	$(CC) $< -o $@ -ldl

clean:
	$(RM) $(PR1) $(PR2) pr3/pr3 $(PR3_LIBS)
	$(RM) $(PR1:=.o) $(PR2:=.o) pr1/array_io.o pr1/array_process.o
	$(RM) pr2/text_io.o pr3/main.o pr3/array.o pr3/matrix.o
	$(RM) pr1/libarraywork.a pr2/libtextio.a