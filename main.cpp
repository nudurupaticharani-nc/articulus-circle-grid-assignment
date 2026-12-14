#include <cstdlib>
#include <iostream>
#include <string>
#include "BestFitCircleCanvas.h"
#include "CircleRasterizerCanvas.h"
#include "Config.h"

namespace {

const int ProblemRasterize = 1;
const int ProblemBestFit = 2;

//! Decide which problem to run: from the first command-line argument if present, otherwise by asking.
int chooseProblem(int argc, char** argv)
{
    std::string answer;
    if (argc > 1) {
        answer = argv[1];
    } else {
        std::cout << "Which program do you want to run?\n"
                  << "  1 - Problem 1: circle rasterization\n"
                  << "  2 - Problem 2: best-fit circle\n"
                  << "Enter 1 or 2 (default 1): ";
        std::getline(std::cin, answer);
    }
    return std::atoi(answer.c_str()) == ProblemBestFit ? ProblemBestFit : ProblemRasterize;
}

} // namespace

int main(int argc, char** argv)
{
    // Initialize GLUT with command line arguments
    glutInit(&argc, argv);
    // Create the canvas for the chosen problem
    GridCanvas* canvas = nullptr;
    if (chooseProblem(argc, argv) == ProblemBestFit) {
        canvas = new BestFitCircleCanvas();
    } else {
        canvas = new CircleRasterizerCanvas();
    }
    canvas->create(Config::InitialWindowSize, Config::InitialWindowSize, canvas->title());
    canvas->showInstructions();
    // Run the GLUT event loop
    glutMainLoop();
    return 0;
}
