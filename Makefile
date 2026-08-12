# ============================================================================
# Makefile for chess_dylib
# Builds a dynamic library (.dylib) for macOS/iOS and a test client.
# ============================================================================

CC       = clang
CFLAGS   = -Wall -Wextra -O2 -fPIC -fvisibility=hidden
LDFLAGS  = -dynamiclib

LIB_NAME    = libchess
LIB_EXT     = .dylib
LIB_FILE    = $(LIB_NAME)$(LIB_EXT)

TEST_BIN    = test_chess

SRC_LIB     = chess_dylib.c
SRC_TEST    = main.c
HEADER      = chess_dylib.h

all: $(LIB_FILE) $(TEST_BIN)
	@echo ""
	@echo "Build complete: $(LIB_FILE) and $(TEST_BIN)"
	@echo "Run test: ./$(TEST_BIN)"
	@echo "Inject (macOS): DYLD_INSERT_LIBRARIES=./$(LIB_FILE) ./some_program"

$(LIB_FILE): $(SRC_LIB) $(HEADER)
	$(CC) $(CFLAGS) $(LDFLAGS) -DCHESS_BUILD -o $(LIB_FILE) $(SRC_LIB)
	@echo "[OK] Built $(LIB_FILE)"

$(TEST_BIN): $(SRC_TEST) $(HEADER)
	$(CC) $(CFLAGS) -o $(TEST_BIN) $(SRC_TEST) -ldl
	@echo "[OK] Built $(TEST_BIN)"

lib: $(LIB_FILE)

test: $(LIB_FILE) $(TEST_BIN)
	@echo ""
	@echo "=== Running test client ==="
	@./$(TEST_BIN)

clean:
	rm -f $(LIB_FILE) $(TEST_BIN) *.o *.dylib *.so
	@echo "[OK] Cleaned build artifacts"

.PHONY: all lib test clean