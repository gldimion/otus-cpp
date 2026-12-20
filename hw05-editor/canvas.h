#pragma once

#include <iostream>
#include <vector>

#include "point.h"

// drawing surface provided by a view, primitives are built from its basic operations
class Canvas {
public:
    virtual ~Canvas() = default;
    virtual void Clear() = 0;
    virtual void DrawLine(Point from, Point to) = 0;
    virtual void DrawPolygon(const std::vector<Point>& vertices) = 0;
    virtual void DrawEllipse(Point center, int radius_x, int radius_y) = 0;
};

// stub of a canvas printing to the console
class ConsoleCanvas : public Canvas {
public:
    void Clear() override { std::cout << "clear canvas\n"; }

    void DrawLine(Point from, Point to) override {
        std::cout << "draw line (" << from.x << ", " << from.y << ") - (" << to.x << ", " << to.y
                  << ")\n";
    }

    void DrawPolygon(const std::vector<Point>& vertices) override {
        std::cout << "draw polygon";
        for (const auto& vertex : vertices) {
            std::cout << " (" << vertex.x << ", " << vertex.y << ")";
        }
        std::cout << '\n';
    }

    void DrawEllipse(Point center, int radius_x, int radius_y) override {
        std::cout << "draw ellipse at (" << center.x << ", " << center.y << ") radius " << radius_x
                  << " x " << radius_y << '\n';
    }
};
