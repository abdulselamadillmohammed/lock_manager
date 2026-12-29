module fastPath;

import <array>;
import <cstdint>;
import <stdexcept>;


// hashing component but this is able to get decomposed to ordinary
// moding operator 90% sure
int FastPath::getGroup(std::uint32_t tableId) const {
    return tableId % numGroups; // compile (assuming O2+ will optimize this to being bitwise AND)
}

bool FastPath::acquire(std::uint32_t tableId) {
    int groupId = getGroup(tableId);

    Group& group = groups[groupId];

    for (int i = 0; i < group.occupied; i++) {
        if (group.slots[i] == tableId) {
            throw std::logic_error("Lock already acquired");
        }
    }

    if (group.occupied == slotsPerGroup) {
        return false;
    }

    group.slots[group.occupied] = tableId;
    group.occupied++;

    return true;
}

// done
bool FastPath::release(std::uint32_t tableId) {
    int groupId = getGroup(tableId); // hash function
    Group& group = groups[groupId];

    for (int i = 0; i < group.occupied; i++) {

        if (group.slots[i] == tableId) {
            group.occupied--;

            group.slots[i] = group.slots[group.occupied]; // we always want to append to end
            return true;
        }

    }

    return false;
}
