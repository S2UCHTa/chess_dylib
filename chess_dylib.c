/**
 * chess_dylib.c
 * 
 * Implementation of the Chess dynamic library for macOS/iOS.
 * 
 * This file contains:
 *   - Full implementation of all exported chess functions
 *   - Library constructor: runs automatically when the .dylib is loaded
 *   - Library destructor: runs automatically when the .dylib is unloaded
 * 
 * Compile: clang -dynamiclib -o libchess.dylib chess_dylib.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chess_dylib.h"

/* ============================================================================
 * Library Lifecycle Hooks
 * ==========================================================================*/

/**
 * Constructor function.
 * 
 * Marked with __attribute__((constructor)) so it runs automatically
 * when the dynamic library is loaded into memory (via dlopen, DYLD_INSERT_LIBRARIES,
 * or normal linking at program startup).
 * 
 * On macOS/iOS, "constructor" is the standard way to hook library load events.
 */
__attribute__((constructor))
static void chess_dylib_constructor(void)
{
    /* Flush stdout to ensure ordering with any existing output */
    fflush(stdout);
    fprintf(stderr, "[chess_dylib] Library loaded (constructor fired).\n");
    fflush(stderr);
}

/**
 * Destructor function.
 * 
 * Marked with __attribute__((destructor)) so it runs automatically
 * when the dynamic library is unloaded from memory.
 */
__attribute__((destructor))
static void chess_dylib_destructor(void)
{
    fflush(stdout);
    fprintf(stderr, "[chess_dylib] Library unloaded (destructor fired).\n");
    fflush(stderr);
}

/* ============================================================================
 * Basic Exported Functions (Demonstration)
 * ==========================================================================*/

CHESS_API void hello_dylib(void)
{
    printf("Hello from chess_dylib (dynamic library)!\n");
}

CHESS_API int32 add_numbers(int32 a, int32 b)
{
    return a + b;
}

CHESS_API const char * library_version(void)
{
    return "1.0.0";
}

/* ============================================================================
 * Internal Helper Functions
 * ==========================================================================*/

/**
 * is_valid_coordinates()
 * -----------------------
 * Validate that row/col are within the 8x8 board.
 */
static int is_valid_coordinates(int32 row, int32 col)
{
    return (row >= 0 && row < 8 && col >= 0 && col < 8);
}

/**
 * make_piece_value()
 * -------------------
 * Encode a piece as (color * 8 + type).
 */
static uint8 make_piece_value(ChessColor color, ChessPieceType type)
{
    return (uint8)((int)color * 8 + (int)type);
}

/**
 * is_valid_chess_color()
 * -----------------------
 * Check that a color is a real chess color (not COLOR_NONE).
 */
static int is_valid_chess_color(ChessColor color)
{
    return (color == COLOR_WHITE || color == COLOR_BLACK);
}

/* ============================================================================
 * Chess Board Management
 * ==========================================================================*/

CHESS_API int32 chess_init_board(ChessBoard *board)
{
    if (board == NULL) {
        return FALSE;
    }

    /* Clear the entire board first */
    memset(board->board, 0, sizeof(board->board));

    /* Place black pieces (row 0 = rank 8) */
    board->board[0][0] = make_piece_value(COLOR_BLACK, PIECE_ROOK);
    board->board[0][1] = make_piece_value(COLOR_BLACK, PIECE_KNIGHT);
    board->board[0][2] = make_piece_value(COLOR_BLACK, PIECE_BISHOP);
    board->board[0][3] = make_piece_value(COLOR_BLACK, PIECE_QUEEN);
    board->board[0][4] = make_piece_value(COLOR_BLACK, PIECE_KING);
    board->board[0][5] = make_piece_value(COLOR_BLACK, PIECE_BISHOP);
    board->board[0][6] = make_piece_value(COLOR_BLACK, PIECE_KNIGHT);
    board->board[0][7] = make_piece_value(COLOR_BLACK, PIECE_ROOK);

    /* Black pawns (row 1 = rank 7) */
    for (int col = 0; col < 8; col++) {
        board->board[1][col] = make_piece_value(COLOR_BLACK, PIECE_PAWN);
    }

    /* White pawns (row 6 = rank 2) */
    for (int col = 0; col < 8; col++) {
        board->board[6][col] = make_piece_value(COLOR_WHITE, PIECE_PAWN);
    }

    /* Place white pieces (row 7 = rank 1) */
    board->board[7][0] = make_piece_value(COLOR_WHITE, PIECE_ROOK);
    board->board[7][1] = make_piece_value(COLOR_WHITE, PIECE_KNIGHT);
    board->board[7][2] = make_piece_value(COLOR_WHITE, PIECE_BISHOP);
    board->board[7][3] = make_piece_value(COLOR_WHITE, PIECE_QUEEN);
    board->board[7][4] = make_piece_value(COLOR_WHITE, PIECE_KING);
    board->board[7][5] = make_piece_value(COLOR_WHITE, PIECE_BISHOP);
    board->board[7][6] = make_piece_value(COLOR_WHITE, PIECE_KNIGHT);
    board->board[7][7] = make_piece_value(COLOR_WHITE, PIECE_ROOK);

    return TRUE;
}

