#include <iostream>
#include <string>
#include <limits>
#include "grid.hpp"
#include "pathfinder.hpp"

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

// Enable Windows 10+ terminal ANSI support and UTF-8 encoding
void enableVirtualTerminalProcessing() {
#ifdef _WIN32
    // Force output code page to UTF-8 to prevent 'Γûê' rendering bugs
    SetConsoleOutputCP(CP_UTF8);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif
}

void clearScreen() {
    // Clear screen and home cursor
    std::cout << "\033[2J\033[H" << std::flush;
}

void showMenu() {
    std::cout << "\n\033[1;35m==================================================\033[0m\n";
    std::cout << "\033[1;36m       DIJKSTRA PATHFINDING SOLVER & VISUALIZER   \033[0m\n";
    std::cout << "\033[1;35m==================================================\033[0m\n";
    std::cout << "1. Generate DFS Maze (Perfect / Single Path)\n";
    std::cout << "2. Generate DFS Maze with Loops (Multiple Paths)\n";
    std::cout << "3. Generate Random Walls (30% density)\n";
    std::cout << "4. Run Dijkstra Pathfinding (Visualized)\n";
    std::cout << "5. Clear Path (keep walls)\n";
    std::cout << "6. Reset Grid (clear everything)\n";
    std::cout << "7. Settings (Change Grid Size / Animation Delay)\n";
    std::cout << "8. Exit\n";
    std::cout << "Choose option [1-8]: ";
}

int getValidatedInteger(int minVal, int maxVal) {
    int val;
    while (true) {
        if (std::cin >> val && val >= minVal && val <= maxVal) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cout << "Invalid input. Please enter an integer between " << minVal << " and " << maxVal << ": ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main() {
    enableVirtualTerminalProcessing();
    clearScreen();

    // Default settings: Odd dimensions are required for DFS Maze Generation
    int rows = 21;
    int cols = 41;
    int delayMs = 15;

    Grid grid(rows, cols);
    grid.clearAll();

    bool running = true;
    while (running) {
        clearScreen();
        
        // Print color legend
        std::cout << "Legend: [ \033[91mS\033[0m: Start ] [ \033[92mE\033[0m: End ] [ \033[90m██\033[0m: Wall ] "
                  << "[ \033[96m░░\033[0m: Open Set ] [ \033[94m▒▒\033[0m: Closed Set ] [ \033[93m██\033[0m: Shortest Path ]\n\n";

        grid.draw();
        showMenu();

        int choice = getValidatedInteger(1, 8);

        switch (choice) {
            case 1:
                grid.generateDFSMaze();
                break;
            case 2:
                grid.generateDFSMazeWithLoops(0.08); // 8% wall removal density
                break;
            case 3:
                grid.generateRandomWalls(0.3);
                break;
            case 4: {
                grid.clearPathfinding();
                clearScreen();
                grid.draw();
                int length = runDijkstra(grid, [&]() { grid.draw(); }, delayMs);
                clearScreen();
                grid.draw();
                if (length != -1) {
                    std::cout << "\n\033[1;32mPath found! Shortest path length: " << length << " cells.\033[0m\n";
                } else {
                    std::cout << "\n\033[1;31mNo path exists between start and end.\033[0m\n";
                }
                std::cout << "Press Enter to continue...";
                std::cin.get();
                break;
            }
            case 5:
                grid.clearPathfinding();
                break;
            case 6:
                grid.clearAll();
                break;
            case 7: {
                clearScreen();
                std::cout << "=== Settings ===\n";
                std::cout << "Note: Maze generator works best with odd dimensions (e.g., 21 x 41).\n";
                std::cout << "Enter number of rows (min 5, max 51) [Current: " << rows << "]: ";
                rows = getValidatedInteger(5, 51);
                
                std::cout << "Enter number of columns (min 5, max 99) [Current: " << cols << "]: ";
                cols = getValidatedInteger(5, 99);
                
                std::cout << "Enter animation delay in milliseconds (0 to 100) [Current: " << delayMs << "]: ";
                delayMs = getValidatedInteger(0, 100);

                // Re-initialize grid with new dimensions
                grid = Grid(rows, cols);
                grid.clearAll();
                break;
            }
            case 8:
                running = false;
                break;
        }
    }

    clearScreen();
    std::cout << "Goodbye!\n";
    return 0;
}
