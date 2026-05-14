cmake_minimum_required(VERSION 3.10)

project(COTServer)

set(CMAKE_CXX_STANDARD 17)

include_directories(
    include
    generated
    /home/arman/nanopb
    /home/arman/trezor-crypto
)

add_executable(server

    src/main.cpp
    src/Scalar.cpp

    generated/proto/cot.pb.c

    /home/arman/trezor-crypto/rand.c
    /home/arman/trezor-crypto/bignum.c
    /home/arman/trezor-crypto/secp256k1.c
    /home/arman/trezor-crypto/memzero.c

    /home/arman/nanopb/pb_common.c
    /home/arman/nanopb/pb_decode.c
    /home/arman/nanopb/pb_encode.c
)

target_link_libraries(server pthread)