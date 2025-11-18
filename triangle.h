#ifndef TRIANGLE_H
#define TRIANGLE_H

#include <iostream>
#include <cmath>

class Point {
public:
    double x, y;
    Point(double x = 0, double y = 0) : x(x), y(y) {}

    double distanceTo(const Point& other) const {
        return std::sqrt(std::pow(x - other.x, 2) + std::pow(y - other.y, 2));
    }
};

class Triangle {
public:
    virtual ~Triangle() = default;

    virtual double getSideA() const = 0;
    virtual double getSideB() const = 0;
    virtual double getSideC() const = 0;
    virtual Point getVertexA() const = 0;
    virtual Point getVertexB() const = 0;
    virtual Point getVertexC() const = 0;

    double perimeter() const {
        return getSideA() + getSideB() + getSideC();
    }

    double area() const {
        double p = perimeter() / 2;
        double a = getSideA(), b = getSideB(), c = getSideC();
        return std::sqrt(p * (p - a) * (p - b) * (p - c));
    }

    virtual double medianToSideA() const = 0;
    virtual double medianToSideB() const = 0;
    virtual double medianToSideC() const = 0;


    double middleLineParallelToA() const;
    double middleLineParallelToB() const;
    double middleLineParallelToC() const;

    virtual void printInfo() const = 0;
};

class TriangleByVertices : public Triangle {
private:
    Point A, B, C;
    double a, b, c;

    void calculateSides() {
        a = B.distanceTo(C);
        b = A.distanceTo(C);
        c = A.distanceTo(B);
    }

public:
    TriangleByVertices(const Point& A, const Point& B, const Point& C)
        : A(A), B(B), C(C) {
        calculateSides();
    }

    double getSideA() const override { return a; }
    double getSideB() const override { return b; }
    double getSideC() const override { return c; }

    Point getVertexA() const override { return A; }
    Point getVertexB() const override { return B; }
    Point getVertexC() const override { return C; }

    double medianToSideA() const override {
        return 0.5 * std::sqrt(2 * b * b + 2 * c * c - a * a);
    }

    double medianToSideB() const override {
        return 0.5 * std::sqrt(2 * a * a + 2 * c * c - b * b);
    }

    double medianToSideC() const override {
        return 0.5 * std::sqrt(2 * a * a + 2 * b * b - c * c);
    }

    void printInfo() const override;
};

class TriangleBySides : public Triangle {
private:
    double a, b, c;

public:
    TriangleBySides(double a, double b, double c) : a(a), b(b), c(c) {
        if (!isValid()) {
            throw std::invalid_argument("Invalid triangle sides");
        }
    }

    bool isValid() const {
        return (a + b > c) && (a + c > b) && (b + c > a);
    }

    double getSideA() const override { return a; }
    double getSideB() const override { return b; }
    double getSideC() const override { return c; }

    Point getVertexA() const override { return Point(0, 0); }
    Point getVertexB() const override { return Point(c, 0); }
    Point getVertexC() const override {
        double x = (b * b - a * a - c * c) / (-2 * c);
        double y = std::sqrt(b * b - x * x);
        return Point(x, y);
    }

    double medianToSideA() const override {
        return 0.5 * std::sqrt(2 * b * b + 2 * c * c - a * a);
    }

    double medianToSideB() const override {
        return 0.5 * std::sqrt(2 * a * a + 2 * c * c - b * b);
    }

    double medianToSideC() const override {
        return 0.5 * std::sqrt(2 * a * a + 2 * b * b - c * c);
    }

    void printInfo() const override;
};

class TriangleByMedians : public TriangleBySides {
public:
    TriangleByMedians(double ma, double mb, double mc);
};

class RightTriangle : public TriangleBySides {
private:
    bool isRightAngle() const {
        double a = getSideA(), b = getSideB(), c = getSideC();
        return std::abs(a * a + b * b - c * c) < 1e-9 ||
            std::abs(a * a + c * c - b * b) < 1e-9 ||
            std::abs(b * b + c * c - a * a) < 1e-9;
    }

public:
    RightTriangle(double leg1, double leg2)
        : TriangleBySides(leg1, leg2, std::sqrt(leg1* leg1 + leg2 * leg2)) {
        if (!isRightAngle()) {
            throw std::invalid_argument("Not a right triangle");
        }
    }

    double inscribedCircleRadius() const {
        double a = getSideA(), b = getSideB(), c = getSideC();
        return (a + b - c) / 2; 
    }

    double circumscribedCircleRadius() const {
        return getSideC() / 2; // Гіпотенуза / 2
    }

    void printInfo() const override;
};

#endif