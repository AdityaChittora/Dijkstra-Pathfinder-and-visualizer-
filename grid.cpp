#include "grid.hpp"
#include <iostream>
#include <random>
#include <algorithm>
#include <chrono>

Grid::Grid(int rows, int cols) : rows(rows), cols(cols) {
    grid.resize(rows, std::vector<Cell>(cols));
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            grid[r][c].r = r;
            grid[r][c].c = c;
            grid[r][c].type = CellType::EMPTY;
        }
    }
    // Set default start/end positions
    startR = 1;
    startC = 1;
    endR = rows - 2;
    endC = cols - 2;
    grid[startR][startC].type = CellType::START;
    grid[endR][endC].type = CellType::END;
}

CellType Grid::getCellType(int r, int c) const {
    if (r < 0 || r >= rows || c < 0 || c >= cols) return CellType::WALL;
    return grid[r][c].type;
}

void Grid::setCellType(int r, int c, CellType type) {
    if (r < 0 || r >= rows || c < 0 || c >= cols) return;
    // Don't overwrite Start/End with open/closed/path tags
    if (grid[r][c].type == CellType::START || grid[r][c].type == CellType::END) {
        if (type != CellType::START && type != CellType::END && type != CellType::EMPTY) {
            return;
        }
    }
    grid[r][c].type = type;
}

void Grid::setStart(int r, int c) {
    if (r < 0 || r >= rows || c < 0 || c >= cols) return;
    grid[startR][startC].type = CellType::EMPTY;
    startR = r;
    startC = c;
    grid[startR][startC].type = CellType::START;
}

void Grid::setEnd(int r, int c) {
    if (r < 0 || r >= rows || c < 0 || c >= cols) return;
    grid[endR][endC].type = CellType::EMPTY;
    endR = r;
    endC = c;
    grid[endR][endC].type = CellType::END;
}

void Grid::clearPathfinding() {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            CellType t = grid[r][c].type;
            if (t == CellType::OPEN || t == CellType::CLOSED || t == CellType::PATH) {
                grid[r][c].type = CellType::EMPTY;
            }
        }
    }
    // Restore start/end just in case
    grid[startR][startC].type = CellType::START;
    grid[endR][endC].type = CellType::END;
}

void Grid::clearAll() {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            grid[r][c].type = CellType::EMPTY;
        }
    }
    grid[startR][startC].type = CellType::START;
    grid[endR][endC].type = CellType::END;
}

void Grid::generateRandomWalls(double density) {
    clearAll();
    
    // Seed with random device
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            // Keep start and end empty
            if ((r == startR && c == startC) || (r == endR && c == endC)) {
                continue;
            }
            // Put walls on borders to make it look neat
            if (r == 0 || r == rows - 1 || c == 0 || c == cols - 1) {
                grid[r][c].type = CellType::WALL;
            } else if (dis(gen) < density) {
                grid[r][c].type = CellType::WALL;
            }
        }
    }
}

void Grid::generateDFSMaze() {
    // Fill the grid with walls
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            grid[r][c].type = CellType::WALL;
        }
    }

    // Carve maze from (1, 1)
    carveMaze(1, 1);

    // Set default start/end
    setStart(1, 1);
    // Find a suitable end cell near the bottom right that is empty
    int targetR = rows - 2;
    int targetC = cols - 2;
    if (grid[targetR][targetC].type == CellType::WALL) {
        // Try adjacent cells
        if (grid[targetR][targetC - 1].type == CellType::EMPTY) targetC--;
        else if (grid[targetR - 1][targetC].type == CellType::EMPTY) targetR--;
    }
    setEnd(targetR, targetC);
}

bool Grid::isValidForMaze(int r, int c) const {
    // Stay within bounds and keep a 1-cell wall border
    return (r > 0 && r < rows - 1 && c > 0 && c < cols - 1);
}

void Grid::carveMaze(int r, int c) {
    grid[r][c].type = CellType::EMPTY;

    // Up, Down, Left, Right (movement steps of 2)
    int dr[] = {-2, 2, 0, 0};
    int dc[] = {0, 0, -2, 2};

    std::vector<int> dirs = {0, 1, 2, 3};
    
    // Seed and shuffle
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 gen(seed);
    std::shuffle(dirs.begin(), dirs.end(), gen);

    for (int i : dirs) {
        int nr = r + dr[i];
        int nc = c + dc[i];

        if (isValidForMaze(nr, nc) && grid[nr][nc].type == CellType::WALL) {
            // Knock down the wall in between
            int wallR = r + dr[i] / 2;
            int wallC = c + dc[i] / 2;
            grid[wallR][wallC].type = CellType::EMPTY;

            carveMaze(nr, nc);
        }
    }
}

void Grid::generateDFSMazeWithLoops(double loopDensity) {
    // 1. Generate perfect maze (guarantees connectivity)
    generateDFSMaze();

    // 2. Knock down random internal walls to introduce loops
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    for (int r = 1; r < rows - 1; ++r) {
        for (int c = 1; c < cols - 1; ++c) {
            if (grid[r][c].type == CellType::WALL) {
                // Remove some wall segments randomly to create alternative paths
                if (dis(gen) < loopDensity) {
                    grid[r][c].type = CellType::EMPTY;
                }
            }
        }
    }
}

void Grid::draw() const {
    // Clear screen console trick: print cursor-home code
    std::cout << "\033[H";
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            CellType t = grid[r][c].type;
            if (t == CellType::WALL) {
                std::cout << "\033[90m██"; // Dark gray blocks for walls
            } else if (t == CellType::START) {
                std::cout << "\033[91m S"; // Red for Start
            } else if (t == CellType::END) {
                std::cout << "\033[92m E"; // Green for End
            } else if (t == CellType::OPEN) {
                std::cout << "\033[96m░░"; // Cyan shading for Open nodes (frontier)
            } else if (t == CellType::CLOSED) {
                std::cout << "\033[94m▒▒"; // Blue shading for Closed nodes (visited)
            } else if (t == CellType::PATH) {
                std::cout << "\033[93m██"; // Yellow blocks for final path
            } else {
                std::cout << "  "; // Empty spaces
            }
        }
        std::cout << "\033[0m\n";
    }
    std::cout << std::flush;
}
