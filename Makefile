CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
CPPFLAGS = -Iimports

TARGET = executar-tests
SRC = executar-tests.c
HEADERS = imports/tests-msa.h imports/big-tests-msa.h imports/msa-sequencial.h
MSA_SRC ?= msa-sequencial.c

.PHONY: all test big-test check clean rebuild

all: $(TARGET)

$(TARGET): $(SRC) $(MSA_SRC) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) $(MSA_SRC) -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

big-test: $(TARGET)
	./$(TARGET) --big

check: $(SRC) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fsyntax-only $(SRC)

clean:
	rm -f $(TARGET)

rebuild:
	$(MAKE) clean
	$(MAKE) all
