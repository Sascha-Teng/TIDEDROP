#pragma once

class Board
{  

public:
    static constexpr int WIDTH = 10;
    static constexpr int HEIGHT = 20;

    Board();

    void reset();

    bool isInside(int row, int col) const;
    bool isEmpty(int row, int col) const;
    int getCell(int row, int col) const;
    void setCell(int row, int col, int value);
    int clearFullRows();

private:
    int cells[HEIGHT][WIDTH];

    bool isRowFull(int row) const;
};
