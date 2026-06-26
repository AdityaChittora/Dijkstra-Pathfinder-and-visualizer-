#ifndef GRID_HPP
#define GRID_HPP

#include <vector>

enum class CellType {
    EMPTY,
    WALL,
    START,
    END,
    OPEN,      // Nodes currently in the frontier (priority queue)
    CLOSED,    // Nodes fully processed
    PATH       // The final shortest path
};

struct Cell {
    int r = 0;
    int c = 0;
    CellType type = CellType::EMPTY;
};

class Grid {
public:
    Grid(int rows, int cols);

    int getRows() const { return rows; }
    int getCols() const { return cols; }

    CellType getCellType(int r, int c) const;
    void setCellType(int r, int c, CellType type);

    // Start/End management
    void setStart(int r, int c);
    void setEnd(int r, int c);
    int getStartRow() const { return startR; }
    int getStartCol() const { return startC; }
    int getEndRow() const { return endR; }
    int getEndCol() const { return endC; }

    // Grid states
    void clearPathfinding();
    void clearAll();
    void generateRandomWalls(double density = 0.3);
    void generateDFSMaze(); // Randomized DFS Backtracking maze generator
    void generateDFSMazeWithLoops(double loopDensity = 0.08); // Maze with loops/multiple paths

    // Terminal Drawing
    void draw() const;

private:
    int rows;
    int cols;
    std::vector<std::vector<Cell>> grid;

    int startR;
    int startC;
    int endR;
    int endC;

    // Helper for DFS Maze Generation
    void carveMaze(int r, int c);
    bool isValidForMaze(int r, int c) const;
};

#endif // GRID_HPP
