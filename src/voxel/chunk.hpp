#pragma once
#include <cstring>
#include <cstdint>

#define CHUNK_SIZE 16

struct Chunk {
    int x; // chunk coords
    int z;

    std::uint16_t blocks[CHUNK_SIZE][CHUNK_SIZE][CHUNK_SIZE];

    Chunk(int cx, int cz) : x(cx), z(cz) {
        std::memset(blocks, 0, sizeof(blocks));
    }

    inline std::uint16_t get(int x, int y, int z) const {
        return blocks[x][y][z];
    }

    inline void set(int x, int y, int z, std::uint16_t id) {
        blocks[x][y][z] = id;
    }
};
