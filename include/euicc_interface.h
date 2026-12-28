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

#ifndef EUICC_INTERFACE_H
#define EUICC_INTERFACE_H

#include <cstddef>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <utility>

// Convert one hexadecimal character to its numeric value (0..15).
constexpr uint8_t hexNibble(char c)
{
    if (c >= '0' && c <= '9')
        return static_cast<uint8_t>(c - '0');
    if (c >= 'a' && c <= 'f')
        return static_cast<uint8_t>(c - 'a' + 10);
    if (c >= 'A' && c <= 'F')
        return static_cast<uint8_t>(c - 'A' + 10);
    throw std::invalid_argument("Invalid hexadecimal digit");
}

// Decode a NUL-terminated, even-length hex string into target, which must
// provide strlen(src) / 2 bytes. Throws std::invalid_argument on invalid input.
inline void hexToBytes(const char* src, uint8_t* target)
{
    if (!src)
        throw std::invalid_argument("Null hexadecimal string");

    std::size_t len = 0;
    while (src[len] != '\0')
        ++len;
    if (len % 2 != 0)
        throw std::invalid_argument("Odd-length hexadecimal string");

    for (std::size_t i = 0; i < len; i += 2)
        target[i / 2] = static_cast<uint8_t>((hexNibble(src[i]) << 4) | hexNibble(src[i + 1]));
}

class EuiccInterface
{
public:
    using Ptr = std::unique_ptr<uint8_t>;
    using Uint8Ptr = std::pair<Ptr, size_t>;
    static Uint8Ptr make_uint8_ptr(uint8_t* ptr, size_t len) {
        return std::make_pair(std::unique_ptr<uint8_t>(ptr), len);
    }

    // The ID of the physical slot that this eUICC interface is mapped to.
    virtual int slotId() const = 0;

    // Quirk for drivers that need to drop the logical channel after a refresh command. If returns true, the LPA will call waitForRefresh, which will block until the driver is ready again
    virtual bool needsChannelDrop() = 0;
    virtual void setupRefresh() = 0;
    virtual void waitForRefresh() = 0;

    virtual int connect() = 0;
    virtual void disconnect() = 0;
    virtual int logicalChannelOpen(Uint8Ptr aid) = 0;
    virtual void logicalChannelClose(int channel) = 0;
    virtual Uint8Ptr transmit(Uint8Ptr data) = 0;
};

#endif
