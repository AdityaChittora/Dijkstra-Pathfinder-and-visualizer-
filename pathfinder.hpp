#ifndef PATHFINDER_HPP
#define PATHFINDER_HPP

#include "grid.hpp"
#include <functional>

// Returns the total path length (number of cells in path) if found, or -1 if no path exists.
int runDijkstra(Grid& grid, std::function<void()> drawCallback, int delayMs);

#endif // PATHFINDER_HPP
