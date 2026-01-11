#ifndef TYPES_H_
#define TYPES_H_

#include <cstdint>

typedef uint64_t u64 ;
typedef uint8_t u8;

#define StartFen "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"

enum Colors {
    WHITE,
    BLACK,
    NO_COLOR,
    COLOR_COUNT
};

enum Squares {
    A1, B1, C1, D1, E1, F1, G1, H1,
    A2, B2, C2, D2, E2, F2, G2, H2,
    A3, B3, C3, D3, E3, F3, G3, H3,
    A4, B4, C4, D4, E4, F4, G4, H4,
    A5, B5, C5, D5, E5, F5, G5, H5,
    A6, B6, C6, D6, E6, F6, G6, H6,
    A7, B7, C7, D7, E7, F7, G7, H7,
    A8, B8, C8, D8, E8, F8, G8, H8,
    SQ_NONE
};

enum Pieces {
    PAWN, BISHOP, KNIGHT,ROOK, 
    QUEEN, KING, NO_PIECES, PIECE_COUNT
};

enum Castle {
    WK_CASTLE = 0,
    WQ_CASTLE = 1,
    BK_CASTLE = 2,
    BQ_CASTLE = 3
};

enum MoveType {
    NORMAL = 0,
    PROMOTION = 1 << 14,
    EN_PASSANT = 2 << 14,
    CASTLING = 3 << 14
};

enum Files {
    FILE_A, FILE_B, FILE_C, FILE_D, 
    FILE_E, FILE_F, FILE_G, FILE_H
};

enum Rank {
    RANK_1, RANK_2, RANK_3, RANK_4,
    RANK_5, RANK_6, RANK_7, RANK_8
};

//Helper functions for square manipulation
inline int squareToFile(Squares sq) { return sq & 7; }
inline int squareToRank(Squares sq) { return sq >> 3; }
inline Squares makeSquare(Rank r, Files f) { return Squares(r * 8 + f); }
inline u64 squareBB(Squares sq) { return 1ULL << sq; }

//Check if bit is set
inline bool getBit(u64 bb, Squares sq) { return bb & squareBB(sq); }

//Set bit on an empty square
inline void setBit(u64 bb, Squares sq) { bb |= squareBB(sq); }

//Clearing bit
inline void clearBit(u64 bb, Squares sq) { bb &= ~squareBB(sq); }

//Counting bits
inline int popcount(u64 bb) { return __builtin_popcountll(bb); }

//Get least significant bit index
inline Squares lsb(u64 bb) { return Squares(__builtin_ctzll(bb)); }

//Counting bits (population count)
inline Squares pop_lsb(u64 bb) {
    Squares sq = lsb(bb);
    bb &= bb - 1;
    return sq;
}

#endif
