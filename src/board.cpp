#include "board.hh"
#include "types.hh"

Board::Board() {
    for (int color = WHITE; color < COLOR_COUNT; color++) {
	for (int piece = PAWN; piece < PIECE_COUNT; piece++) {
	    pieces[piece][color] = 0ULL;
	}
	colorBB[color] = 0ULL;
    }

    occupiedBB = 0ULL;
    sideToMove = WHITE;
}

void Board::setupStartPosition() {
    for (int piece = PAWN; piece < PIECE_COUNT; piece++) {
	for (int color = WHITE; color < COLOR_COUNT; color++) {
	    pieces[piece][color] = 0ULL;
	}
    }

    pieces[PAWN][WHITE] = 0x000000000000FF00ULL;
    pieces[KNIGHT][WHITE] = 0x0000000000000042ULL;
    pieces[BISHOP][WHITE] = 0x0000000000000024ULL;
    pieces[QUEEN][WHITE] = 0x0000000000000008ULL;
    pieces[KING][WHITE] = 0x0000000000000001ULL;

    pieces[PAWN][BLACK]= 0x00ff000000000000ULL;
    pieces[KNIGHT][BLACK] = 0x4200000000000000ULL;
    pieces[BISHOP][BLACK] = 0x2400000000000000ULL;
    pieces[QUEEN][BLACK] = 0x8000000000000000ULL;
    pieces[KING][BLACK] = 0x1000000000000000ULL;

    sideToMove = WHITE;
    updateOccupancy();
}

int Board::getPieceType(Squares sq, Colors color) const {
    if (!getBit(occupiedBB, sq)) {
	return -1;
    }

    if (getBit(colorBB[WHITE], sq)) {
	color = WHITE;
    }
    else {
	color = BLACK;
    }

    for (int piece = PAWN; piece < PIECE_COUNT; piece++) {
	if (getBit(pieces[piece][color], sq)) {
	    return piece;
	}
    }

    return -1;
}

u64 Board::getColorBB(Colors color) {
    return colorBB[color];
}

u64 Board::getPieceBB(Colors color, Pieces piece) {
    return pieces[piece][color]; 
}

u64 Board::getOccuoied() {
    return occupiedBB;
}

u64 Board::getSideToMove() {
    return sideToMove;
}
