const net = require("net");
const crypto = require("crypto");
const protobuf = require("protobufjs");

async function main() {

    const root =
        await protobuf.load("../proto/cot.proto");

    const ScalarMessage =
        root.lookupType("ScalarMessage");

    const ChoiceMessage =
        root.lookupType("ChoiceMessage");

    const OTMessage =
        root.lookupType("OTMessage");

    // -------- CLIENT SHARE --------

    const clientShare =
        crypto.randomBytes(32);

    console.log(
        "Client multiplicative share:"
    );

    console.log(
        clientShare.toString("hex")
    );

    // -------- CHOICE --------

    const choice: number = 1;

    console.log("Choice:");
    console.log(choice);

    // -------- ENCODE --------

    const scalarPayload =
        ScalarMessage.encode({
            value: clientShare
        }).finish();

    const choicePayload =
        ChoiceMessage.encode({
            choice: choice
        }).finish();

    // -------- TCP --------

    const client =
        new net.Socket();

    client.connect(
        9000,
        "127.0.0.1",
        () => {

            console.log(
                "Connected to server"
            );

            client.write(
                scalarPayload
            );

            setTimeout(() => {

                client.write(
                    choicePayload
                );

            }, 500);
        }
    );

    // -------- RECEIVE OT --------

    client.on(
        "data",
        (data: Buffer) => {

            const msg =
                OTMessage.decode(data);

            const m0 =
                Buffer.from(msg.m0);

            const m1 =
                Buffer.from(msg.m1);

            console.log("m0:");
            console.log(
                m0.toString("hex")
            );

            console.log("m1:");
            console.log(
                m1.toString("hex")
            );

            const selected =
                choice === 0
                    ? m0
                    : m1;

            console.log(
                "Selected OT message:"
            );

            console.log(
                selected.toString("hex")
            );

            // -------- CLIENT ADDITIVE SHARE --------

            const additiveShare =
                crypto.randomBytes(32);

            console.log(
                "Client additive share:"
            );

            console.log(
                additiveShare.toString("hex")
            );

            console.log(
                "MTA conversion complete"
            );

            client.end();
        }
    );

    client.on(
        "close",
        () => {

            console.log(
                "Connection closed"
            );
        }
    );

    client.on(
        "error",
        (err: Error) => {

            console.error(
                err.message
            );
        }
    );
}

main();