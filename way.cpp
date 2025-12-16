
#include "way.hpp"


Way::Way(unsigned tagssize) :
    tagsSize(tagssize),
    tags(tagssize)
{
    //std::cout << "Number of sets: " << tagssize << std::endl; //////////////////////////
}


bool Way::find(unsigned long index, unsigned long tag) {
    return (tags[index].valid && (tags[index].tag == tag));
}


unsigned long Way::insert(unsigned long index, unsigned long tag) {
    if (!(tags[index].valid)) {   // tags[index] is empty
        tags[index].insert(tag);
        return tag;
    }

    if (tags[index].tag == tag) {   // tags[index] already contains the correct data
        return tag;
    }

    unsigned long tagToEvict = tags[index].tag;
    tags[index].insert(tag);
    return tagToEvict;
}


bool Way::isValid(unsigned long index) {
    return tags[index].valid;
}


void Way::invalidate(unsigned long index) {
    tags[index].dirty = false;
    tags[index].valid = false;
}


bool Way::isDirty(unsigned long index) {
    return tags[index].dirty;
}


void Way::makeDirty(unsigned long index) {
    tags[index].dirty = true;
}


unsigned long Way::getTag(unsigned long index) {
    return tags[index].tag;
}