#include "Cell.h"

Cell::Cell(CellType type, int x, int y)
    : type_(type), x_(x), y_(y) {
}

CellType Cell::getType() const {
    return type_;
}

int Cell::getX() const {
    return x_;
}

int Cell::getY() const {
    return y_;
}
