
#include "LXCache.hpp"

class Cache {
    unsigned L1Size, L1Assoc, L1Cyc;
    unsigned L2Size, L2Assoc, L2Cyc;
    unsigned WrAlloc, memCyc, BSize;

    LXCache L1Cache;
    LXCache L2Cache;

public:
    Cache(  unsigned l1size, unsigned l1assoc, unsigned l1cyc,
            unsigned l2size, unsigned l2assoc, unsigned l2cyc,
            unsigned wralloc, unsigned memcyc, unsigned bsize);

    
    void read(unsigned long address, unsigned& accTime, unsigned& L1Miss, unsigned& L2Miss);
    double write(unsigned long address);
};