
#include "way.hpp"

#define MIN_LRU 1
#define MAX_BIT 31

class LXCache {
    unsigned m_size, m_assoc, m_cyc, m_bSize, m_numOfSets;
    unsigned m_setStartingBit, m_tagStartingBit;
    unsigned long m_setMask, m_tagMask;
    Way** ways;

    /* 
    @brief (m_tagsSize * m_assoc matrix). 
    LRU[i][j] represents how recently the block in the i-th set and j-th way was accessed. 
    The values of LRU range from 1 to m_assoc (the number of ways). The greater the value, the more recently used.
    */
    unsigned** LRU; 

    /*
    @param index The index of the address that was accessed (normalized set bits).
    @param way The way in which the address was accessed.
    */
    void updateLRU(unsigned long index, unsigned way);

    unsigned findLRUway(unsigned long index);

    static unsigned long createMask(unsigned lowBit, unsigned highBit) {
        unsigned long temp = (1UL << (highBit - lowBit + 1)) - 1;
        return (temp << lowBit);
    }

public:
    LXCache(unsigned size, unsigned assoc, unsigned cyc, unsigned bSize);

    ~LXCache();

    unsigned accessTime() const;

    /*
    @brief This method assumes that address exists in the given way, and updates the LRU accordingly. Use the 'find' method to make sure that address exists first.
    If it does not exist, use the 'insert' method instead.
    @param address Address to read.
    @param way The way in address is located.
    */
    void read(unsigned long address, unsigned way);

    /*
    @brief This method assumes that address exists in the given way, and updates the LRU and dirty flag accordingly. Use the 'find' method to make sure that address exists first.
    If it does not exist, use the 'insert' method instead.
    @param address Address to write to..
    @param way The way in address is located.
    */
    void write(unsigned long address, unsigned way);

    /*
    @param address Address to find in cache.
    @returns The way in which the address was found. If the way wasn't found, returns -1.
    */
    int find(unsigned long address);

    /*
    @brief Successful insertion updates the LRU.
    @param address Address of the data to add to this cache level.
    @returns Modified Tag struct. If no eviction occured, Tag::tag will match the address passed to this method. If an eviction did occur, Tag::tag will contain the tag+set bits of the evicted block.
    */
    Tag insert(unsigned long address);

    /*
    @brief Simple method that invalidates a block.
    @param address Address of the data to invalidate.
    */
    void evict(unsigned long address);
};