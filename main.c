/**
 * main.c - Test client for chess_dylib
 * Loads the .dylib at runtime using dlopen/dlsym/dlclose.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

typedef void (*hello_dylib_fn)(void);
typedef int32_t (*add_numbers_fn)(int32_t, int32_t);
typedef int32_t (*chess_init_board_fn)(void *board);
typedef void (*chess_print_board_fn)(const void *board);
typedef uint8_t (*chess_get_piece_fn)(const void *board, int32_t, int32_t);
typedef int32_t (*chess_evaluate_material_fn)(const void *board);
typedef int32_t (*chess_is_square_attacked_fn)(const void *board, int32_t, int32_t, int32_t);
typedef int32_t (*chess_find_best_capture_fn)(const void *board, int32_t, void *move);
typedef const char *(*library_version_fn)(void);

typedef struct {
    unsigned char board[8][8];
} TestBoard;

typedef struct {
    int32_t from_row;
    int32_t from_col;
    int32_t to_row;
    int32_t to_col;
} TestMove;

int main(int argc, char *argv[])
{
    const char *lib_path = (argc > 1) ? argv[1] : "./libchess.dylib";

    printf("=== Chess Dylib Test Client ===\n");
    printf("Loading library: %s\n\n", lib_path);

    void *handle = dlopen(lib_path, RTLD_NOW | RTLD_LOCAL);
    if (handle == NULL) {
        fprintf(stderr, "ERROR: Failed to load library: %s\n", dlerror());
        return EXIT_FAILURE;
    }

    printf("[OK] Library loaded successfully.\n\n");
    dlerror();

    hello_dylib_fn hello_dylib = (hello_dylib_fn)dlsym(handle, "hello_dylib");
    add_numbers_fn add_numbers = (add_numbers_fn)dlsym(handle, "add_numbers");
    chess_init_board_fn chess_init_board = (chess_init_board_fn)dlsym(handle, "chess_init_board");
    chess_print_board_fn chess_print_board = (chess_print_board_fn)dlsym(handle, "chess_print_board");
    chess_get_piece_fn chess_get_piece = (chess_get_piece_fn)dlsym(handle, "chess_get_piece");
    chess_evaluate_material_fn chess_evaluate_material = (chess_evaluate_material_fn)dlsym(handle, "chess_evaluate_material");
    chess_is_square_attacked_fn chess_is_square_attacked = (chess_is_square_attacked_fn)dlsym(handle, "chess_is_square_attacked");
    chess_find_best_capture_fn chess_find_best_capture = (chess_find_best_capture_fn)dlsym(handle, "chess_find_best_capture");
    library_version_fn library_version = (library_version_fn)dlsym(handle, "library_version");

    const char *error = dlerror();
    if (error != NULL) {
        fprintf(stderr, "ERROR: Failed to resolve symbols: %s\n", error);
        dlclose(handle);
        return EXIT_FAILURE;
    }
    printf("[OK] All symbols resolved.\n\n");

    printf("--- Basic Functions ---\n");
    hello_dylib();
    printf("add_numbers(5, 7) = %d\n", add_numbers(5, 7));
    printf("Library version: %s\n\n", library_version());

    printf("--- Chess Board ---\n");
    TestBoard board;
    if (chess_init_board(&board) != 1) {
        fprintf(stderr, "ERROR: chess_init_board failed.\n");
        dlclose(handle);
        return EXIT_FAILURE;
    }
    printf("Board initialized.\n\n");

    printf("--- Board Display ---\n");
    chess_print_board(&board);
    printf("\n");

    printf("--- Material Evaluation ---\n");
    int32_t material = chess_evaluate_material(&board);
    printf("Material balance (White - Black): %d\n", material);
    printf("(Expected 0 for the starting position)\n\n");

    printf("--- Attack Detection ---\n");
    int32_t attacked = chess_is_square_attacked(&board, 5, 5, 1);
    printf("Is f3 attacked by White? %s\n", attacked ? "YES" : "NO");
    printf("(Expected YES - knight on g1 attacks f3)\n\n");

    printf("--- Best Capture Search ---\n");
    TestMove move;
    int32_t found = chess_find_best_capture(&board, 1, &move);
    if (found) {
        printf("Best capture found: from (%d,%d) to (%d,%d)\n",
               move.from_row, move.from_col, move.to_row, move.to_col);
    } else {
        printf("No capture available in starting position (expected).\n");
    }

    printf("\n--- Capture Scenario ---\n");
    board.board[3][4] = 2 * 8 + 1;
    board.board[4][3] = 1 * 8 + 1;

    printf("Modified board (black pawn on e5, white pawn on d4):\n");
    chess_print_board(&board);
    printf("\n");

    found = chess_find_best_capture(&board, 1, &move);
    if (found) {
        printf("White's best capture: from (%d,%d) to (%d,%d)\n",
               move.from_row, move.from_col, move.to_row, move.to_col);
        printf("(Expected: white pawn d4 captures black pawn e5)\n");
    } else {
        printf("No capture found (unexpected).\n");
    }

    printf("\n--- Unloading Library ---\n");
    if (dlclose(handle) != 0) {
        fprintf(stderr, "ERROR: Failed to unload library: %s\n", dlerror());
        return EXIT_FAILURE;
    }
    printf("[OK] Library unloaded successfully.\n");

    printf("\n=== Test Complete ===\n");
    return EXIT_SUCCESS;
}