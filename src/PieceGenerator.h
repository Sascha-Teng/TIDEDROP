#pragma once

#include <array>
#include <random>

#include "Piece.h"

class PieceGenerator
{

private:
    std::array<PieceType, 7> bag;
    int nextIndex;
    std::mt19937 rng;

    void refillBag();

public:
    PieceGenerator();

    PieceType next();

    bool isAvailable(PieceType type) const;

    bool tryTake(PieceType type);
};