#ifndef CRYPTO_KEYS_H
#define CRYPTO_KEYS_H

#include <QByteArray>

// Keep these private and secure!
// Ideally, load from secure storage or environment variables.

const QByteArray AES_KEY = QByteArray::fromHex("00112233445566778899aabbccddeeff");
const QByteArray AES_IV  = QByteArray::fromHex("0102030405060708090a0b0c0d0e0f10");

#endif // CRYPTO_KEYS_H
