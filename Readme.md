# COT / MTA Prototype using TCP, Protobuf, and secp256k1 Scalars

## Overview

This project implements a prototype framework for:

* Base Oblivious Transfer (OT)
* Correlated OT
* Multiplication-To-Additive (MTA) style workflow

using:

* C++
* Boost.Asio TCP networking
* nanopb protobuf serialization
* secp256k1-sized scalar arithmetic
* Node.js TypeScript client

The system demonstrates:

* client/server communication
* scalar serialization
* OT choice handling
* correlated message generation
* additive share workflow

---

# Technologies Used

## Server

* C++
* Boost.Asio
* nanopb
* Trezor Crypto Library
* CMake

## Client

* Node.js
* TypeScript
* protobufjs

---

# Project Structure

# Project Structure

```text
cot-project/
├── client/
│   ├── src/
│   │   └── main.ts
│   ├── package.json
│   └── tsconfig.json
│
├── server/
│   ├── build/
│   ├── generated/
│   ├── include/
│   │   └── Scalar.hpp
│   ├── src/
│   │   ├── main.cpp
│   │   └── Scalar.cpp
│   └── CMakeLists.txt
│
├── proto/
│   ├── cot.proto
│   └── cot.options
│
└── README.md
```

![File Structure](filestructure.png)
here is output and  iamge of server
![filestructure](filestructure.png)
```

---

# Features

## Implemented

* TCP client/server communication
* protobuf serialization
* secp256k1 scalar abstraction
* scalar modular arithmetic
* OT choice-bit protocol
* correlated OT structure
* additive-share workflow skeleton
* protobuf message transport

---

# Correlated OT Relation

The implementation uses correlated messages:

m_1 = m_0 + \Delta \pmod q

where:

* `m0` is a random scalar
* `Δ` is a sender correlation value
* `m1` is derived from `m0`

---

# MTA Goal

The workflow models additive-share conversion for secure multiplication:

\alpha + \beta = ab \pmod q

This is the basis of Multiplication-To-Additive conversion used in MPC systems.

---

# Build Instructions

## Server Dependencies

Install:

```bash
sudo apt update

sudo apt install -y \
    build-essential \
    cmake \
    libboost-all-dev \
    protobuf-compiler \
    libprotobuf-dev
```

Clone dependencies:

```bash
git clone https://github.com/trezor/trezor-crypto.git

git clone https://github.com/nanopb/nanopb.git
```

---

# Generate nanopb Files

```bash
cd ~/cot-project

protoc \
  --plugin=protoc-gen-nanopb=$HOME/nanopb/generator/protoc-gen-nanopb \
  --nanopb_out=server/generated \
  proto/cot.proto
```

---

# Build Server

```bash
cd ~/cot-project/server/build

rm -rf *

cmake ..

make
```

Expected:

```text
[100%] Built target server
```

---

# Build Client

```bash
cd ~/cot-project/client

npx tsc
```

---

# Run Instructions

## Start Server

```bash
cd ~/cot-project/server/build

./server
```

---

## Start Client

Open another terminal:

```bash
cd ~/cot-project/client

node src/main.js
```

---

# Example Output

## Server


![Server Output](server.png)

```text

Server listening on port 9000...
Client connected!

Received client share:
...

Choice:
1

Delta:
...

m0:
...

m1:
...
```

---

## Client
![client](client.png)
```text



Client multiplicative share:
...

Choice:
1

Connected to server

m0:
...

m1:
...

Selected OT message:
...

MTA conversion complete
```

---

# Current Status

## Completed

* Networking
* Serialization
* Scalar handling
* OT message flow
* Correlated OT structure
* MTA workflow skeleton

## Future Improvements

* Full cryptographic OT security
* Real elliptic-curve point operations
* Secure randomness
* Full Appendix A.3 implementation
* Production-safe protocol framing
* Formal verification/testing

---

# Notes

This implementation is a prototype intended for educational and research purposes.

The random generator used from Trezor Crypto emits the warning:

```text
NOT SUITABLE FOR PRODUCTION USE
```

Production systems should replace it with a cryptographically secure RNG.

---

# Author

Arman
## Disclaimer

This project is an educational prototype and is not production secure.