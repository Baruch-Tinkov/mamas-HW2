
#include <vector>
#include "calculations.hpp"

class Block {
    unsigned long minAddr;
    unsigned long maxAddr;

    Block() : 
        minAddr(0),
        maxAddr(0)
    {}
};

struct Tag {
    unsigned long tag;
    bool valid; // true if holds data, false if holds garbage
    bool dirty;

    Tag(unsigned long t = 0);
    bool isValid() const;
    void insert(unsigned long tag);
};


class Way {
    unsigned setStartingBit;
    unsigned tagStartingBit;
    unsigned tagsSize;
    std::vector<Tag> tags;
    std::vector<Block> storage;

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
    @param 
    */
    Block insert(unsigned long address);
};