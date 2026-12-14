#ifndef Config_h
#define Config_h

//! Tunable settings shared by both programs. Keeping them in one place avoids "magic numbers"
//! scattered through the code.
namespace Config {

//! RGB colour, 8 bits per channel (the same range Canvas::drawPoint / drawCircle accept).
struct Color {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
};

//! Number of grid points along each side of the square grid.
const int GridSize = 20;
//! Initial window width and height in pixels.
const unsigned int InitialWindowSize = 400;
//! Fraction of the window (per side) left empty around the grid.
const double GridMarginRatio = 0.08;
//! A mouse click selects a grid point only if it lands within this distance of it (grid units).
const double PickRadius = 0.5;

//! Point sizes in pixels.
const float UnselectedPointSize = 8.0f;
const float SelectedPointSize = 12.0f;
//! Line widths in pixels (thin matches the Canvas default).
const float ThinLineWidth = 1.3f;
const float ThickLineWidth = 3.0f;
//! Circles larger than this (in pixels) are not drawn; they cannot be seen anyway and would
//! overflow the integer radius accepted by Canvas::drawCircle.
const double MaxDrawRadiusPixels = 1.0e6;

//! Colours.
const Color Gray = { 127, 127, 127 };
const Color Blue = { 0, 70, 255 };
const Color Red = { 220, 0, 0 };

} // namespace Config

#endif // Config_h
