#include "Pathfinding.h"
#include <string>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <cmath>

namespace {
    struct Node {
        int x;
        int y;
    };
    int key(int x, int y, int w) {
        return y * w + x;
    }
}

std::vector<std::pair<int, int>>
Pathfinding::findPath(
    const std::vector<std::string>& game,
    int sx,
    int sy,
    int gx,
    int gy
) {
    std::vector<std::pair<int, int>> empty;
    if (game.empty()) {
        return empty;
    }
    int height = int(game.size());
    int width = int(game[0].size());

    auto valid = [&](int x, int y) {
        return
            x >= 0 &&
            y >= 0 &&
            x < width &&
            y < height &&
            game[y][x] != '#' &&
            game[y][x] != 'I';
    };

    if (!valid(gx, gy) || !valid(sx, sy)) {
        return empty;
    }

    struct Queue {
        int id;
        float f;
        bool operator<(const Queue& o) const {
            return f > o.f;
        }
    };

    std::priority_queue<Queue> open;
    std::unordered_map<int, float> cost;
    std::unordered_map<int, int> came;

    int start = key(sx, sy, width);
    int goal = key(gx, gy, width);

    cost[start] = 0;
    open.push({start, 0});

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    while (!open.empty()) {
        Queue current = open.top();
        int cur = current.id;
        open.pop();

        if (cur == goal) {
            break;
        }
        int x = cur % width;
        int y = cur / width;

        for (int i = 0; i < 4; ++i) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (!valid(nx, ny)) {
                continue;
            }
            int ni = key(nx, ny, width);
            float nc = cost[cur] + 1;

            if (
                !cost.count(ni) || nc < cost[ni]
            ) {
                cost[ni] = nc;
                came[ni] = cur;

                float heuristic = std::abs(gx - nx) + std::abs(gy - ny);

                open.push({
                    ni,
                    nc + heuristic
                });
            }
        }
    }
    if (start != goal && !came.count(goal)) {
        return empty;
    }

    std::vector<std::pair<int, int>> path;
    int cur = goal;
    path.push_back({gx, gy});

    while (cur != start) {
        cur = came[cur];
        path.push_back({
            cur % width,
            cur / width
        });
    }

    std::reverse(path.begin(), path.end());
    return path;

}