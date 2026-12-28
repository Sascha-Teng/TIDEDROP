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
    PieceType type = bag[nextIndex++];

    if (nextIndex == 7)
        refillBag();

    return type;
}

bool PieceGenerator::isAvailable(PieceType type) const
{
    for (int pos = nextIndex; pos < 7; pos++)
        if (bag[pos] == type) return true;
    return false;
}

bool PieceGenerator::tryTake(PieceType type)
{
    for (int pos = nextIndex; pos < 7; pos++)
    {
        if (bag[pos] == type)
        {
            std::swap(bag[pos], bag[nextIndex]);

            next();

            return true;
        }
    }

    return false;
}
