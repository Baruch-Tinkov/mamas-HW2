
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
    BSize(bsize),
    L1Cache(l1size, l1assoc, l1cyc, bsize),
    L2Cache(l2size, l2assoc, l2cyc, bsize)
{}


void Cache::read(unsigned long address, unsigned& accTime, unsigned& L1AccessCounter, unsigned& L1MissCounter, unsigned& L2AccessCounter, unsigned& L2MissCounter) {

    accTime += this->L1Cache.accessTime();
    ++L1AccessCounter;

    int way = this->L1Cache.find(address);

    if (way >= 0) { // L1 hit
        this->L1Cache.read(address, way);
        return;
    }

    ++L1MissCounter;   // will reach here only if L1 missed
    accTime += this->L2Cache.accessTime();
    ++L2AccessCounter;

    Tag evictedBlock;
    way = this->L2Cache.find(address);

    if (way >= 0) {  // L1 miss && L2 hit
        this->L2Cache.read(address, way);
        evictedBlock = this->L1Cache.insert(address);
        if ((evictedBlock.tag != address) && evictedBlock.dirty) {   // eviction of a dirty block occured in L1 
            this->L2Cache.write(evictedBlock.tag, this->L2Cache.find(evictedBlock.tag));
        }
        return;
    } 

    ++L2MissCounter;   // L1 miss && L2 miss
    accTime += this->memCyc;

    evictedBlock = this->L2Cache.insert(address);

    if (evictedBlock.tag != address) {   // eviction occured in L2
        this->L1Cache.evict(evictedBlock.tag);
    }

    evictedBlock = this->L1Cache.insert(address);

    if ((evictedBlock.tag != address) && evictedBlock.dirty) {   // eviction of a dirty block occured in L2 
        this->L2Cache.write(evictedBlock.tag, this->L2Cache.find(evictedBlock.tag));
    }
    return;
}


void Cache::write(unsigned long address, unsigned& accTime, unsigned& L1AccessCounter, unsigned& L1MissCounter, unsigned& L2AccessCounter, unsigned& L2MissCounter) {
    if (WrAlloc == WRITE_NO_ALLOC) {
        Cache::writeNoAlloc(address, accTime, L1AccessCounter, L1MissCounter, L2AccessCounter, L2MissCounter);
    } else {
        Cache::writeAlloc(address, accTime, L1AccessCounter, L1MissCounter, L2AccessCounter, L2MissCounter);
    }
}


void Cache::writeNoAlloc(unsigned long address, unsigned& accTime, unsigned& L1AccessCounter, unsigned& L1MissCounter, unsigned& L2AccessCounter, unsigned& L2MissCounter) {
    
    accTime += this->L1Cache.accessTime();
    ++L1AccessCounter;

    int way = this->L1Cache.find(address);

    if (way >= 0) { // L1 hit
        this->L1Cache.write(address, way);
        return;
    }

    ++L1MissCounter;
    accTime += this->L2Cache.accessTime();
    ++L2AccessCounter;

    way = this->L2Cache.find(address);

    if (way >= 0) {  // L1 miss && L2 hit
        this->L2Cache.write(address, way);
        return;
    }

    ++L2MissCounter;   // L1 miss && L2 miss
    accTime += this->memCyc;
}


void Cache::writeAlloc(unsigned long address, unsigned& accTime, unsigned& L1AccessCounter, unsigned& L1MissCounter, unsigned& L2AccessCounter, unsigned& L2MissCounter) {
    
    accTime += this->L1Cache.accessTime();
    ++L1AccessCounter;

    int way = this->L1Cache.find(address);

    if (way >= 0) { // L1 hit
        this->L1Cache.write(address, way);
        return;
    }

    ++L1MissCounter;
    accTime += this->L2Cache.accessTime();
    ++L2AccessCounter;

    Tag evictedBlock;
    way = this->L2Cache.find(address);

    if (way >= 0) { // L1 miss && L2 hit
        
        this->L2Cache.read(address, way);
        evictedBlock = L1Cache.insert(address); 

        if ((evictedBlock.tag != address) && evictedBlock.dirty) {  // eviction of a dirty block occured in L1
            way = this->L2Cache.find(evictedBlock.tag);
            this->L2Cache.write(evictedBlock.tag, way);
        }

        way = this->L1Cache.find(address);
        this->L1Cache.write(address, way);
        return;
    }

    ++L2MissCounter;   // L1 miss && L2 miss
    accTime += this->memCyc;

    evictedBlock = this->L2Cache.insert(address);

    if (evictedBlock.tag != address) {   // eviction occured in L2
        this->L1Cache.evict(evictedBlock.tag);   // also need to evict from L1 due to inclusion
    }

    evictedBlock = this->L1Cache.insert(address);

    if ((evictedBlock.tag != address) && evictedBlock.dirty) {  // eviction of a dirty block occured in L1
        way = this->L2Cache.find(evictedBlock.tag);
        this->L2Cache.write(evictedBlock.tag, way);
    }

    way = this->L1Cache.find(address);
    this->L1Cache.write(address, way);
}
