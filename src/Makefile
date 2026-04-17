UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Linux)
    CFLAGS += -D__linux__ -Wall -Werror -Wextra -std=c11 -g
    TEST_LIBS = -lcheck -lm -lpthread -lrt
    OPEN_CMD = xdg-open
endif
ifeq ($(UNAME_S),Darwin)
    CFLAGS += -D__APPLE__ -Wall -Werror -Wextra -std=c11 -g
    TEST_LIBS = -lcheck -lm -lpthread
    OPEN_CMD = open
endif

CC = gcc
GCOV = gcov
LCOV = lcov
GENHTML = genhtml

GCOV_FLAGS = -fprofile-arcs -ftest-coverage

LIB_SRCS = s21_matrix.c
LIB_OBJ = $(LIB_SRCS:.c=.o)
LIB_OBJ_GCOV = $(LIB_SRCS:.c=.gcov.o)

TEST_SRC = test.c
TEST_OBJ = $(TEST_SRC:.c=.o)
TEST_OBJ_GCOV = $(TEST_SRC:.c=.gcov.o)

LIB_NAME = s21_matrix.a
LIB_NAME_GCOV = s21_matrix_cov.a
TEST_NAME = test
TEST_NAME_GCOV = test_gcov

.PHONY: all clean test leaks valgrind gcov_report clangn clangi rebuild

all: s21_matrix.a

# main: s21_matrix.o
# 	$(CC) s21_matrix.o -o main

# s21_matrix.o: s21_matrix.c
# 	$(CC) $(WWW) -c s21_matrix.c

$(LIB_NAME): $(LIB_OBJ)
	ar rcs $@ $^
	ranlib $@

$(LIB_NAME_GCOV): $(LIB_OBJ_GCOV)
	ar rcs $@ $^
	ranlib $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.gcov.o: %.c
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $< -o $@

test: test.c $(LIB_NAME)
	$(CC) $(CFLAGS) $^ -o $(TEST_NAME) $(TEST_LIBS)
	./$(TEST_NAME)

gcov_report: $(TEST_NAME_GCOV)
	./$(TEST_NAME_GCOV) # Запускаем тесты, чтобы собрать raw coverage данные
	$(LCOV) --capture --directory . --output-file coverage.info --rc lcov_branch_coverage=1
	$(LCOV) --remove coverage.info "*/test.c" -o coverage.info # Чистим отчет от самого test.c
	$(GENHTML) coverage.info --output-directory gcov_report --branch-coverage
	$(OPEN_CMD) gcov_report/index.html

$(TEST_NAME_GCOV): $(TEST_OBJ_GCOV) $(LIB_NAME_GCOV)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $^ -o $@ $(TEST_LIBS) $(GCOV_FLAGS)

leaks:
	leaks -atExit -- ./test

valgrind: test
	valgrind --trace-children=yes --track-origins=yes --tool=memcheck --leak-check=full --show-leak-kinds=definite,possible --errors-for-leak-kinds=definite,possible --log-file="./report.log" ./test

cpp:
	cppcheck --enable=all --suppress=missingIncludeSystem s21_matrix.c test.c

clean:
	rm -rf *.o *.a *.gcno *.gcda coverage.info
	rm -rf $(TEST_NAME) $(TEST_NAME_GCOV)
	rm -rf gcov_report

rebuild: clean all

styleCheck:
	@cp ../materials/linters/.clang-format .
	clang-format -n *.h *.c
	@rm .clang-format

styleDo:
	@cp ../materials/linters/.clang-format .
	clang-format -i *.h *.c
	@rm .clang-format

clangn:
	clang-format -style=Google -n s21_matrix.c s21_matrix.h test.c

clangi:
	clang-format -style=Google -i s21_matrix.c s21_matrix.h test.c
