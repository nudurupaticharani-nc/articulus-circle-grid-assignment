#ifndef CircleRasterizerCanvas_h
#define CircleRasterizerCanvas_h

#include "CircleRasterizer.h"
#include "GridCanvas.h"

//! Problem 1: the user drags out a circle with the mouse; on release the grid points that best
//! represent the circle are highlighted together with the original, inner and outer circles.
class CircleRasterizerCanvas : public GridCanvas
{
public:
    CircleRasterizerCanvas();
    virtual ~CircleRasterizerCanvas();
    void showInstructions() override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMove(int x, int y) override;
protected:
    void drawOverlay() override;
private:
    enum class Phase {
        Idle,         //!< Nothing drawn.
        Dragging,     //!< The mouse button is down; the circle follows the mouse.
        Rasterized    //!< The button was released; the result is on display.
    };
    //! Start a new circle centered at the given grid position (the grid returns to its original state).
    void beginCircle(const Vec2& center);
    //! Set the radius from the distance between the center and the mouse position.
    void updateRadius(const Vec2& mouse);
    //! Rasterize the circle and highlight the matching grid points.
    void finishCircle();
    Phase _phase;
    Circle _circle;
    RasterizedCircle _raster;
};

#endif // CircleRasterizerCanvas_h
