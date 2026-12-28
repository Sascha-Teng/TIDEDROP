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

void testManualSelection()
{
    PieceGenerator generator;

    const PieceType types[] =
    {
        PieceType::I,
        PieceType::O,
        PieceType::T,
        PieceType::S,
        PieceType::Z,
        PieceType::J,
        PieceType::L
    };

    for (PieceType type : types)
        assert(generator.isAvailable(type));

    for (int i = 0; i < 6; i++)
    {
        bool ok = generator.tryTake(types[i]);

        assert(ok);
        assert(!generator.isAvailable(types[i]));

        ok = generator.tryTake(types[i]);

        assert(!ok);

        for (int j = i + 1; j < 7; j++)
            assert(generator.isAvailable(types[j]));
    }

    bool ok = generator.tryTake(types[6]);
    assert(ok);

    for (PieceType type : types)
        assert(generator.isAvailable(type));
}

void testMixedSelection()
{
    PieceGenerator generator;

    std::set<PieceType> pieces;

    bool ok = generator.tryTake(PieceType::T);
    assert(ok);

    pieces.insert(PieceType::T);

    ok = generator.tryTake(PieceType::I);
    assert(ok);

    pieces.insert(PieceType::I);

    for (int i = 0; i < 5; i++)
        pieces.insert(generator.next());

    assert(pieces.size() == 7);
}

int main()
{
    testSevenBag();

    testManualSelection();
    testMixedSelection();

    std::cout << "All piece generator tests passed!\n";

    return 0;
}