# Simple build for C code
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Werror -pedantic -Iinclude
LDFLAGS = -lm

SRC = \
  src/shape.c \
  src/circle.c \
  src/rectangle.c \
  src/logger.c \
  src/string_builder.c \
  src/point.c \
  src/main.c

OBJ = $(SRC:.c=.o)

app: $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

run: app
	./app

clean:
	rm -f $(OBJ) app migration_log.txt

# Try to compile the *C sources* as C++ to see the issues your migration must fix.
# This target is expected to FAIL until your converter produces valid C++.
cxx-test:
	g++ -std=c++17 -Wall -Wextra -Werror -Iinclude $(SRC) -o app_cpp -lm