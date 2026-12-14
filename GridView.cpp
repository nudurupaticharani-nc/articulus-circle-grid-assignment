#include "GridView.h"
#include <algorithm>

GridView::GridView(int gridSize, double marginRatio)
: _gridSize(std::max(gridSize, 2))
, _marginRatio(marginRatio)
, _spacing(1.0)
, _originX(0.0)
, _originY(0.0)
{
}

void GridView::resize(int canvasWidth, int canvasHeight)
{
    const double side = static_cast<double>(std::min(canvasWidth, canvasHeight));
    if (side <= 0.0) {
        return;
    }
    // The grid spans (gridSize - 1) spacings; fit it inside the window minus the margins.
    const double span = static_cast<double>(_gridSize - 1);
    _spacing = side * (1.0 - 2.0 * _marginRatio) / span;
    // Center the grid in the window.
    _originX = (canvasWidth - span * _spacing) / 2.0;
    _originY = (canvasHeight - span * _spacing) / 2.0;
}

double GridView::spacing() const
{
    return _spacing;
}

Vec2 GridView::toCanvas(const Vec2& gridPosition) const
{
    return Vec2(_originX + gridPosition.x * _spacing, _originY + gridPosition.y * _spacing);
}

Vec2 GridView::toGrid(const Vec2& canvasPosition) const
{
    return Vec2((canvasPosition.x - _originX) / _spacing, (canvasPosition.y - _originY) / _spacing);
}
