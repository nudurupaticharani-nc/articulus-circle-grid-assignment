#ifndef GridCanvas_h
#define GridCanvas_h

#include <string>
#include "Canvas.h"
#include "Config.h"
#include "Geometry.h"
#include "GridView.h"
#include "PointGrid.h"

//! GridCanvas is the part shared by both programs: a canvas showing a square grid of points
//! (gray when unselected, blue when selected) and helpers to convert mouse positions and draw
//! circles in grid space. Subclasses add what each problem needs by drawing an overlay on top of
//! the grid and reacting to mouse and keyboard input.
class GridCanvas : public Canvas
{
public:
    //! \param title    Name shown in the window title bar, followed by the current status message.
    explicit GridCanvas(const std::string& title);
    virtual ~GridCanvas();
    //! Name used for the window title.
    const std::string& title() const;
    //! Show the instructions for using the program (call once after the window has been created).
    virtual void showInstructions() = 0;
    void display() override;
    //! Handles ESC (quit); subclasses call this for keys they do not process themselves.
    void onKeyboard(unsigned char key, int x, int y) override;
protected:
    //! Draw whatever the subclass shows on top of the grid points.
    virtual void drawOverlay() = 0;
    //! Update the view to the current window size (the window can be resized at any time).
    void syncView();
    //! Convert a mouse position in pixels to grid space.
    Vec2 mouseToGrid(int x, int y);
    //! Draw a circle given in grid space.
    void drawGridCircle(const Circle& circle, const Config::Color& color, float lineWidth);
    //! Report a status message in the console and in the window title bar.
    void setStatus(const std::string& message);
    GridView _view;
    PointGrid _grid;
private:
    //! Draw every grid point: blue if selected, gray otherwise.
    void drawGridPoints();
    std::string _title;
};

#endif // GridCanvas_h
