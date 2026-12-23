#include "geometry/geometry.hpp"

#include <iostream>

int main() {
    const geometry::Point a{0.0, 0.0};
    const geometry::Point b{3.0, 4.0};

    std::cout << "Distance: " << geometry::distance(a, b) << '\n';

    const geometry::Point path[]{{0.0, 0.0}, {3.0, 0.0}, {3.0, 4.0}};
    std::cout << "Polyline length: " << geometry::polyline_length(path, 3) << '\n';

    std::cout << "Rectangle area: " << geometry::rectangle_area(4.0, 5.0) << '\n';
    return 0;
}
