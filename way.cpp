
#include "way.hpp"



Tag::Tag(unsigned long t = 0) :
    tag(t),
    valid(false),
    dirty(false)
{}


bool Tag::isValid() const {
    return this->valid;
}




Way::Way(unsigned tagsSize) :
    tagsSize(tagsSize),
    tags(tagsSize)
{}


bool Way::read(unsigned long set, unsigned long tag) {
    if (tags[set].valid && (tags[set].tag == tag)) {
        return true;
    }
    return false;
}


Block Way::insert(unsigned long address) {
    unsigned long set = (createMask(this->tagStartingBit) & address) >> setStartingBit;
    unsigned long tag = address >> this->tagStartingBit;

}