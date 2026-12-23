#include "geometry/geometry.hpp"

#include <cmath>
#include <stdexcept>

namespace geometry {

double distance(const Point& a, const Point& b) {
    const double dx = b.x - a.x;
    const double dy = b.y - a.y;
    return std::sqrt(dx * dx + dy * dy);
}

double polyline_length(const Point* points, int count) {
    if (count < 0) {
        throw std::invalid_argument("count cannot be negative");
    }
    if (count > 0 && points == nullptr) {
        throw std::invalid_argument("points cannot be null when count is positive");
    }

    double result = 0.0;
    for (int i = 1; i < count; ++i) {
        result += distance(points[i - 1], points[i]);
    }
    return result;
}

double rectangle_area(double width, double height) {
    if (width < 0.0 || height < 0.0) {
        throw std::invalid_argument("rectangle sides cannot be negative");
    }
    return width * height;
}

} 
