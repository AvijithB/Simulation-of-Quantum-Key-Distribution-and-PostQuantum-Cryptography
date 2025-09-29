#include "kyber_hybrid.h"
#include "utils.h"
#include <oqs/oqs.h>
#include <iostream>

bool kyber_hybrid_demo(const std::vector<int>& sifted_bits) {
    OQS_init();  // initialize liboqs


    const char *kem_name = "Kyber512";
    OQS_KEM *kem = OQS_KEM_new(kem_name);
    if (kem == nullptr) {
        std::cerr << "OQS_KEM_new failed\n";
        return false;
    }

    std::vector<unsigned char> pk(kem->length_public_key);
    std::vector<unsigned char> sk(kem->length_secret_key);

    if (OQS_SUCCESS != OQS_KEM_keypair(kem, pk.data(), sk.data())) {
        std::cerr << "OQS_KEM_keypair failed\n";
        return false;
    }

    std::vector<unsigned char> ciphertext(kem->length_ciphertext);
    std::vector<unsigned char> shared_secret_bob(kem->length_shared_secret);

    if (OQS_SUCCESS != OQS_KEM_encaps(kem, ciphertext.data(), shared_secret_bob.data(), pk.data())) {
        std::cerr << "OQS_KEM_encaps failed\n";
        return false;
    }

    std::vector<unsigned char> shared_secret_alice(kem->length_shared_secret);
    if (OQS_SUCCESS != OQS_KEM_decaps(kem, shared_secret_alice.data(), ciphertext.data(), sk.data())) {
        std::cerr << "OQS_KEM_decaps failed\n";
        return false;
    }

    if (shared_secret_alice != shared_secret_bob) {
        std::cerr << "Shared secrets do not match\n";
        return false;
    }

    auto e91_bytes = derive_bytes_from_bits_SHA256(sifted_bits, kem->length_shared_secret);
    auto final_key = xor_bytes(e91_bytes, shared_secret_alice);

    std::cout << "------ E91 + Kyber Hybrid ------\n";
    std::cout << "Sifted key bits: " << sifted_bits.size() << "\n";
    std::cout << "Final hybrid key (hex, truncated): " 
              << bytes_to_hex(final_key).substr(0, 64) << "\n";
    std::cout << "-------------------------------\n";

    OQS_KEM_free(kem);
    OQS_destroy();
    return true;
}
