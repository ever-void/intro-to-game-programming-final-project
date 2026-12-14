#pragma once
#include <vector>
#include <string>
#include <utility>

class Pathfinding {
    public:
        static std::vector<std::pair<int, int>> findPath(
            const std::vector<std::string>& grid,
            int sx,
            int sy,
            int gx,
            int gy
        );
};