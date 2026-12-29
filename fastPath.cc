export module fastPath;

import <array>;
import <cstdint>;

export class FastPath {
    private:
        // fast path fetch implemented with paired arrays (this is an MMU optimziation)
        static constexpr int numGroups = 8; // compile-time constant
        static constexpr int slotsPerGroup = 16;
        
        struct Group { // for name space isolation
            std::array<std::uint32_t, slotsPerGroup> slots{}; // [1,2,... ,slotsPerGroup]
            int occupied = 0;
        };
        
        // a single array of groups
        // std::array<int, 4> nums -> decomposes to a matrix
        // created at compile time so I don't think it'll be a problem
        std::array<Group, numGroups> groups{}; // 16 * 68 bytes

        // PostgreSQL uses 32-bit unsigned integers for its object identifiers (OIDs)
        int getGroup(std::uint32_t tableId) const;

    public:
        bool acquire(std::uint32_t tableId); // acquire and release shared locks 
        bool release(std::uint32_t tableId);
};


