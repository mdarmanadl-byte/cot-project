#ifndef SCALAR_HPP
#define SCALAR_HPP

#include <string>
#include <stdint.h>

extern "C" {
#include "bignum.h"
}

class Scalar {

private:

    uint8_t data[32];

public:

    Scalar();

    static Scalar Random();

    static Scalar FromBytes(const uint8_t* bytes);

    std::string ToHex() const;

    const uint8_t* Bytes() const;

    Scalar Add(const Scalar& other) const;

    Scalar Sub(const Scalar& other) const;

    Scalar Mul(const Scalar& other) const;
};

#endif