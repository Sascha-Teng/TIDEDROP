#include "PieceGenerator.h"
#include <algorithm>

void PieceGenerator::refillBag()
{
    std::shuffle(bag.begin(), bag.end(), rng);
    nextIndex = 0;
}

PieceGenerator::PieceGenerator()
    : rng(std::random_device{}())
{
    for (int i = 0; i < 7; i++)
        bag[i] = static_cast<PieceType>(i);
    refillBag();
}

PieceType PieceGenerator::next()
{
    if (nextIndex == 7) refillBag();
    return bag[nextIndex++];
}
