#ifndef E91_H
#define E91_H

#include <vector>

int randomBitE91();
char randomBasisE91();
int simulateEntangledOutcome(char aliceBasis, char bobBasis);
std::vector<int> run_e91_and_get_sifted(int n);

#endif
