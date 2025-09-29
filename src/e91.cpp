#include "e91.h"
#include <cstdlib>
#include <ctime>
#include <vector>

int randomBitE91() {
    return rand() % 2;
}

char randomBasisE91() {
    char bases[3] = {'Z', 'X', 'Y'};
    return bases[rand() % 3];
}

int simulateEntangledOutcome(char /*aliceBasis*/, char /*bobBasis*/) {
    return randomBitE91();
}

std::vector<int> run_e91_and_get_sifted(int n) {
    std::vector<char> aliceBases(n), bobBases(n);
    std::vector<int> aliceResults(n), bobResults(n);

    for (int i = 0; i < n; ++i) {
        aliceBases[i] = randomBasisE91();
        bobBases[i]   = randomBasisE91();

        int sharedBit = randomBitE91();
        if (aliceBases[i] == bobBases[i]) {
            aliceResults[i] = sharedBit;
            bobResults[i]   = sharedBit;
        } else {
            aliceResults[i] = sharedBit;
            bobResults[i]   = simulateEntangledOutcome(aliceBases[i], bobBases[i]);
        }
    }

    std::vector<int> siftedKey;
    for (int i = 0; i < n; ++i) {
        if (aliceBases[i] == bobBases[i]) {
            siftedKey.push_back(aliceResults[i]);
        }
    }
    return siftedKey;
}
