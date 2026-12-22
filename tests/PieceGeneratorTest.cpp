#include <cassert>
#include <iostream>
#include <set>
#include "PieceGenerator.h"

void testSevenBag()
{
    PieceGenerator generator;

    const std::set<PieceType> expected =
    {
        PieceType::I,
        PieceType::O,
        PieceType::T,
        PieceType::S,
        PieceType::Z,
        PieceType::J,
        PieceType::L
    };

    for (int i = 0; i < 1000; i++)
    {
        std::set<PieceType> bag;

        for (int j = 0; j < 7; j++)
        {
            PieceType type = generator.next();
            bag.insert(type);
        }

        assert(bag == expected);
    }
}

int main()
{
    testSevenBag();

    std::cout << "All piece generator tests passed!\n";

    return 0;
}