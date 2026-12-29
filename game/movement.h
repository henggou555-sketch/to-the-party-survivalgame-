#pragma once
#include "types.h"
#include <algorithm>
#include <cmath>

inline float Distance(Vector2 a, Vector2 b) {
    return sqrtf((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

// Pushes a circle out of every solid rectangle it is touching.
inline void StayOutOfSolids(const Game& g, Vector2& position, float radius) {
    for (const Rectangle& solid : g.solids) {
        float nearX = std::clamp(position.x, solid.x, solid.x + solid.width);
        float nearY = std::clamp(position.y, solid.y, solid.y + solid.height);
        float dx = position.x - nearX, dy = position.y - nearY;
        float distance = sqrtf(dx * dx + dy * dy);
        if (distance >= radius) continue;
        if (distance > 0) {
            position.x = nearX + dx / distance * radius;
            position.y = nearY + dy / distance * radius;
        }
        else {
            // the center is inside, so leave through the closest side
            float left = position.x - solid.x, right = solid.x + solid.width - position.x;
            float up = position.y - solid.y, down = solid.y + solid.height - position.y;
            float closest = std::min({ left, right, up, down });
            if (closest == left)       position.x = solid.x - radius;
            else if (closest == right) position.x = solid.x + solid.width + radius;
            else if (closest == up)    position.y = solid.y - radius;
            else                       position.y = solid.y + solid.height + radius;
        }
    }
}

inline bool InsideSolid(const Game& g, Vector2 point, float margin = 0.0f) {
    for (const Rectangle& s : g.solids) {
        if (point.x > s.x - margin && point.x < s.x + s.width + margin && point.y > s.y - margin && point.y < s.y + s.height + margin) return true;
    }
    return false;
}

// Can something walk (or fly) straight from a to b?
inline bool ClearLine(const Game& g, Vector2 a, Vector2 b, float margin) {
    float distance = Distance(a, b);
    int steps = (int)(distance / 14) + 1;
    for (int i = 0; i <= steps; i++) {
        float t = (float)i / steps;
        if (InsideSolid(g, { a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t }, margin)) return false;
    }
    return true;
}

// Counts how many steps every spot is from the player, spreading outwards.
inline void UpdatePathGrid(Game& g, Vector2 origin, int cols, int rows) {
    PathGrid& path = g.path;
    path.origin = origin;
    path.cols = cols;
    path.rows = rows;
    path.steps.assign(cols * rows, -2);     // -2 = not visited yet
    for (const Rectangle& s : g.solids) {
        const float room = 13;
        int x0 = std::max(0, (int)ceilf((s.x - room - origin.x) / PathGrid::CELL - 0.5f));
        int x1 = std::min(cols - 1, (int)floorf((s.x + s.width + room - origin.x) / PathGrid::CELL - 0.5f));
        int y0 = std::max(0, (int)ceilf((s.y - room - origin.y) / PathGrid::CELL - 0.5f));
        int y1 = std::min(rows - 1, (int)floorf((s.y + s.height + room - origin.y) / PathGrid::CELL - 0.5f));
        for (int y = y0; y <= y1; y++)
            for (int x = x0; x <= x1; x++) path.steps[y * cols + x] = -1;
    }

    std::vector<int> line;
    int px = (int)((g.player.x - origin.x) / PathGrid::CELL), py = (int)((g.player.y - origin.y) / PathGrid::CELL);
    if (px < 0 || py < 0 || px >= cols || py >= rows) return;
    path.steps[py * cols + px] = 0;
    line.push_back(py * cols + px);
    for (size_t i = 0; i < line.size(); i++) {
        int x = line[i] % cols, y = line[i] / cols;
        const int ways[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
        for (auto& way : ways) {
            int nx = x + way[0], ny = y + way[1];
            if (nx < 0 || ny < 0 || nx >= cols || ny >= rows) continue;
            int next = ny * cols + nx;
            if (path.steps[next] != -2) continue;
            path.steps[next] = path.steps[line[i]] + 1;
            line.push_back(next);
        }
    }
}

// Which way a zombie should walk to reach the player.
inline Vector2 WayToPlayer(const Game& g, Vector2 from, float radius) {
    Vector2 goal = g.player;
    if (!ClearLine(g, from, g.player, radius - 2)) {
        const PathGrid& path = g.path;
        int x = (int)floorf((from.x - path.origin.x) / PathGrid::CELL), y = (int)floorf((from.y - path.origin.y) / PathGrid::CELL);
        int best = 1000000;
        for (int ny = y - 1; ny <= y + 1; ny++) {
            for (int nx = x - 1; nx <= x + 1; nx++) {
                if (nx < 0 || ny < 0 || nx >= path.cols || ny >= path.rows) continue;
                int steps = path.steps[ny * path.cols + nx];
                if (steps < 0) continue;
                // do not cut corners
                if (nx != x && ny != y && (path.steps[y * path.cols + nx] < 0 || path.steps[ny * path.cols + x] < 0)) continue;
                if (steps < best) {
                    best = steps;
                    goal = { path.origin.x + (nx + 0.5f) * PathGrid::CELL, path.origin.y + (ny + 0.5f) * PathGrid::CELL };
                }
            }
        }
    }
    float distance = Distance(from, goal);
    if (distance < 0.01f) return { 0, 0 };
    return { (goal.x - from.x) / distance, (goal.y - from.y) / distance };
}
