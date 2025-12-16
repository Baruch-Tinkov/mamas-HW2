
#include "LXCache.hpp"
#include <iostream>


LXCache::LXCache(unsigned size, unsigned assoc, unsigned cyc, unsigned bSize) :
    m_size(0),
    m_assoc(0),
    m_cyc(cyc),
    m_bSize(0),
    m_numOfSets(0),
    m_setStartingBit(0),
    m_tagStartingBit(0),
    m_setMask(0),
    m_tagMask(0),
    ways(nullptr),
    LRU(nullptr)
{
    //std::cout << "LXCache c'tor start" << std::endl; ///////////////////////////////
    m_size = 1U << size;
    m_assoc = 1U << assoc;
    m_bSize = 1U << bSize;
    unsigned m_numOfSetsLog = size - (bSize + assoc);

    //std::cout << "LXCache: m_numOfSetsLog: " << m_numOfSetsLog << std::endl; ///////////////////////////////

    m_numOfSets = 1U << m_numOfSetsLog;

    //std::cout << "LXCache: m_numOfSets: " << m_numOfSets << std::endl; ///////////////////////////////
    
    m_setStartingBit = bSize;
    m_tagStartingBit = m_numOfSetsLog + m_setStartingBit;
    m_setMask = createMask(m_setStartingBit, m_tagStartingBit - 1);
    m_tagMask = createMask(m_tagStartingBit, MAX_BIT);

    ways = new Way*[m_assoc];
    for (unsigned i = 0 ; i < m_assoc ; ++i) {
        ways[i] = new Way(m_numOfSets);
    }

    LRU = new unsigned*[m_numOfSets];
    for (unsigned i = 0 ; i < m_numOfSets ; ++i) {
        LRU[i] = new unsigned[m_assoc];
        unsigned k = 1;
        for (unsigned j = 0 ; j < m_assoc ; ++j) {   // Assign random LRU values from 1 to m_assoc
            LRU[i][j] = k++;
        }
    }
    //std::cout << "LXCache c'tor end" << std::endl; ///////////////////////////////
}


LXCache::~LXCache() {
    for (unsigned i = 0 ; i < m_assoc ; ++i) {
        delete ways[i];
    }
    delete[] ways;

    for (unsigned i = 0 ; i < m_numOfSets ; ++i) {
        delete LRU[i];
    }
    delete[] LRU;
}


unsigned LXCache::accessTime() const {
    return this->m_cyc;
}


void LXCache::updateLRU(unsigned long index, unsigned way) {
    unsigned previousPriority = LRU[index][way];

    for (unsigned i = 0 ; i < m_assoc ; ++i) {
        if (LRU[index][i] > previousPriority) {
            --LRU[index][i];
        }
    }

    LRU[index][way] = m_assoc;
}


unsigned LXCache::findLRUway(unsigned long index) {
    unsigned way = 0;
    for (way = 0 ; way < m_assoc ; ++way) {
        if (LRU[index][way] == MIN_LRU) {
            return way;
        }
    }
    return way;
}


void LXCache::read(unsigned long address, unsigned way) {
    unsigned long set = m_setMask & address;
    unsigned long index = set >> m_setStartingBit;

    this->updateLRU(index, way);
}


void LXCache::write(unsigned long address, unsigned way) {
    unsigned long set = m_setMask & address;
    unsigned long index = set >> m_setStartingBit;

    this->ways[way]->makeDirty(index);
    this->updateLRU(index, way);
}


int LXCache::find(unsigned long address) {
    unsigned long set = m_setMask & address;
    unsigned long index = set >> m_setStartingBit;
    unsigned long tag = m_tagMask & address;

    bool success = false;
    for (unsigned way = 0 ; way < m_assoc ; ++way) {
        success = ways[way]->find(index, tag);
        if (success) {
            return way;
        }
    }

    return -1;
}


Tag LXCache::insert(unsigned long address) {
    //unsigned long offset = createMask(0, m_setStartingBit - 1) & address;

    unsigned long set = m_setMask & address;
    unsigned long index = set >> m_setStartingBit;
    unsigned long tag = m_tagMask & address;

    for (unsigned way = 0 ; way < m_assoc ; ++way) { // first find an empty spot (or a way that already contains this tag)
        if (!(ways[way]->isValid(index)) || (ways[way]->getTag(index) == tag)) {    // No eviction can occur in this case
            this->updateLRU(index, way);
            Tag insertedTag = ways[way]->insert(index, tag);
            insertedTag.tag = address;
            return insertedTag;
        }
    }

    // Must evict LRU block
    unsigned LRUway = findLRUway(index);
    Tag evictedLRUtag = ways[LRUway]->insert(index, tag);
    this->updateLRU(index, LRUway);
    evictedLRUtag.tag = (evictedLRUtag.tag | set);
    return evictedLRUtag;
}


void LXCache::evict(unsigned long address) {
    unsigned long set = m_setMask & address;
    unsigned long index = set >> m_setStartingBit;
    unsigned long tag = m_tagMask & address;

    for (unsigned way = 0 ; way < m_assoc ; ++way) {
        if (ways[way]->isValid(index) && (ways[way]->getTag(index) == tag)) {
            ways[way]->invalidate(index);
            return;
        }
    }
}
