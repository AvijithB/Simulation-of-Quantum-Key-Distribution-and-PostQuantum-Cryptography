#ifndef UTILS_H
#define UTILS_H

#include <vector>
#include <string>

std::vector<unsigned char> derive_bytes_from_bits_SHA256(const std::vector<int>& bits, size_t out_len);
std::vector<unsigned char> xor_bytes(const std::vector<unsigned char>& a, const std::vector<unsigned char>& b);
std::string bytes_to_hex(const std::vector<unsigned char>& data);

#endif
