
#include <vector>

struct Tag {
    unsigned long tag;
    //unsigned long minOffset;    // The offset of the lowest address in the block
    //unsigned long maxOffset;    // The offset of the highest address in the block
    bool valid; // true if holds data, false if holds garbage
    bool dirty;

    Tag() :
        tag(0),
        valid(false),
        dirty(false)
    {}

    /*
    @brief Adds the tag to the tags array and handles block insertion logic based on the offset.
    @param offset Offset bits of the address to add
    @param tag Tag bits of the address to add
    @param bSize Block size in Bytes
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
    @brief Inserts an address based on its set and tag to the tags array.
    This method checks if tag already exists in set and will not cause duplicates.
    @param offset The offset bits of the address to insert
    @param index The normalized set bits of the address to insert
    @param tag The tag bits of the address to insert
    @returns tag of the block that was evicted. If no eviction is necessary, the returned tag value will match the tag variable passed to this method.
    */
    unsigned long insert(unsigned long index, unsigned long tag);

    /*
    @returns true if tags_array[set] holds usable data (and not garabage)
    */
    bool isValid(unsigned long index);

    void invalidate(unsigned long index);

    bool isDirty(unsigned long index);

    void makeDirty(unsigned long index);

    unsigned long getTag(unsigned long index);
};