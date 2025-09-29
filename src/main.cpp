#include "e91.h"
#include "kyber_hybrid.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

int main(int argc, char** argv) {
    srand((unsigned int)time(nullptr));

    int trials = 1000;
    if (argc > 1) {
        trials = std::atoi(argv[1]);
        if (trials <= 0) trials = 1000;
    }

    auto sifted = run_e91_and_get_sifted(trials);
    std::cout << "Total trials: " << trials 
              << " | Sifted key length: " << sifted.size() << "\n";

    if (!kyber_hybrid_demo(sifted)) {
        std::cerr << "Hybrid demo failed\n";
        return 1;
    }
    return 0;
}