CHESS_API void chess_print_board(const ChessBoard *board)
{
    if (board == NULL) {
        printf("(null board)\n");
        return;
    }

    /* File labels */
    printf("    a  b  c  d  e  f  g  h\n");
    printf("  +------------------------+\n");

    for (int row = 0; row < 8; row++) {
        /* Rank label: row 0 => rank 8, row 7 => rank 1 */
        printf("%d |", 8 - row);

        for (int col = 0; col < 8; col++) {
            uint8 piece = board->board[row][col];
            if (piece == 0) {
                printf(" . ");
            } else {
                ChessColor color = chess_get_color_of_piece(piece);
                ChessPieceType type = chess_get_type_of_piece(piece);

                /* White pieces printed uppercase, black lower-case */
                char symbol = '?';
                switch (type) {
                    case PIECE_PAWN:   symbol = 'P'; break;
                    case PIECE_KNIGHT: symbol = 'N'; break;
                    case PIECE_BISHOP: symbol = 'B'; break;
                    case PIECE_ROOK:   symbol = 'R'; break;
                    case PIECE_QUEEN:  symbol = 'Q'; break;
                    case PIECE_KING:   symbol = 'K'; break;
                    default:           symbol = '?'; break;
                }

                if (color == COLOR_BLACK) {
                    symbol = (char)(symbol + 32);  /* to lower-case */
                }

                printf(" %c ", symbol);
            }
        }

        printf("| %d\n", 8 - row);
    }

    printf("  +------------------------+\n");
    printf("    a  b  c  d  e  f  g  h\n");
}

/* ============================================================================
 * Piece Access & Evaluation
 * ==========================================================================*/

CHESS_API uint8 chess_get_piece(const ChessBoard *board, int32 row, int32 col)
{
    if (board == NULL || !is_valid_coordinates(row, col)) {
        return 0;
    }
    return board->board[row][col];
}

CHESS_API ChessColor chess_get_color_of_piece(uint8 piece)
{
    if (piece == 0) {
        return COLOR_NONE;
    }
    int color = (int)(piece / 8);
    if (color == 1) {
        return COLOR_WHITE;
    } else if (color == 2) {
        return COLOR_BLACK;
    }
    return COLOR_NONE;
}

CHESS_API ChessPieceType chess_get_type_of_piece(uint8 piece)
{
    if (piece == 0) {
        return PIECE_NONE;
    }
    return (ChessPieceType)(piece % 8);
}

CHESS_API int32 chess_get_piece_value(ChessPieceType type)
{
    switch (type) {
        case PIECE_PAWN:   return 1;
        case PIECE_KNIGHT: return 3;
        case PIECE_BISHOP: return 3;
        case PIECE_ROOK:   return 5;
        case PIECE_QUEEN:  return 9;
        case PIECE_KING:   return 0;  /* King not counted in material eval */
        default:           return 0;
    }
}

CHESS_API int32 chess_evaluate_material(const ChessBoard *board)
{
    if (board == NULL) {
        return 0;
    }

    int32 white_material = 0;
    int32 black_material = 0;

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            uint8 piece = board->board[row][col];
            if (piece == 0) {
                continue;
            }

            ChessColor color = chess_get_color_of_piece(piece);
            ChessPieceType type = chess_get_type_of_piece(piece);
            int32 value = chess_get_piece_value(type);

            if (color == COLOR_WHITE) {
                white_material += value;
            } else if (color == COLOR_BLACK) {
                black_material += value;
            }
        }
    }

    /* Positive = White is ahead, negative = Black is ahead */
    return white_material - black_material;
}

/* ============================================================================
 * Attack Detection
 * ==========================================================================*/

/**
 * Internal helper: test sliding piece attacks along a direction.
 * Returns TRUE if an attacking sliding piece (rook, bishop, queen) is found
 * in the given direction before any other piece blocks it.
 */
