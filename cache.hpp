
#include "LXCache.hpp"

#define WRITE_NO_ALLOC 0

class Cache {
    unsigned L1Size, L1Assoc, L1Cyc;
    unsigned L2Size, L2Assoc, L2Cyc;
    unsigned WrAlloc, memCyc, BSize;

    LXCache L1Cache;
    LXCache L2Cache;

    void writeNoAlloc(unsigned long address, unsigned& accTime, unsigned& L1AccessCounter, unsigned& L1MissCounter, unsigned& L2AccessCounter, unsigned& L2MissCounter);
    void writeAlloc(unsigned long address, unsigned& accTime, unsigned& L1AccessCounter, unsigned& L1MissCounter, unsigned& L2AccessCounter, unsigned& L2MissCounter);
    
public:
    Cache(  unsigned l1size, unsigned l1assoc, unsigned l1cyc,
            unsigned l2size, unsigned l2assoc, unsigned l2cyc,
            unsigned wralloc, unsigned memcyc, unsigned bsize);

    /*
    @param address The address to read.
    @param accTime How long it took to read the address. Will be modified by this method.
    @param L1Miss Number of L1 misses when reading.
    @param L2Miss Number of L2 misses when reading.
    @return The return values will be stored in accTime, L1Miss and L2Miss.
    */
    void read(unsigned long address, unsigned& accTime, unsigned& L1AccessCounter, unsigned& L1MissCounter, unsigned& L2AccessCounter, unsigned& L2MissCounter);
    
    /*
    @param address The address to write to.
    @param accTime How long it took to write to the address. Will be modified by this method.
    @param L1Miss Number of L1 misses when writing.
    @param L2Miss Number of L2 misses when writing.
    @return The return values will be stored in accTime, L1Miss and L2Miss.
    */
    void write(unsigned long address, unsigned& accTime, unsigned& L1AccessCounter, unsigned& L1MissCounter, unsigned& L2AccessCounter, unsigned& L2MissCounter);
};