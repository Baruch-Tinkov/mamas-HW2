#ifndef CALCULATIONS.HPP
#define CALCULATIONS.HPP

inline unsigned log2(unsigned long n) {
    unsigned answer = 0;
    while (n > 1) {
        n >> 1;
        ++answer;
    }
    return answer;
}

inline unsigned long createMask(unsigned n) {
    return (1UL << n) - 1;
}

#endif // CALCULATIONS.HPP
