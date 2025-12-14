
#include <vector>
#include "calculations.hpp"


struct Tag {
    unsigned long tag;
    bool valid; // true if holds data, false if holds garbage
    bool dirty;

    Tag(unsigned long t = 0);
    void insert(unsigned long tag);
};


class Way {
    unsigned tagsSize;
    std::vector<Tag> tags;

public:
    /* 
    @brief Creates an empty way
    @param tagsSize Number of sets in a way 
    */
    Way(unsigned tagsSize);

    ~Way() = default;

    /*
    @param address Address to find
    @returns true If this way contains a block with the requested address
    */
    bool find(unsigned long address) const;

    /*
    @param set The set bits of the address to read
    @param tag The tag bits of the address to read
    */
    bool read(unsigned long set, unsigned long tag);

    /*
    @param set The set bits of the address to insert
    @param tag The tag bits of the address to insert
    @returns The tag of the block that needs to be evicted. If no eviction is necessary, will return the same tag as the parameter.
    */
    unsigned long insert(unsigned long set, unsigned long tag);

    bool isValid(unsigned long set);

    void invalidate(unsigned long set);

    bool isDirty(unsigned long set);

    unsigned long getTag(unsigned long set);
};