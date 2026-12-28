/*
 * This file is part of LPAd (https://github.com/muhammad23012009/LPAd)
 * Copyright (c) 2026 Muhammad Asif  <thevancedgamer@mentallysanemainliners.org>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, version 3.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include <euicc_interface.h>

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <stdexcept>

namespace {

int g_failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

void testHexNibble()
{
    for (int i = 0; i < 10; ++i)
        CHECK(hexNibble(static_cast<char>('0' + i)) == i);
    for (int i = 0; i < 6; ++i) {
        CHECK(hexNibble(static_cast<char>('a' + i)) == 10 + i);
        CHECK(hexNibble(static_cast<char>('A' + i)) == 10 + i);
    }

    bool threw = false;
    try {
        (void)hexNibble('g');
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    CHECK(threw);
}

void testDecodeValid()
{
    uint8_t out[5] = {0xaa, 0xaa, 0xaa, 0xaa, 0xcc};
    hexToBytes("00ff9AaF", out);
    const uint8_t expected[] = {0x00, 0xff, 0x9a, 0xaf};
    CHECK(std::memcmp(out, expected, sizeof(expected)) == 0);
    CHECK(out[4] == 0xcc);
}

void testDecodeEmpty()
{
    uint8_t canary = 0x5a;
    hexToBytes("", &canary);
    CHECK(canary == 0x5a);
}

void testDecodeInvalid()
{
    uint8_t out[4] = {};
    const char* cases[] = {"abc", "0g", "zz", ":", "00 "};
    for (const char* input : cases) {
        bool threw = false;
        try {
            hexToBytes(input, out);
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        CHECK(threw);
    }

    bool threw = false;
    try {
        hexToBytes(nullptr, out);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    CHECK(threw);
}

void testRoundTrip()
{
    uint8_t original[256];
    char hex[sizeof(original) * 2 + 1];
    uint8_t decoded[sizeof(original)];
    const char digits[] = "0123456789abcdef";

    for (std::size_t i = 0; i < sizeof(original); ++i) {
        original[i] = static_cast<uint8_t>(i);
        hex[2 * i] = digits[original[i] >> 4];
        hex[2 * i + 1] = digits[original[i] & 0x0f];
    }
    hex[sizeof(hex) - 1] = '\0';

    hexToBytes(hex, decoded);
    CHECK(std::memcmp(original, decoded, sizeof(original)) == 0);
}

} // namespace

int main()
{
    testHexNibble();
    testDecodeValid();
    testDecodeEmpty();
    testDecodeInvalid();
    testRoundTrip();

    if (g_failures != 0) {
        std::fprintf(stderr, "%d check(s) failed\n", g_failures);
        return 1;
    }
    std::puts("hex_test: all checks passed");
    return 0;
}
