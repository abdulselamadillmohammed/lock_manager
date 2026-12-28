export module fastPath;

import <array>;
import <cstdint>;

export class FastPath {
    private:
        static constexpr int numGroups = 8;
        static constexpr int slotsPerGroup = 16;

        struct Group {
            std::array<std::uint32_t, slotsPerGroup> slots{};
            int occupied = 0;
        };

        std::array<Group, numGroups> groups{};

        int getGroup(std::uint32_t tableId) const;

    public:
        bool acquire(std::uint32_t tableId);
        bool release(std::uint32_t tableId);
};


