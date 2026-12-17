#ifndef MAZE_SOLVER_H
#define MAZE_SOLVER_H

#include <cstddef>
#include <string>
#include <vector>

// Top-left corner of the occupied square.
struct Point {
    int x = 1;
    int y = 1;
};

// One state on the path: top-left position and current side length.
struct Cell {
    int x = 1;
    int y = 1;
    int size = 1;
};

struct SolveResult {
    bool reachable = false;       // Whether the finish can be reached.
    int operations = 0;           // Minimum number of operations.
    std::vector<Cell> states;     // Full state sequence, start to finish inclusive.
};

// Solves the maze with BFS over (x, y, size) states.
class MazeSolver {
public:
    static constexpr int kMaxSize = 20;  // Maximum side length of the transform ball.

    MazeSolver(int rows, int cols, const std::vector<std::string>& grid,
               Point start, Point finish);

    // Returns the minimum operation count and the corresponding path.
    // Memory allocation failures are left to the caller.
    SolveResult solve() const;

private:
    int encode(int x, int y, int size) const;
    Cell decode(int id) const;
    bool isFree(int x, int y, int size) const;
    int rectObstacles(int x1, int y1, int x2, int y2) const;
    std::size_t prefixIndex(int y, int x) const;

    int rows_;
    int cols_;
    Point start_;
    Point finish_;
    // 2D prefix sum of obstacles, indexed as prefixIndex(y, x).
    std::vector<int> prefix_;
};

#endif  // MAZE_SOLVER_H
