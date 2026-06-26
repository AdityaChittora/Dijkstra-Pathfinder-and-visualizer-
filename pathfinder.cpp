#include "pathfinder.hpp"
#include <queue>
#include <vector>
#include <chrono>
#include <limits>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#define sleepMs(ms) Sleep(ms)
#else
#include <thread>
#define sleepMs(ms) std::this_thread::sleep_for(std::chrono::milliseconds(ms))
#endif

// Struct representing a node during pathfinding (Dijkstra only needs row, col, and g_score)
struct SearchNode {
    int r;
    int c;
    double g; // Cost from start to current node (for Dijkstra, this is also the priority)

    // Overload greater-than operator to make it a min-heap (lowest 'g' popped first)
    bool operator>(const SearchNode& other) const {
        return g > other.g;
    }
};

// Reconstruct path from end to start by tracing back parents
int reconstructPath(Grid& grid, 
                    const std::vector<std::vector<int>>& parentR, 
                    const std::vector<std::vector<int>>& parentC) {
    int startR = grid.getStartRow();
    int startC = grid.getStartCol();
    int endR = grid.getEndRow();
    int endC = grid.getEndCol();

    int currR = parentR[endR][endC];
    int currC = parentC[endR][endC];
    int length = 1; // Count end node

    while (currR != -1 && currC != -1) {
        if (currR == startR && currC == startC) {
            break;
        }
        grid.setCellType(currR, currC, CellType::PATH);
        int nextR = parentR[currR][currC];
        int nextC = parentC[currR][currC];
        currR = nextR;
        currC = nextC;
        length++;
    }
    return length + 1; // Include start node
}

int runDijkstra(Grid& grid, std::function<void()> drawCallback, int delayMs) {
    int rows = grid.getRows();
    int cols = grid.getCols();
    int startR = grid.getStartRow();
    int startC = grid.getStartCol();
    int endR = grid.getEndRow();
    int endC = grid.getEndCol();

    std::priority_queue<SearchNode, std::vector<SearchNode>, std::greater<SearchNode>> openSet;
    std::vector<std::vector<double>> gScore(rows, std::vector<double>(cols, std::numeric_limits<double>::infinity()));
    std::vector<std::vector<int>> parentR(rows, std::vector<int>(cols, -1));
    std::vector<std::vector<int>> parentC(rows, std::vector<int>(cols, -1));

    gScore[startR][startC] = 0;
    // Dijkstra starts at the start node with distance 0
    openSet.push(SearchNode{startR, startC, 0.0});

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    int stepCount = 0;
    while (!openSet.empty()) {
        SearchNode curr = openSet.top();
        openSet.pop();
        stepCount++;

        if (curr.r == endR && curr.c == endC) {
            std::cout << "\n\033[1;32m--------------------------------------------------\n";
            std::cout << "🎉 Path Found!\n";
            std::cout << "  -> Reached destination at (" << endR << ", " << endC << ")\n";
            std::cout << "  -> Total cells searched: " << stepCount << "\n";
            std::cout << "  -> Tracing back parents to draw the shortest path...\n";
            std::cout << "--------------------------------------------------\033[0m\n";
            return reconstructPath(grid, parentR, parentC);
        }

        if (curr.g > gScore[curr.r][curr.c]) {
            continue;
        }

        if (!(curr.r == startR && curr.c == startC)) {
            grid.setCellType(curr.r, curr.c, CellType::CLOSED);
        }

        if (delayMs > 0) {
            drawCallback();
            std::cout << "\n\033[1;35m--------------------------------------------------\033[0m\n";
            std::cout << "\033[1;37m[Dijkstra Step " << stepCount << "] Exploring Cell: (" << curr.r << ", " << curr.c << ")\033[0m\n";
            std::cout << "  -> g_score = " << curr.g << "  (Dijkstra checks nodes radially)\n";
            std::cout << "  -> Queue (Open Set) Size: " << openSet.size() + 1 << " cells to explore\n";
            std::cout << "\033[1;35m--------------------------------------------------\033[0m\n";
            sleepMs(delayMs);
        }

        for (int i = 0; i < 4; ++i) {
            int nr = curr.r + dr[i];
            int nc = curr.c + dc[i];

            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (grid.getCellType(nr, nc) == CellType::WALL) continue;

            double tentativeG = gScore[curr.r][curr.c] + 1.0;

            if (tentativeG < gScore[nr][nc]) {
                parentR[nr][nc] = curr.r;
                parentC[nr][nc] = curr.c;
                gScore[nr][nc] = tentativeG;

                // Push neighbor node with new g_score
                openSet.push(SearchNode{nr, nc, tentativeG});

                if (!(nr == startR && nc == startC) && !(nr == endR && nc == endC)) {
                    grid.setCellType(nr, nc, CellType::OPEN);
                }
            }
        }
    }

    std::cout << "\n\033[1;31m--------------------------------------------------\n";
    std::cout << "❌ Path Not Found!\n";
    std::cout << "  -> Queue is empty. Explored all reachable cells.\n";
    std::cout << "  -> Start and End are completely disconnected.\n";
    std::cout << "--------------------------------------------------\033[0m\n";
    return -1;
}
