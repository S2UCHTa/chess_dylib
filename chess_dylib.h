/**
 * chess_dylib.h
 * 
 * Dynamic Library header for Chess engine - macOS/iOS
 * 
 * This header defines the export/import symbols and declares
 * chess-related functions exposed by the dynamic library.
 * 
 * Compile target: macOS/iOS (.dylib)
 * Language: C (C99 compatible)
 */

#ifndef CHESS_DYLIB_H
#define CHESS_DYLIB_H

/* 
 * Export Macro Definitions
 * ------------------------
 * These macros control symbol visibility across platforms:
 * - On macOS/iOS/Unix: __attribute__((visibility("default")))
 * - On Windows: __declspec(dllexport/dllimport)
 * 
 * When building the library itself, CHESS_BUILD is defined to export symbols.
 * When consuming the library, symbols are imported.
 */
#if defined(_WIN32) || defined(__CYGWIN__)
    #ifdef CHESS_BUILD
        #define CHESS_API __declspec(dllexport)
    #else
        #define CHESS_API __declspec(dllimport)
    #endif
#else
    #define CHESS_API __attribute__((visibility("default")))
#endif

/* Standard boolean for clarity */
#ifndef TRUE
    #define TRUE 1
#endif
#ifndef FALSE
    #define FALSE 0
#endif

/* Useful type aliases */
typedef unsigned char uint8;
typedef int int32;

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * Data Structures
 * ==========================================================================*/

/**
 * Chess piece types
 */
typedef enum {
    PIECE_NONE   = 0,   /* Empty square */
    PIECE_PAWN   = 1,   /* Pawn */
    PIECE_KNIGHT = 2,   /* Knight */
    PIECE_BISHOP = 3,   /* Bishop */
    PIECE_ROOK   = 4,   /* Rook */
    PIECE_QUEEN  = 5,   /* Queen */
    PIECE_KING   = 6    /* King */
} ChessPieceType;

/**
 * Chess piece colors
 */
typedef enum {
    COLOR_NONE  = 0,    /* No color */
    COLOR_WHITE = 1,    /* White pieces */
    COLOR_BLACK = 2     /* Black pieces */
} ChessColor;

/**
 * Chess board representation
 * 
 * board[row][col] holds a piece = color * 8 + piece_type
 * row 0 = rank 8 (black back rank), row 7 = rank 1 (white back rank)
 * col 0 = file a, col 7 = file h
 * 
 * Value encoding:
 *   piece value = color * 8 + type
 *   e.g., WHITE pawn = 1*8 + 1 = 9
 *   e.g., BLACK queen = 2*8 + 5 = 21
 *   NONE = 0
 */
typedef struct {
    uint8 board[8][8];
} ChessBoard;

/**
 * A single move on the board
 */
typedef struct {
    int32 from_row;   /* 0-7, source row */
    int32 from_col;   /* 0-7, source col */
    int32 to_row;     /* 0-7, destination row */
    int32 to_col;     /* 0-7, destination col */
} ChessMove;

/* ============================================================================
 * Exported Function Declarations
 * ==========================================================================*/

/**
 * hello_dylib()
 * ------------
 * Print a greeting message to prove the dylib was loaded correctly.
 * This demonstrates a basic exported function.
 */
CHESS_API void hello_dylib(void);

/**
 * add_numbers(int a, int b)
 * -------------------------
 * Simple arithmetic helper to demonstrate integer return values.
 * 
 * Parameters:
 *   a - first operand
 *   b - second operand
 * 
 * Returns:
 *   Sum of a + b
 */
CHESS_API int32 add_numbers(int32 a, int32 b);

/**
 * chess_init_board(ChessBoard *board)
 * -----------------------------------
 * Initialize a chess board with the standard starting position.
 * 
 * Parameters:
 *   board - pointer to a ChessBoard structure to populate
 * 
 * Returns:
 *   TRUE (1) on success, FALSE (0) if board pointer is NULL
 */
CHESS_API int32 chess_init_board(ChessBoard *board);

/**
 * chess_print_board(const ChessBoard *board)
 * -------------------------------------------
 * Print the chess board to stdout in a human-readable format.
 * White pieces uppercase (P,N,B,R,Q,K), black lower-case (p,n,b,r,q,k).
 * 
 * Parameters:
 *   board - pointer to a ChessBoard structure
 */
