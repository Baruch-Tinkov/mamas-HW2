
#include "cache.hpp"

Cache::Cache(   unsigned l1size, unsigned l1assoc, unsigned l1cyc,
                unsigned l2size, unsigned l2assoc, unsigned l2cyc,
                unsigned wralloc, unsigned memcyc, unsigned bsize) :
    L1Size(l1size),
    L1Assoc(l1assoc),
    L1Cyc(l1cyc),
    L2Size(l2size),
    L2Assoc(l2assoc),
    L2Cyc(l2cyc),
    WrAlloc(wralloc),
    memCyc(memcyc),
    BSize(bsize)

{
    L1Cache(),
    L2Cache()
}



void Cache::read(unsigned long address, unsigned& accTime, unsigned& L1Miss, unsigned& L2Miss) {
    accTime += this->L1Cache.accessTime();
    if (this->L1Cache.read(address)) {
        return;
    }

    ++L1Miss;   // will reach here only if L1 missed
    accTime += this->L2Cache.accessTime();  
    if (this->L2Cache.read(address)) {  
        this->L1Cache.insert(address);  // If we got a miss in L1 but a hit in L2
        return;
    } 

    ++L2Miss;   // will reach here only if L2 missed as well
    accTime += this->memCyc;
    this->L2Cache.insert(address);
    this->L1Cache.insert(address);
    return;
}