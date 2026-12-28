import <iostream>;
import <cstdint>;

import fastPath;

void testSequential() {
    FastPath fastPath;

    int acquired = 0;
    int overflow = 0;

    for (std::uint32_t i = 1; i <= 128; i++) {
        if (fastPath.acquire(i)) {
            acquired++;
        } else {
            overflow++;
        }
    }

    std::cout << "Sequential IDs" << std::endl;
    std::cout << "Acquired: " << acquired << std::endl;
    std::cout << "Overflow: " << overflow << std::endl;
}

void testCollisions() {
    FastPath fastPath;

    int acquired = 0;
    int overflow = 0;

    for (std::uint32_t i = 1; i <= 128; i++) {
        if (fastPath.acquire(i * 8)) {
            acquired++;
        } else {
            overflow++;
        }
    }

    std::cout << "Colliding IDs" << std::endl;
    std::cout << "Acquired: " << acquired << std::endl;
    std::cout << "Overflow: " << overflow << std::endl;
}

void testRelease() {
    FastPath fastPath;

    for (std::uint32_t i = 1; i <= 128; i++) {
        fastPath.acquire(i);
    }

    std::cout << "Release Test" << std::endl;

    std::cout << "Before release: "
              << fastPath.acquire(136) << std::endl;

    fastPath.release(8);

    std::cout << "After release: "
              << fastPath.acquire(136) << std::endl;
}

int main() {
    testSequential();
    testCollisions();
    testRelease();

    return 0;
}