CHESS_API void chess_print_board(const ChessBoard *board);

/**
 * chess_get_piece(const ChessBoard *board, int32 row, int32 col)
 * ---------------------------------------------------------------
 * Get the piece value at a specific square.
 * 
 * Parameters:
 *   board - pointer to board
 *   row   - 0-7 (0 = rank 8)
 *   col   - 0-7 (0 = file a)
 * 
 * Returns:
 *   Piece value = color * 8 + piece_type (0 if empty or invalid coordinates)
 */
CHESS_API uint8 chess_get_piece(const ChessBoard *board, int32 row, int32 col);

/**
 * chess_get_color_of_piece(uint8 piece)
 * --------------------------------------
 * Extract the color from a piece value.
 * 
 * Parameters:
 *   piece - piece value (e.g. 9 = white pawn)
 * 
 * Returns:
 *   COLOR_WHITE (1), COLOR_BLACK (2), or COLOR_NONE (0)
 */
CHESS_API ChessColor chess_get_color_of_piece(uint8 piece);

/**
 * chess_get_type_of_piece(uint8 piece)
 * -------------------------------------
 * Extract the piece type from a piece value.
 * 
 * Parameters:
 *   piece - piece value
 * 
 * Returns:
 *   One of ChessPieceType values, or PIECE_NONE
 */
CHESS_API ChessPieceType chess_get_type_of_piece(uint8 piece);

/**
 * chess_evaluate_material(const ChessBoard *board)
 * -------------------------------------------------
 * Evaluate the material balance of the position.
 * Positive values favor White, negative favor Black.
 * 
 * Standard piece values: pawn=1, knight=3, bishop=3, rook=5, queen=9, king=0
 * 
 * Parameters:
 *   board - pointer to board
 * 
 * Returns:
 *   Material score (White - Black)
 */
CHESS_API int32 chess_evaluate_material(const ChessBoard *board);

/**
 * chess_is_square_attacked(const ChessBoard *board, int32 row, int32 col, ChessColor by_color)
 * --------------------------------------------------------------------------------------------
 * Check if a given square is attacked by any piece of the specified color.
 * 
 * Parameters:
 *   board     - pointer to board
 *   row       - target row (0-7)
 *   col       - target col (0-7)
 *   by_color  - which color's attacks to test (COLOR_WHITE or COLOR_BLACK)
 * 
 * Returns:
 *   TRUE (1) if attacked, FALSE (0) otherwise
 */
CHESS_API int32 chess_is_square_attacked(const ChessBoard *board,
                                          int32 row, int32 col,
                                          ChessColor by_color);

/**
 * chess_get_piece_value(ChessPieceType type)
 * -------------------------------------------
 * Return the material value of a piece type.
 * 
 * Parameters:
 *   type - piece type (PIECE_PAWN ... PIECE_KING)
 * 
 * Returns:
 *   pawn=1, knight=3, bishop=3, rook=5, queen=9, king=0, none=0
 */
CHESS_API int32 chess_get_piece_value(ChessPieceType type);

/**
 * chess_find_best_capture(const ChessBoard *board, ChessColor side, ChessMove *out)
 * ---------------------------------------------------------------------------------
 * Find the highest-value capture available for the given side.
 * A brute-force greedy search — only look for captures, not full search.
 * 
 * Parameters:
 *   board - pointer to board
 *   side  - side to move (COLOR_WHITE or COLOR_BLACK)
 *   out   - output ChessMove (only meaningful if return is TRUE)
 * 
 * Returns:
 *   TRUE (1) if a capture is found, FALSE (0) otherwise
 */
CHESS_API int32 chess_find_best_capture(const ChessBoard *board,
                                        ChessColor side,
                                        ChessMove *out);

/* ============================================================================
 * Library Lifecycle
 * ==========================================================================*/

/**
 * library_version()
 * -----------------
 * Return a version string of the library.
 * 
 * Returns:
 *   Static string, e.g. "1.0.0"
 */
CHESS_API const char * library_version(void);

#ifdef __cplusplus
}
#endif

#endif /* CHESS_DYLIB_H */