static int attacked_along_direction(const ChessBoard *board,
                                    int32 row, int32 col,
                                    int dr, int dc,
                                    ChessColor by_color,
                                    int diagonal)
{
    int32 r = row + dr;
    int32 c = col + dc;

    while (is_valid_coordinates(r, c)) {
        uint8 piece = board->board[r][c];
        if (piece != 0) {
            ChessColor color = chess_get_color_of_piece(piece);
            ChessPieceType type = chess_get_type_of_piece(piece);

            if (color == by_color) {
                /* Check: rook or queen on straight lines, bishop/queen on diagonal */
                if (!diagonal) {
                    if (type == PIECE_ROOK || type == PIECE_QUEEN) {
                        return TRUE;
                    }
                } else {
                    if (type == PIECE_BISHOP || type == PIECE_QUEEN) {
                        return TRUE;
                    }
                }
            }
            /* Any piece, friendly or enemy, blocks further sliding */
            return FALSE;
        }

        r += dr;
        c += dc;
    }

    return FALSE;
}

CHESS_API int32 chess_is_square_attacked(const ChessBoard *board,
                                          int32 row, int32 col,
                                          ChessColor by_color)
{
    if (board == NULL || !is_valid_coordinates(row, col) ||
        !is_valid_chess_color(by_color)) {
        return FALSE;
    }

    /* --- Pawns --- */
    /* A white pawn attacks diagonally "up" (towards decreasing row).
       A black pawn attacks diagonally "down" (towards increasing row). */
    if (by_color == COLOR_WHITE) {
        /* White pawn on (row-1, col±1) attacks (row, col) */
        if (is_valid_coordinates(row - 1, col - 1)) {
            uint8 p = board->board[row - 1][col - 1];
            if (chess_get_color_of_piece(p) == COLOR_WHITE &&
                chess_get_type_of_piece(p) == PIECE_PAWN) {
                return TRUE;
            }
        }
        if (is_valid_coordinates(row - 1, col + 1)) {
            uint8 p = board->board[row - 1][col + 1];
            if (chess_get_color_of_piece(p) == COLOR_WHITE &&
                chess_get_type_of_piece(p) == PIECE_PAWN) {
                return TRUE;
            }
        }
    } else if (by_color == COLOR_BLACK) {
        /* Black pawn on (row+1, col±1) attacks (row, col) */
        if (is_valid_coordinates(row + 1, col - 1)) {
            uint8 p = board->board[row + 1][col - 1];
            if (chess_get_color_of_piece(p) == COLOR_BLACK &&
                chess_get_type_of_piece(p) == PIECE_PAWN) {
                return TRUE;
            }
        }
        if (is_valid_coordinates(row + 1, col + 1)) {
            uint8 p = board->board[row + 1][col + 1];
            if (chess_get_color_of_piece(p) == COLOR_BLACK &&
                chess_get_type_of_piece(p) == PIECE_PAWN) {
                return TRUE;
            }
        }
    }

    /* --- Knights --- */
    const int knight_dr[8] = { -2, -1, 1, 2,  2,  1, -1, -2 };
    const int knight_dc[8] = {  1,  2, 2, 1, -1, -2, -2, -1 };

    for (int i = 0; i < 8; i++) {
        int32 r = row + knight_dr[i];
        int32 c = col + knight_dc[i];
        if (is_valid_coordinates(r, c)) {
            uint8 p = board->board[r][c];
            if (chess_get_color_of_piece(p) == by_color &&
                chess_get_type_of_piece(p) == PIECE_KNIGHT) {
                return TRUE;
            }
        }
    }

    /* --- King (adjacent squares) --- */
    const int king_dr[8] = { -1, -1, -1, 0, 0,  1, 1, 1 };
    const int king_dc[8] = { -1,  0,  1, -1, 1, -1, 0, 1 };

    for (int i = 0; i < 8; i++) {
        int32 r = row + king_dr[i];
        int32 c = col + king_dc[i];
        if (is_valid_coordinates(r, c)) {
            uint8 p = board->board[r][c];
            if (chess_get_color_of_piece(p) == by_color &&
                chess_get_type_of_piece(p) == PIECE_KING) {
                return TRUE;
            }
        }
    }

    /* --- Sliding pieces: rooks & queens (straight lines) --- */
    const int straight_dr[4] = { -1, 1, 0, 0 };
    const int straight_dc[4] = {  0, 0, -1, 1 };

    for (int i = 0; i < 4; i++) {
        if (attacked_along_direction(board, row, col,
                                     straight_dr[i], straight_dc[i],
                                     by_color, 0 /* straight */)) {
            return TRUE;
        }
    }

    /* --- Sliding pieces: bishops & queens (diagonals) --- */
    const int diag_dr[4] = { -1, -1, 1, 1 };
    const int diag_dc[4] = { -1,  1, -1, 1 };

    for (int i = 0; i < 4; i++) {
        if (attacked_along_direction(board, row, col,
                                     diag_dr[i], diag_dc[i],
                                     by_color, 1 /* diagonal */)) {
            return TRUE;
        }
    }

    return FALSE;
}

