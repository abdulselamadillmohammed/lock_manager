module fastPath;

import <array>;
import <cstdint>;
import <stdexcept>;

int FastPath::getGroup(std::uint32_t tableId) const {
    return (static_cast<std::uint64_t>(tableId) * 49157)
           & (numGroups - 1);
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

bool FastPath::release(std::uint32_t tableId) {
    int groupId = getGroup(tableId);

    Group& group = groups[groupId];

    for (int i = 0; i < group.occupied; i++) {
        if (group.slots[i] == tableId) {
            group.occupied--;
            group.slots[i] = group.slots[group.occupied];

            return true;
        }
    }

    return false;
}
