#pragma once
#include "raylib.h"
#include <vector>

class Nav {
public:
    std::vector<Vector2> floor;
    std::vector<std::vector<Vector2>> holes;

    // Polygons use foot positions, in either winding. Edges are walkable.
    bool valid(Vector2 point) const;
    Vector2 snap(Vector2 point) const;
    Vector2 slide(Vector2 from, Vector2 delta) const;
    // In travel order, excluding the current position, including the target.
    std::vector<Vector2> path(Vector2 start, Vector2 goal) const;
};
