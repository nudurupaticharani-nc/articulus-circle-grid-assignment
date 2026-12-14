#include "CircleRasterizerCanvas.h"
#include <iomanip>
#include <sstream>

CircleRasterizerCanvas::CircleRasterizerCanvas()
: GridCanvas("Problem 1 - Circle rasterization")
, _phase(Phase::Idle)
, _circle()
, _raster()
{
}

CircleRasterizerCanvas::~CircleRasterizerCanvas()
{
}

void CircleRasterizerCanvas::showInstructions()
{
    setStatus("Drag with the left mouse button to draw a circle (ESC quits)");
}

void CircleRasterizerCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON) {
        const Vec2 mouse = mouseToGrid(x, y);
        if (state == GLUT_DOWN) {
            beginCircle(mouse);
        } else if (_phase == Phase::Dragging) {
            updateRadius(mouse);
            finishCircle();
        }
    }
    refresh();
}

void CircleRasterizerCanvas::onMouseMove(int x, int y)
{
    if (_phase == Phase::Dragging) {
        updateRadius(mouseToGrid(x, y));
        refresh();
    }
}

void CircleRasterizerCanvas::beginCircle(const Vec2& center)
{
    _grid.clear();
    _raster = RasterizedCircle();
    _circle = Circle(center, 0.0);
    _phase = Phase::Dragging;
}

void CircleRasterizerCanvas::updateRadius(const Vec2& mouse)
{
    _circle.radius = distanceBetween(_circle.center, mouse);
}

void CircleRasterizerCanvas::finishCircle()
{
    _raster = rasterizeCircle(_circle, _grid.size());
    for (std::size_t i = 0; i < _raster.points.size(); ++i) {
        _grid.setSelected(_raster.points[i].column, _raster.points[i].row, true);
    }
    _phase = _raster.points.empty() ? Phase::Idle : Phase::Rasterized;

    std::ostringstream message;
    message << std::fixed << std::setprecision(2);
    if (_raster.points.empty()) {
        message << "No grid point is near this circle - drag again";
    } else {
        message << "Radius " << _circle.radius << " (grid units): " << _raster.points.size()
                << " points highlighted, inner radius " << _raster.innerRadius
                << ", outer radius " << _raster.outerRadius;
    }
    setStatus(message.str());
}

void CircleRasterizerCanvas::drawOverlay()
{
    if (_phase == Phase::Idle) {
        return;
    }
    // The original circle, in a thick blue pen.
    drawGridCircle(_circle, Config::Blue, Config::ThickLineWidth);
    if (_phase == Phase::Rasterized) {
        // The inner and outer circles of the highlighted points, in a thin red pen.
        drawGridCircle(Circle(_circle.center, _raster.innerRadius), Config::Red, Config::ThinLineWidth);
        drawGridCircle(Circle(_circle.center, _raster.outerRadius), Config::Red, Config::ThinLineWidth);
    }
}
