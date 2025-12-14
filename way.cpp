
#include "way.hpp"


Tag::Tag(unsigned long t = 0) :
    tag(t),
    valid(false),
    dirty(false)
{}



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


unsigned long Way::insert(unsigned long set, unsigned long tag) {
    if (!(tags[set].valid)) {
        tags[set].tag = tag;
        tags[set].valid = true;
        return tag;
    }

    if (tags[set].tag == tag) {
        return tag;
    }

    unsigned long tagToEvict = tags[set].tag;
    tags[set] = tag;
    return tagToEvict;
}

bool Way::isValid(unsigned long set) {
    return tags[set].valid;
}

void Way::invalidate(unsigned long set) {
    tags[set].valid = false;
}

bool Way::isDirty(unsigned long set) {
    return tags[set].dirty;
}

unsigned long Way::getTag(unsigned long set) {
    return tags[set].tag;
}