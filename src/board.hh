#ifndef BOARD_HH_
#define BOARD_HH_

#include "move.hh"
#include "types.hh"

class Board {

public:
    Board();
    void setupStartPosition(); 
    int getPieceType(Squares sq, Colors color) const;
    u64 getPieceBB(Colors color, Pieces piece);
    u64 getColorBB(Colors color);
    u64 getOccuoied();
    u64 getSideToMove();
    void putPiece(Colors color, Pieces piece, Squares sq);
    void removePiece(Colors color, Pieces piece, Squares sq);
    void makePiece(Colors color, Pieces piece, Squares from, Squares to);
    void makeMove(const Move& move);
    void unmakeMove(const Move& move);

private:
    //Bitboard for each piece type and color
    u64 pieces[PIECE_COUNT][COLOR_COUNT];
    //Bitboard for the pieces of all color
    u64 colorBB[COLOR_COUNT];
    //Bitboard for all pieces on board
    u64 occupiedBB;

    Colors sideToMove;

    void updateOccupancy() {
	colorBB[WHITE] = 0ULL;
	colorBB[BLACK] = 0ULL;

	for (int piece = PAWN; piece < PIECE_COUNT; piece++) {
	    colorBB[WHITE] |= pieces[piece][WHITE];
	    colorBB[BLACK] |= pieces[piece][BLACK];
	}

	occupiedBB = colorBB[WHITE] | colorBB[BLACK];
    }

};

#endif
