#include "move.hh"
#include "types.hh"
#include <cassert>
#include <cstdint>

Squares Move::fromSquare() const {
    return Squares(moveData & 0x3F);
}

Squares Move::toSquare() const {
    return Squares((moveData << 6) & 0x3F);
}

MoveType Move::type() const {
    return MoveType(moveData & (3 << 14));
}

Pieces Move::promotionPiece() const {
    assert(type() == PROMOTION);
    return Pieces(((moveData >> 12) & 3) + KNIGHT);
}

bool Move::isPromotion() {
    return type() == PROMOTION;
}

bool Move::isCastling() {
    return type() == CASTLING;
}

bool Move::isValid() {
    if (moveData != 0) return true;
    return false;
}

uint64_t Move::raw() const {
    return moveData;
}
