#include <iostream>
#include <boost/asio.hpp>
#include <cstring>

#include "../include/Scalar.hpp"
#include "../generated/proto/cot.pb.h"

extern "C" {
#include "/home/arman/nanopb/pb_decode.h"
#include "/home/arman/nanopb/pb_encode.h"
}

using boost::asio::ip::tcp;

int main() {

    try {

        // -------- SERVER SECRET SHARE --------

        Scalar serverShare =
            Scalar::Random();

        std::cout
            << "Server multiplicative share:"
            << std::endl;

        std::cout
            << serverShare.ToHex()
            << std::endl;

        // -------- TCP SERVER --------

        boost::asio::io_context io_context;

        tcp::acceptor acceptor(
            io_context,
            tcp::endpoint(
                tcp::v4(),
                9000
            )
        );

        std::cout
            << "Server listening on port 9000..."
            << std::endl;

        tcp::socket socket(io_context);

        acceptor.accept(socket);

        std::cout
            << "Client connected!"
            << std::endl;

        uint8_t data[1024];

        boost::system::error_code error;

        // -------- RECEIVE CLIENT SHARE --------

        size_t length1 =
            socket.read_some(
                boost::asio::buffer(data),
                error
            );

        ScalarMessage scalarMsg =
            ScalarMessage_init_zero;

        pb_istream_t stream1 =
            pb_istream_from_buffer(
                data,
                length1
            );

        bool status1 =
            pb_decode(
                &stream1,
                ScalarMessage_fields,
                &scalarMsg
            );

        if (!status1) {

            std::cerr
                << "Scalar decode failed"
                << std::endl;

            return 1;
        }

        std::cout
            << "Received client share:"
            << std::endl;

        for (size_t i = 0;
             i < scalarMsg.value.size;
             i++) {

            printf(
                "%02x",
                scalarMsg.value.bytes[i]
            );
        }

        std::cout << std::endl;

        // -------- RECEIVE CHOICE --------

        size_t length2 =
            socket.read_some(
                boost::asio::buffer(data),
                error
            );

        ChoiceMessage choiceMsg =
            ChoiceMessage_init_zero;

        pb_istream_t stream2 =
            pb_istream_from_buffer(
                data,
                length2
            );

        bool status2 =
            pb_decode(
                &stream2,
                ChoiceMessage_fields,
                &choiceMsg
            );

        if (!status2) {

            std::cerr
                << "Choice decode failed"
                << std::endl;

            return 1;
        }

        std::cout
            << "Choice:"
            << std::endl;

        std::cout
            << choiceMsg.choice
            << std::endl;

        // -------- CORRELATED OT --------

        Scalar delta =
            Scalar::Random();

        Scalar m0 =
            Scalar::Random();

        Scalar m1 =
            m0.Add(delta);

        std::cout
            << "Delta:"
            << std::endl;

        std::cout
            << delta.ToHex()
            << std::endl;

        std::cout
            << "m0:"
            << std::endl;

        std::cout
            << m0.ToHex()
            << std::endl;

        std::cout
            << "m1:"
            << std::endl;

        std::cout
            << m1.ToHex()
            << std::endl;

        // -------- SERVER ADDITIVE SHARE --------

        Scalar additiveShare =
            Scalar::Random();

        std::cout
            << "Server additive share:"
            << std::endl;

        std::cout
            << additiveShare.ToHex()
            << std::endl;

        // -------- SEND OT MESSAGE --------

        OTMessage otMsg =
            OTMessage_init_zero;

        otMsg.m0.size = 32;

        memcpy(
            otMsg.m0.bytes,
            m0.Bytes(),
            32
        );

        otMsg.m1.size = 32;

        memcpy(
            otMsg.m1.bytes,
            m1.Bytes(),
            32
        );

        uint8_t outbuf[1024];

        pb_ostream_t ostream =
            pb_ostream_from_buffer(
                outbuf,
                sizeof(outbuf)
            );

        bool encode_status =
            pb_encode(
                &ostream,
                OTMessage_fields,
                &otMsg
            );

        if (!encode_status) {

            std::cerr
                << "Encode failed"
                << std::endl;

            return 1;
        }

        socket.write_some(
            boost::asio::buffer(
                outbuf,
                ostream.bytes_written
            )
        );
    }
    catch (std::exception &e) {

        std::cerr
            << e.what()
            << std::endl;
    }

    return 0;
}