#include "../include/Point.hpp"

extern "C" {
#include "secp256k1.h"
#include "ecdsa.h"
}

#include <sstream>
#include <iomanip>

Point::Point() {

    point_set_infinity(&point);
}

Point Point::GeneratorMultiply(const Scalar& scalar) {

    Point p;

    bignum256 k;

    bn_read_be(scalar.Bytes(), &k);

    point_multiply(
        &secp256k1,
        &k,
        &secp256k1.G,
        &p.point
    );

    return p;
}

std::string Point::ToHex() const {

    uint8_t compressed[33];

    compress_coords(&point, compressed);

    std::stringstream ss;

    for (int i = 0; i < 33; i++) {

        ss << std::hex
           << std::setw(2)
           << std::setfill('0')
           << (int)compressed[i];
    }

    return ss.str();
}