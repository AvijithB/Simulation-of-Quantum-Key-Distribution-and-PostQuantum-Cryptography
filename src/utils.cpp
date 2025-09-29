#include "utils.h"
#include <openssl/sha.h>
#include <sstream>
#include <iomanip>

std::vector<unsigned char> derive_bytes_from_bits_SHA256(const std::vector<int>& bits, size_t out_len) {
    size_t nbits = bits.size();
    size_t nbytes = (nbits + 7) / 8;
    std::vector<unsigned char> packed(nbytes, 0);
    for (size_t i = 0; i < nbits; ++i) {
        if (bits[i]) {
            packed[i / 8] |= (1 << (7 - (i % 8)));
        }
    }

    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(packed.data(), packed.size(), hash);

    std::vector<unsigned char> out;
    while (out.size() < out_len) {
        size_t to_copy = std::min((size_t)SHA256_DIGEST_LENGTH, out_len - out.size());
        out.insert(out.end(), hash, hash + to_copy);
        SHA256(hash, SHA256_DIGEST_LENGTH, hash);
    }
    return out;
}

std::vector<unsigned char> xor_bytes(const std::vector<unsigned char>& a, const std::vector<unsigned char>& b) {
    size_t n = std::min(a.size(), b.size());
    std::vector<unsigned char> r(n);
    for (size_t i = 0; i < n; ++i) r[i] = a[i] ^ b[i];
    return r;
}

std::string bytes_to_hex(const std::vector<unsigned char>& data) {
    std::ostringstream oss;
    for (unsigned char c : data) {
        oss << std::hex << std::setw(2) << std::setfill('0') << (int)c;
    }
    return oss.str();
}
