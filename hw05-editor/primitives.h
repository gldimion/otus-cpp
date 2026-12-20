#pragma once

#include <iostream>

struct Point {
    int x;
    int y;
};

// graphic primitive of a vector document, drawn polymorphically
class Primitive {
public:
    virtual ~Primitive() = default;
    virtual void Draw() const = 0;
};

class Line : public Primitive {
public:
    Line(Point from, Point to) : from_(from), to_(to) {}

    void Draw() const override {
        std::cout << "draw line (" << from_.x << ", " << from_.y << ") - (" << to_.x << ", "
                  << to_.y << ")\n";
    }

private:
    Point from_;
    Point to_;
};

class Rectangle : public Primitive {
public:
    Rectangle(Point corner, int width, int height)
        : corner_(corner), width_(width), height_(height) {}

    void Draw() const override {
        std::cout << "draw rectangle at (" << corner_.x << ", " << corner_.y << ") " << width_
                  << " x " << height_ << '\n';
    }

private:
    Point corner_;
    int width_;
    int height_;
};

class Circle : public Primitive {
public:
    Circle(Point center, int radius) : center_(center), radius_(radius) {}

    void Draw() const override {
        std::cout << "draw circle at (" << center_.x << ", " << center_.y << ") radius " << radius_
                  << '\n';
    }

private:
    Point center_;
    int radius_;
};