/* ============================================================================
 * Move Generation (Greedy Capture Finder)
 * ==========================================================================*/

/**
 * Internal helper: test whether a piece of `side` at (row,col) can legally
 * capture an enemy piece at (to_row,to_col). This is a simplified legality check
 * that verifies movement is geometrically consistent with piece type.
 * 
 * NOTE: This is NOT a full legal move generator — it does not check for
 * castling, en passant, or own-king-in-check after the move. It is sufficient
 * for the greedy-capture demonstration.
 */
static int can_piece_reach(const ChessBoard *board,
                           int32 row, int32 col,
                           int32 to_row, int32 to_col,
                           ChessColor side)
{
    uint8 piece = board->board[row][col];
    ChessPieceType type = chess_get_type_of_piece(piece);

    int dr = to_row - row;
    int dc = to_col - col;
    int adr = dr < 0 ? -dr : dr;
    int adc = dc < 0 ? -dc : dc;

    switch (type) {
        case PIECE_PAWN: {
            /* Pawns move forward. For white forward = -1, black = +1 */
            int forward = (side == COLOR_WHITE) ? -1 : 1;
            /* Capture diagonally one square forward */
            return (dr == forward && (adc == 1));
        }

        case PIECE_KNIGHT:
            /* L-shaped: (2,1) or (1,2) */
            return ((adr == 2 && adc == 1) || (adr == 1 && adc == 2));

        case PIECE_BISHOP:
            /* Diagonal: |dr| == |dc|, non-zero, no blocking pieces between */
            if (adr == 0 || adc == 0 || adr != adc) {
                return FALSE;
            }
            break;

        case PIECE_ROOK:
            /* Straight: only one of dr/dc is non-zero, no blocking pieces between */
            if ((adr == 0 && adc == 0) || (adr != 0 && adc != 0)) {
                return FALSE;
            }
            break;

        case PIECE_QUEEN:
            /* Combination of bishop + rook moves */
            if (!((adr == 0 && adc != 0) || (adr != 0 && adc == 0) ||
                  (adr == adc && adr != 0))) {
                return FALSE;
            }
            break;

        case PIECE_KING:
            /* One square in any direction */
            return (adr <= 1 && adc <= 1 && (adr + adc) > 0);

        default:
            return FALSE;
    }

    /* For sliding pieces (bishop, rook, queen), verify the path is clear */
    int step_r = (dr == 0) ? 0 : (dr > 0 ? 1 : -1);
    int step_c = (dc == 0) ? 0 : (dc > 0 ? 1 : -1);

    int32 r = row + step_r;
    int32 c = col + step_c;

    while (r != to_row || c != to_col) {
        if (board->board[r][c] != 0) {
            return FALSE;  /* Blocked */
        }
        r += step_r;
        c += step_c;
    }

    return TRUE;
}

CHESS_API int32 chess_find_best_capture(const ChessBoard *board,
                                        ChessColor side,
                                        ChessMove *out)
{
    if (board == NULL || out == NULL || !is_valid_chess_color(side)) {
        return FALSE;
    }

    int32 best_value = -1;
    ChessMove best_move;
    memset(&best_move, 0, sizeof(best_move));

    /* Brute-force scan every square for a friendly piece and check captures */
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            uint8 piece = board->board[row][col];
            if (piece == 0) {
                continue;
            }
            if (chess_get_color_of_piece(piece) != side) {
                continue;
            }

            /* Try capturing every other square */
            for (int to_row = 0; to_row < 8; to_row++) {
                for (int to_col = 0; to_col < 8; to_col++) {
                    if (row == to_row && col == to_col) {
                        continue;
                    }

                    uint8 target = board->board[to_row][to_col];
                    if (target == 0) {
                        continue;  /* Not a capture */
                    }
                    if (chess_get_color_of_piece(target) == side) {
                        continue;  /* Can't capture own piece */
                    }

                    if (can_piece_reach(board, row, col,
                                        to_row, to_col, side)) {
                        int32 captured_value =
                            chess_get_piece_value(chess_get_type_of_piece(target));

                        if (captured_value > best_value) {
                            best_value = captured_value;
                            best_move.from_row = row;
                            best_move.from_col = col;
                            best_move.to_row = to_row;
                            best_move.to_col = to_col;
                        }
                    }
                }
            }
        }
    }

    if (best_value < 0) {
        return FALSE;  /* No capture available */
    }

    *out = best_move;
    return TRUE;
}