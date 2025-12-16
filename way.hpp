
#include <vector>

/*
@brief Tag struct that contains the following information:
@param tag The tag bits of the block.
@param valid Boolean that holds true if this block holds data, and false if it holds garbage.
@param dirty Boolen that holds true if this block was modified by a write operation.
*/
struct Tag {
    unsigned long tag;
    bool valid; // true if holds data, false if holds garbage
    bool dirty;

    Tag() :
        tag(0),
        valid(false),
        dirty(false)
    {}

    /*
    @param tag Tag bits of the address to add
    */
    void insert(unsigned long tag) {
        this->tag = tag;
        valid = true;
        dirty = false;
    }
};


class Way {
    unsigned tagsSize;
    std::vector<Tag> tags;

public:
    /* 
    @brief Creates an empty way
    @param tagsSize Number of sets in a way 
    */
    Way(unsigned tagssize);

    ~Way() = default;

    /*
    @param index The normalized set bits of the address to read
    @param tag The tag bits of the address to read
    @returns true if tag exists and is valid in this way
    */
    bool find(unsigned long index, unsigned long tag);

    /*
    @brief Inserts an address based on its index (normalized set bits) and tag to the tags array.
    This method checks if tag already exists in set and doesn't allow duplicates. Don't forget to update LRU.
    @param index The normalized set bits of the address to insert
    @param tag The tag bits of the address to insert
    @returns Tag struct of the block that was evicted. If no eviction occured, Tag::tag will match the tag parameter passed to this method.
    */
    Tag insert(unsigned long index, unsigned long tag);

    /*
    @returns true if tags_array[set] holds usable data (and not garabage)
    */
    bool isValid(unsigned long index);

    void invalidate(unsigned long index);

    bool isDirty(unsigned long index);

    void makeDirty(unsigned long index);

    unsigned long getTag(unsigned long index);
};