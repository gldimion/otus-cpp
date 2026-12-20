#pragma once

#include "canvas.h"
#include "point.h"

// graphic primitive of a vector document, drawn polymorphically
class Primitive {
public:
    virtual ~Primitive() = default;
    virtual void Draw(Canvas& canvas) const = 0;
};

class Line : public Primitive {
public:
    Line(Point from, Point to) : from_(from), to_(to) {}

    void Draw(Canvas& canvas) const override { canvas.DrawLine(from_, to_); }

private:
    Point from_;
    Point to_;
};

class Rectangle : public Primitive {
public:
    Rectangle(Point top_left, int width, int height)
        : top_left_(top_left), width_(width), height_(height) {}

    void Draw(Canvas& canvas) const override {
        canvas.DrawPolygon({top_left_,
                            {top_left_.x + width_, top_left_.y},
                            {top_left_.x + width_, top_left_.y + height_},
                            {top_left_.x, top_left_.y + height_}});
    }

private:
    Point top_left_;
    int width_;
    int height_;
};

class Circle : public Primitive {
public:
    Circle(Point center, int radius) : center_(center), radius_(radius) {}

    void Draw(Canvas& canvas) const override { canvas.DrawEllipse(center_, radius_, radius_); }

private:
    Point center_;
    int radius_;
};
