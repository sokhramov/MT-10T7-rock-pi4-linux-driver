#ifndef conf_table_HPP
#define conf_table_HPP

static const char table[] = {
    0b11101110, // 0
    0b01100000, // 1
    0b00101111, // 2
    0b01101101, // 3
    0b11100001, // 4
    0b11001101, // 5
    0b11001111, // 6
    0b01101000, // 7
    0b11101111, // 8
    0b11101101, // 9

    0b00000000, // Padding
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,

    0b11101011, // A
    0b11101111, // B - same as 8
    0b10001110, // C
    0b11101110, // D - same as 0
    0b10001111, // E
    0b10001011, // F
    0b11001110, // G
    0b11100011, // H
    0b10000010, // I
    0b01100100, // J
    0b11100011, // K - same as H
    0b10000110, // L
    0b00000000, // M - invalid
    0b01000011, // N - lowercase
    0b11101110, // O - same as 0
    0b10101011, // P
    0b11101001, // Q - lowercase
    0b00000011, // R - lowercase
    0b11001101, // S - same as 5
    0b10000111, // T - lowercase
    0b11100110, // U
    0b11100110, // V - same as U
    0b00000000, // W - invalid
    0b11100011, // X - same as H
    0b11100101, // Y
    0b00101111, // Z - same as 2 // 0x5A

    0b00000000, // Padding
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,

    0b11101011, // a - same as A
    0b11000111, // b
    0b00000111, // c
    0b01100111, // d
    0b10101111, // e
    0b10001011, // f - same as F
    0b11101101, // g
    0b11000011, // h
    0b10000010, // i - same as I
    0b01100100, // j - same as J
    0b11100011, // K - same as H
    0b10000110, // l - same as L
    0b00000000, // m - invalid
    0b01000011, // n
    0b01000111, // o
    0b10101011, // p - same as P
    0b11101001, // q
    0b00000011, // r
    0b11001101, // s - same as 5
    0b10000111, // t
    0b01000110, // u
    0b01000110, // v - same as u
    0b00000000, // w - invalid
    0b00000000, // x - invalid
    0b11100101, // y - same as Y
    0b00101111, // z - same as Z

    // 0b00010000, // .
};

#endif // conf_table_HPP
