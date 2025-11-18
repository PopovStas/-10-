#include "triangle.h"
#include <iostream>
#include <cmath>
#include <stdexcept>

static inline double sideAFromMedians(double ma, double mb, double mc) {
    double expr = 2.0 * (mb * mb + mc * mc) - ma * ma;
    if (expr <= 0.0) throw std::invalid_argument("Invalid medians: cannot compute side a");
    return (2.0 / 3.0) * std::sqrt(expr);
}

static inline double sideBFromMedians(double ma, double mb, double mc) {
    double expr = 2.0 * (ma * ma + mc * mc) - mb * mb;
    if (expr <= 0.0) throw std::invalid_argument("Invalid medians: cannot compute side b");
    return (2.0 / 3.0) * std::sqrt(expr);
}

static inline double sideCFromMedians(double ma, double mb, double mc) {
    double expr = 2.0 * (ma * ma + mb * mb) - mc * mc;
    if (expr <= 0.0) throw std::invalid_argument("Invalid medians: cannot compute side c");
    return (2.0 / 3.0) * std::sqrt(expr);
}

double Triangle::middleLineParallelToA() const {
    return getSideA() / 2;
}

double Triangle::middleLineParallelToB() const {
    return getSideB() / 2;
}

double Triangle::middleLineParallelToC() const {
    return getSideC() / 2;
}

void TriangleByVertices::printInfo() const {
    std::cout << "Triangle by vertices:\n";
    std::cout << "Vertices: A(" << A.x << "," << A.y << "), B(" << B.x << "," << B.y
        << "), C(" << C.x << "," << C.y << ")\n";
    std::cout << "Sides: a=" << a << ", b=" << b << ", c=" << c << "\n";
    std::cout << "Perimeter: " << perimeter() << ", Area: " << area() << "\n";
    std::cout << "Medians: to A=" << medianToSideA() << ", to B=" << medianToSideB()
        << ", to C=" << medianToSideC() << "\n";
}

void TriangleBySides::printInfo() const {
    std::cout << "Triangle by sides:\n";
    std::cout << "Sides: a=" << a << ", b=" << b << ", c=" << c << "\n";
    std::cout << "Perimeter: " << perimeter() << ", Area: " << area() << "\n";
    std::cout << "Medians: to A=" << medianToSideA() << ", to B=" << medianToSideB()
        << ", to C=" << medianToSideC() << "\n";
}

TriangleByMedians::TriangleByMedians(double ma, double mb, double mc)
    : TriangleBySides(
        sideAFromMedians(ma, mb, mc),
        sideBFromMedians(ma, mb, mc),
        sideCFromMedians(ma, mb, mc)
    )
{
  
}

void RightTriangle::printInfo() const {
    std::cout << "Right triangle:\n";
    std::cout << "Sides: a=" << getSideA() << ", b=" << getSideB() << ", c=" << getSideC() << "\n";
    std::cout << "Perimeter: " << perimeter() << ", Area: " << area() << "\n";
    std::cout << "Inscribed circle radius: " << inscribedCircleRadius() << "\n";
    std::cout << "Circumscribed circle radius: " << circumscribedCircleRadius() << "\n";
}