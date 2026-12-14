#include "GridCanvas.h"
#include <cmath>
#include <cstdlib>
#include <iostream>

namespace {

//! Nearest whole pixel to a canvas coordinate.
GLint toPixel(double coordinate)
{
    return static_cast<GLint>(std::floor(coordinate + 0.5));
}

const unsigned char KeyEscape = 27;

} // namespace

GridCanvas::GridCanvas(const std::string& title)
: _view(Config::GridSize, Config::GridMarginRatio)
, _grid(Config::GridSize)
, _title(title)
{
}

GridCanvas::~GridCanvas()
{
}

const std::string& GridCanvas::title() const
{
    return _title;
}

void GridCanvas::display()
{
    syncView();
    clear();
    drawGridPoints();
    drawOverlay();
    swapBuffers();
}

void GridCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == KeyEscape) {
        std::exit(0);
    }
    refresh();
}

void GridCanvas::syncView()
{
    _view.resize(static_cast<int>(_width), static_cast<int>(_height));
}

Vec2 GridCanvas::mouseToGrid(int x, int y)
{
    syncView();
    return _view.toGrid(Vec2(x, y));
}

void GridCanvas::drawGridPoints()
{
    for (int row = 0; row < _grid.size(); ++row) {
        for (int column = 0; column < _grid.size(); ++column) {
            const bool selected = _grid.isSelected(column, row);
            const Config::Color& color = selected ? Config::Blue : Config::Gray;
            const Vec2 position = _view.toCanvas(Vec2(column, row));
            glPointSize(selected ? Config::SelectedPointSize : Config::UnselectedPointSize);
            drawPoint(toPixel(position.x), toPixel(position.y), color.red, color.green, color.blue);
        }
    }
}

void GridCanvas::drawGridCircle(const Circle& circle, const Config::Color& color, float lineWidth)
{
    const double radiusInPixels = circle.radius * _view.spacing();
    if (radiusInPixels > Config::MaxDrawRadiusPixels) {
        return;
    }
    const Vec2 center = _view.toCanvas(circle.center);
    glLineWidth(lineWidth);
    drawCircle(toPixel(center.x), toPixel(center.y), static_cast<GLuint>(toPixel(radiusInPixels)),
               color.red, color.green, color.blue);
    glLineWidth(Config::ThinLineWidth);
}

void GridCanvas::setStatus(const std::string& message)
{
    std::cout << message << std::endl;
    const std::string windowTitle = _title + " | " + message;
    glutSetWindowTitle(windowTitle.c_str());
}
