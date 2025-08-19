CC = g++
all: neuro
ifeq ($(MODE),debug)
    FLAGS = -g -Wall -fsanitize=address
else ifeq ($(MODE),release)
    FLAGS = -g -O3 -march=native -ffast-math -lm
else
   ifneq ($(MAKECMDGOALS),clean)
        $(error Укажи MODE=debug или MODE=release)
    endif
endif
main.o: main.cpp
	$(CC) $(FLAGS) -c main.cpp -o main.o
neuro_func.o: neuro_func.cpp
	$(CC) $(FLAGS) -c neuro_func.cpp -o neuro_func.o
idx_read.o: idx_read.cpp
	$(CC) $(FLAGS) -c idx_read.cpp -o idx_read.o
neuro: idx_read.o main.o neuro_func.o
	$(CC) $(FLAGS) idx_read.o neuro_func.o main.o -o neuro
.PHONY: clean all
clean:
	rm -f idx_read.o neuro_func.o main.o neuro

