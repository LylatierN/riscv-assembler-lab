CC=gcc
CFLAGS=-Wall -Wextra -std=c11 -Isrc
COMMON_SRC=src/assembler.c src/parser.c src/registers.c src/instr_table.c src/symbols.c src/encode.c
TEST_BIN_DIR=tests/bin
TESTS=$(TEST_BIN_DIR)/test_registers $(TEST_BIN_DIR)/test_parser \
      $(TEST_BIN_DIR)/test_instr_table $(TEST_BIN_DIR)/test_symbols \
      $(TEST_BIN_DIR)/test_encode $(TEST_BIN_DIR)/test_assembler

.PHONY: all assembler tests run-tests example-dumps clean

all: assembler tests

assembler: src/main.c $(COMMON_SRC)
	$(CC) $(CFLAGS) src/main.c $(COMMON_SRC) -o assembler

$(TEST_BIN_DIR):
	mkdir -p $(TEST_BIN_DIR)

$(TEST_BIN_DIR)/test_registers: tests/test_registers.c src/registers.c src/registers.h | $(TEST_BIN_DIR)
	$(CC) $(CFLAGS) tests/test_registers.c src/registers.c -o $@

$(TEST_BIN_DIR)/test_parser: tests/test_parser.c src/parser.c src/parser.h | $(TEST_BIN_DIR)
	$(CC) $(CFLAGS) tests/test_parser.c src/parser.c -o $@

$(TEST_BIN_DIR)/test_instr_table: tests/test_instr_table.c src/instr_table.c src/instr_table.h | $(TEST_BIN_DIR)
	$(CC) $(CFLAGS) tests/test_instr_table.c src/instr_table.c -o $@

$(TEST_BIN_DIR)/test_symbols: tests/test_symbols.c src/symbols.c src/symbols.h | $(TEST_BIN_DIR)
	$(CC) $(CFLAGS) tests/test_symbols.c src/symbols.c -o $@

$(TEST_BIN_DIR)/test_encode: tests/test_encode.c src/encode.c src/encode.h | $(TEST_BIN_DIR)
	$(CC) $(CFLAGS) tests/test_encode.c src/encode.c -o $@

$(TEST_BIN_DIR)/test_assembler: tests/test_assembler.c $(COMMON_SRC) \
                                 src/assembler.h src/parser.h src/registers.h \
                                 src/instr_table.h src/symbols.h src/encode.h | $(TEST_BIN_DIR)
	$(CC) $(CFLAGS) tests/test_assembler.c $(COMMON_SRC) -o $@

tests: $(TESTS)

run-tests: tests
	./$(TEST_BIN_DIR)/test_registers
	./$(TEST_BIN_DIR)/test_parser
	./$(TEST_BIN_DIR)/test_instr_table
	./$(TEST_BIN_DIR)/test_symbols
	./$(TEST_BIN_DIR)/test_encode
	./$(TEST_BIN_DIR)/test_assembler

example-dumps: assembler
	./assembler examples/test_case_1.s examples/test_case_1.hex
	./assembler examples/test_case_2.s examples/test_case_2.hex
	./assembler examples/test_case_3.s examples/test_case_3.hex

clean:
	rm -f assembler
	rm -rf $(TEST_BIN_DIR)
	rm -f examples/*.hex
	rm -f tests/tmp_test_assembler_input.s tests/tmp_test_assembler_output.hex
