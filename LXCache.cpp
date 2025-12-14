
#include "LXCache.hpp"
#include "calculations.hpp"

LXCache::LXCache(unsigned size, unsigned assoc, unsigned cyc, unsigned bSize) :
    m_size(size),
    m_assoc(assoc),
    m_cyc(cyc),
    m_bSize(bSize),
    m_tagsSize(0),
    m_setStartingBit(0),
    m_tagStartingBit(0),
    ways(nullptr),
    LRU(nullptr)
{
    m_tagsSize = m_size / (m_bSize * m_assoc);
    m_setStartingBit = log2(m_bSize);
    m_tagStartingBit = log2(m_tagsSize) + m_setStartingBit;

    ways = new Way*[m_assoc];
    for (int i = 0 ; i < m_assoc ; ++i) {
        ways[i] = new Way(m_tagsSize);
    }

    LRU = new unsigned*[m_tagsSize];
    for (int i = 0 ; i < m_tagsSize ; ++i) {
        LRU[i] = new unsigned(m_assoc);
        for (int j = 0 ; j < m_assoc ; ++j) {   // Assign random LRU values from 1 to m_assoc
            unsigned k = 1;
            LRU[i][j] = k++;
        }
    }
}


LXCache::~LXCache() {
    for (int i = 0 ; i < m_assoc ; ++i) {
        delete ways[i];
    }
    delete[] ways;

    for (int i = 0 ; i < m_tagsSize ; ++i) {
        delete LRU[i];
    }
    delete[] LRU;
}


unsigned LXCache::accessTime() const {
    return this->m_cyc;
}


void LXCache::updateLRU(unsigned long set, unsigned long way) {
    unsigned previousPriority = LRU[set][way];

    for (int i = 0 ; i < m_assoc ; ++i) {
        if (LRU[set][i] > previousPriority) {
            --LRU[set][i];
        }
    }

    LRU[set][way] = m_assoc;
}


unsigned long LXCache::evictLRU(unsigned long set, unsigned& way) {
    unsigned long tagToEvict = 0;

    for (way = 0 ; way < m_assoc ; ++way) {
        if (LRU[set][way] == MIN_LRU) {
            tagToEvict = ways[way]->getTag(set);
            ways[way]->invalidate(set);
            return tagToEvict;
        }
    }
}


bool LXCache::read(unsigned long address) {
    unsigned long set = (createMask(m_tagStartingBit) & address) >> m_setStartingBit;
    unsigned long tag = address >> m_tagStartingBit;

    bool success = false;
    for (unsigned way = 0 ; way < m_assoc ; ++way) {
        success = ways[way]->read(set, tag);
        if (success) {
            this->updateLRU(set, way);
            break;
        }
    }

    return success;
}


unsigned long LXCache::insert(unsigned long address) {
    unsigned long set = (createMask(m_tagStartingBit) & address) >> m_setStartingBit;
    unsigned long tag = address >> m_tagStartingBit;

    for (int way = 0 ; way < m_assoc ; ++way) {
        if (!(ways[way]->isValid(set)) || (ways[way]->getTag(set) == tag)) {
            ways[way]->insert(set, tag);
            this->updateLRU(set, way);
            return;
        }
    }

    unsigned LRUway;
    unsigned long tagToEvict = this->evictLRU(set, LRUway);
    ways[LRUway]->insert(set, tag);
    this->updateLRU(set, LRUway);

    return tagToEvict; // THIS IS INCORRECT BECAUSE L1 TAGS AREN'T EQUAL TO L2 TAGS. 
}