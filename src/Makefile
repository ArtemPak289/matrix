# ------------------------- Переменные ------------------------------

CC = gcc

CFLAGS = -Wall -Wextra -pedantic -std=c11
CHECK_CFLAGS = -Wall -Wextra -pedantic -std=c11 -Wno-gnu-zero-variadic-macro-arguments

CODE_DIR = .
TEST_DIR = .
CODE_SRC = $(wildcard $(CODE_DIR)/s21_matrix.c)
TEST_SRC = $(wildcard $(TEST_DIR)/s21_matrix_tests.c)

CODE_OBJ_DIR = ./obj
CODE_OBJ = $(CODE_OBJ_DIR)/s21_matrix.o

LIB = s21_matrix.a

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Linux)
	TEST_FLAGS = -lcheck -lm -lpthread -lrt -lsubunit
else
	TEST_FLAGS = -lcheck -lm -lpthread
endif

# --------------------------- Основные таргеты -----------------------

all: clean $(LIB)

$(LIB): $(CODE_OBJ)
	ar -rcs $@ $^

$(CODE_OBJ_DIR)/%.o: $(CODE_DIR)/%.c
	mkdir -p $(CODE_OBJ_DIR)
	$(CC) -c $< -o $@ $(CFLAGS)

test: $(LIB)
	$(CC) $(CODE_SRC) $(TEST_SRC) -o test_runner $(CHECK_CFLAGS) $(TEST_FLAGS)
	./test_runner

gcov_report: clean $(LIB)
	$(CC) $(CODE_SRC) $(TEST_SRC) -o test_runner $(CFLAGS) --coverage $(TEST_FLAGS)
	./test_runner
	lcov -t "reportik" -o coverage.info -c -d .
	genhtml -o gcov_report coverage.info

clean:
	rm -rf $(CODE_OBJ_DIR)
	rm -f $(LIB)
	rm -f test_runner
	rm -rf gcov_report
	rm -f *.gcda *.gcno coverage.info

# --------------------------- Проверка стиля --------------------------

check:
	clang-format -n $(CODE_DIR)/*.c $(TEST_DIR)/*.c

fix_style:
	clang-format -i $(CODE_DIR)/*.c $(TEST_DIR)/*.c

# --------------------------- Valgrind ---------------------------------

valgrind: test
	valgrind --tool=memcheck --leak-check=yes ./test_runner 2>&1 | grep "lost"

full_valgrind: test
	valgrind --tool=memcheck --leak-check=full ./test_runner

cppcheck:
	cppcheck $(CODE_SRC) $(TEST_SRC)
