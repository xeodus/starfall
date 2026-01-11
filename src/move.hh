#ifndef MOVE_HH_
#define MOVE_HH_

#include "types.hh"
#include <cassert>
#include <cstdint>
#include <string>

class Move {
public:
    Move() : moveData(0) {};
    Move(Squares from, Squares to) : moveData((to << 6) | from) {};
    Move(Squares from, Squares to, MoveType type) : moveData(type | (to << 6) | from) {};
    Move(Squares from, Squares to, MoveType type, Pieces promotionPiece)
	: moveData(type | (to << 6) | from | ((promotionPiece - KNIGHT) << 12)) {
	assert(type == PROMOTION);
	assert(promotionPiece >= KNIGHT && promotionPiece <= QUEEN);
    };

    Squares fromSquare() const;
    Squares toSquare() const;
    MoveType type() const;
    Pieces promotionPiece() const;
    bool isPromotion();
    bool isEnPassant();
    bool isCastling();
    bool isCapture();
    bool isValid();
    std::string toUci() const;
    uint64_t raw() const;

private:
    uint64_t moveData;
};

#endif
