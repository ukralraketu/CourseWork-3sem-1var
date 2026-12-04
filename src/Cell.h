#pragma once

// Базовый класс клетки леса.
enum class CellType {
    Empty,
    Tree
};

class Cell {
private:
    CellType type_;
    int x_;
    int y_;

public:
    Cell(CellType type, int x, int y);
    virtual ~Cell() = default;

    CellType getType() const;
    int getX() const;
    int getY() const;
};
