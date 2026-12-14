#ifndef GridView_h
#define GridView_h

#include "Geometry.h"

//! GridView keeps the logical space of the point grid separate from the pixel space of the canvas.
//!
//! In grid space the point in column c and row r sits exactly at (c, r), so neighbouring points are
//! 1.0 apart, whatever the window size. The view maps that space to canvas pixels (and back), keeping
//! the grid square, centered and scaled to fit the window. Both spaces have their origin at the upper
//! left with Y pointing down, like the canvas.
class GridView
{
public:
    //! \param gridSize     Number of points along each side of the grid (at least 2).
    //! \param marginRatio  Fraction of the window left empty on every side of the grid (0 to <0.5).
    GridView(int gridSize, double marginRatio);
    //! Recompute the mapping for a window of the given size in pixels.
    //! A zero-sized window (e.g. minimized) leaves the previous mapping unchanged.
    void resize(int canvasWidth, int canvasHeight);
    //! Distance in pixels between two neighbouring grid points.
    double spacing() const;
    //! Convert a position in grid space to canvas pixels.
    Vec2 toCanvas(const Vec2& gridPosition) const;
    //! Convert a position in canvas pixels to grid space.
    Vec2 toGrid(const Vec2& canvasPosition) const;
private:
    int _gridSize;
    double _marginRatio;
    double _spacing;
    double _originX;
    double _originY;
};

#endif // GridView_h
