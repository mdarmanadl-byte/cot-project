#ifndef POINT_HPP
#define POINT_HPP

#include <string>
#include <stdint.h>

#include "Scalar.hpp"

extern "C" {
#include "ecdsa.h"
}

class Point {

private:

    curve_point point;

public:

    Point();

    static Point GeneratorMultiply(const Scalar& scalar);

    std::string ToHex() const;
};

#endif
