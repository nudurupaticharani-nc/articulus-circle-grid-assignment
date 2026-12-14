#include "BestFitCircleCanvas.h"
#include <iomanip>
#include <sstream>

namespace {

const int MinimumPointsForCircle = 3;

} // namespace

BestFitCircleCanvas::BestFitCircleCanvas()
: GridCanvas("Problem 2 - Best-fit circle")
, _hasFit(false)
, _fit()
{
}

BestFitCircleCanvas::~BestFitCircleCanvas()
{
}

void BestFitCircleCanvas::showInstructions()
{
    setStatus("Click points to select them, G = best-fit circle, C = clear, ESC = quit");
}

void BestFitCircleCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        toggleNear(mouseToGrid(x, y));
    }
    refresh();
}

void BestFitCircleCanvas::onKeyboard(unsigned char key, int x, int y)
{
    switch (key) {
    case 'g':
    case 'G':
        fitSelectedPoints();
        break;
    case 'c':
    case 'C':
        resetGrid();
        break;
    default:
        GridCanvas::onKeyboard(key, x, y); // ESC quits
        return;
    }
    refresh();
}

void BestFitCircleCanvas::toggleNear(const Vec2& position)
{
    GridIndex index;
    if (!_grid.findNearest(position, Config::PickRadius, index)) {
        return; // the click did not land on a point
    }
    _grid.toggle(index.column, index.row);
    // The displayed circle no longer matches the selection.
    _hasFit = false;
    reportSelection();
}

void BestFitCircleCanvas::fitSelectedPoints()
{
    const std::vector<Vec2> points = _grid.selectedPositions();
    const CircleFit result = fitCircle(points);
    _hasFit = false;

    std::ostringstream message;
    message << std::fixed << std::setprecision(2);
    switch (result.status) {
    case FitStatus::Ok:
        _hasFit = true;
        _fit = result.circle;
        message << "Best-fit circle: center (" << _fit.center.x << ", " << _fit.center.y
                << "), radius " << _fit.radius << " (from " << points.size() << " points)";
        break;
    case FitStatus::TooFewPoints:
        message << "Select at least " << MinimumPointsForCircle
                << " points first (" << points.size() << " selected)";
        break;
    case FitStatus::Degenerate:
        message << "These points lie on a straight line - no circle fits them";
        break;
    }
    setStatus(message.str());
}

void BestFitCircleCanvas::resetGrid()
{
    _grid.clear();
    _hasFit = false;
    setStatus("Grid cleared - click points to select them");
}

void BestFitCircleCanvas::reportSelection()
{
    std::ostringstream message;
    message << _grid.selectedCount() << " point(s) selected - press G for the best-fit circle, C to clear";
    setStatus(message.str());
}

void BestFitCircleCanvas::drawOverlay()
{
    if (_hasFit) {
        drawGridCircle(_fit, Config::Red, Config::ThickLineWidth);
    }
}
