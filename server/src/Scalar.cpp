#include "../include/Scalar.hpp"

extern "C" {
#include "rand.h"
#include "secp256k1.h"
}

#include <sstream>
#include <iomanip>
#include <cstring>

Scalar::Scalar() {

    memset(data, 0, 32);
}

Scalar Scalar::Random() {

    Scalar s;

    for (int i = 0; i < 32; i += 4) {

        uint32_t r = random32();

        s.data[i]     = (r >> 24) & 0xFF;
        s.data[i + 1] = (r >> 16) & 0xFF;
        s.data[i + 2] = (r >> 8) & 0xFF;
        s.data[i + 3] = r & 0xFF;
    }

    return s;
}

Scalar Scalar::FromBytes(const uint8_t* bytes) {

    Scalar s;

    memcpy(s.data, bytes, 32);

    return s;
}

std::string Scalar::ToHex() const {

    std::stringstream ss;

    for (int i = 0; i < 32; i++) {

        ss << std::hex
           << std::setw(2)
           << std::setfill('0')
           << (int)data[i];
    }

    return ss.str();
}

const uint8_t* Scalar::Bytes() const {

    return data;
}

Scalar Scalar::Add(const Scalar& other) const {

    bignum256 a;
    bignum256 b;

    bn_read_be(data, &a);
    bn_read_be(other.data, &b);

    bn_addmod(&a, &b, &secp256k1.order);

    uint8_t out[32];

    bn_write_be(&a, out);

    return Scalar::FromBytes(out);
}

Scalar Scalar::Sub(const Scalar& other) const {

    bignum256 a;
    bignum256 b;
    bignum256 result;

    bn_read_be(data, &a);
    bn_read_be(other.data, &b);

    bn_subtractmod(
        &a,
        &b,
        &result,
        &secp256k1.order
    );

    uint8_t out[32];

    bn_write_be(&result, out);

    return Scalar::FromBytes(out);
}

Scalar Scalar::Mul(const Scalar& other) const {

    bignum256 a;
    bignum256 b;

    bn_read_be(data, &a);
    bn_read_be(other.data, &b);

    bn_multiply(&a, &b, &secp256k1.order);

    uint8_t out[32];

    bn_write_be(&a, out);

    return Scalar::FromBytes(out);
}