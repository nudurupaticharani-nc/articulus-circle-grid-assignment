#ifndef BestFitCircleCanvas_h
#define BestFitCircleCanvas_h

#include "CircleFitter.h"
#include "GridCanvas.h"

//! Problem 2: the user clicks grid points to select or deselect them; pressing G shows the circle
//! that best fits the selected points and pressing C returns the grid to its original state.
class BestFitCircleCanvas : public GridCanvas
{
public:
    BestFitCircleCanvas();
    virtual ~BestFitCircleCanvas();
    void showInstructions() override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onKeyboard(unsigned char key, int x, int y) override;
protected:
    void drawOverlay() override;
private:
    //! Toggle the grid point nearest to a grid-space position, if the position is close enough to one.
    void toggleNear(const Vec2& position);
    //! Fit a circle to the selected points and report the result.
    void fitSelectedPoints();
    //! Deselect all points and remove the circle.
    void resetGrid();
    //! Report how many points are selected.
    void reportSelection();
    bool _hasFit;
    Circle _fit;
};

#endif // BestFitCircleCanvas_h
