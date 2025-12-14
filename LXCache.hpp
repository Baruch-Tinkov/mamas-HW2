
#include "way.hpp"

class LXCache {
    unsigned m_size, m_assoc, m_cyc, m_bSize, m_tagsSize;
    unsigned m_setStartingBit, m_tagStartingBit;
    Way** ways;

    /* 
    @brief (m_tagsSize * m_assoc matrix). 
    LRU[i][j] represents how recently the block in the i-th set and j-th way was accessed. 
    The values of LRU range from 1 to m_assoc (the number of ways). The greater the value, the more recently used.
    */
    unsigned** LRU; 

public:
    LXCache(unsigned size, unsigned assoc, unsigned cyc, unsigned bSize);
    ~LXCache();

    unsigned accessTime() const;

    /*
    @param set The index of the address that was accessed
    @param way The way in which the address was accessed
    */
    void updateLRU(unsigned long set, unsigned long way);

    bool read(unsigned long address);

    void insert(unsigned long address);
};