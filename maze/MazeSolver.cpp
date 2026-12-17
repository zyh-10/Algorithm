#include "MazeSolver.h"

#include <cstdint>

namespace {

// Each state stores the action that reached it from its parent.
// The same byte also acts as the visited flag (kNone means unvisited).
enum ActionCode : std::uint8_t {
    kNone = 0,
    kUp = 1,
    kDown = 2,
    kLeft = 3,
    kRight = 4,
    kEnlarge = 5,
    kShrink = 6,
    kStart = 7
};

std::size_t asSize(int value) {
    return static_cast<std::size_t>(value);
}

}  // namespace

MazeSolver::MazeSolver(int rows, int cols, const std::vector<std::string>& grid,
                       Point start, Point finish)
    : rows_(rows),
      cols_(cols),
      start_(start),
      finish_(finish),
      prefix_(asSize(rows + 1) * asSize(cols + 1), 0) {
    // Build a 2D prefix sum of obstacle counts. Any s x s rectangle can then
    // be checked in O(1) time during the search.
    for (int y = 1; y <= rows_; ++y) {
        for (int x = 1; x <= cols_; ++x) {
            const int obstacle =
                (grid[asSize(y - 1)][asSize(x - 1)] == '#') ? 1 : 0;
            prefix_[prefixIndex(y, x)] =
                obstacle + prefix_[prefixIndex(y - 1, x)] +
                prefix_[prefixIndex(y, x - 1)] -
                prefix_[prefixIndex(y - 1, x - 1)];
        }
    }
}

// State encoding: ((y - 1) * cols + (x - 1)) * kMaxSize + (size - 1).
int MazeSolver::encode(int x, int y, int size) const {
    return (((y - 1) * cols_ + (x - 1)) * kMaxSize) + (size - 1);
}

Cell MazeSolver::decode(int id) const {
    Cell cell;
    cell.size = id % kMaxSize + 1;
    const int position = id / kMaxSize;
    cell.x = position % cols_ + 1;
    cell.y = position / cols_ + 1;
    return cell;
}

std::size_t MazeSolver::prefixIndex(int y, int x) const {
    return asSize(y) * asSize(cols_ + 1) + asSize(x);
}

int MazeSolver::rectObstacles(int x1, int y1, int x2, int y2) const {
    return prefix_[prefixIndex(y2, x2)] - prefix_[prefixIndex(y1 - 1, x2)] -
           prefix_[prefixIndex(y2, x1 - 1)] +
           prefix_[prefixIndex(y1 - 1, x1 - 1)];
}

// Checks whether the square with top-left corner (x, y) and side length
// "size" lies inside the maze and contains no obstacle.
bool MazeSolver::isFree(int x, int y, int size) const {
    if (size < 1 || size > kMaxSize) {
        return false;
    }
    if (x < 1 || y < 1 || x + size - 1 > cols_ || y + size - 1 > rows_) {
        return false;
    }
    return rectObstacles(x, y, x + size - 1, y + size - 1) == 0;
}

SolveResult MazeSolver::solve() const {
    SolveResult result;

    if (!isFree(start_.x, start_.y, 1) || !isFree(finish_.x, finish_.y, 1)) {
        return result;  // Start or finish is not passable.
    }

    const int startId = encode(start_.x, start_.y, 1);
    const int goalId = encode(finish_.x, finish_.y, 1);

    std::vector<std::uint8_t> action(
        asSize(rows_) * asSize(cols_) * asSize(kMaxSize), kNone);
    action[asSize(startId)] = kStart;

    if (startId == goalId) {
        result.reachable = true;
        result.operations = 0;
        result.states.push_back({start_.x, start_.y, 1});
        return result;
    }

    // Layered BFS. Two frontiers alternate so memory is bounded by the
    // current and next layers instead of the whole visited set.
    std::vector<int> frontier;
    std::vector<int> nextFrontier;
    frontier.push_back(startId);

    bool found = false;
    int depth = 0;        // Distance of the states in the current frontier.
    int goalDepth = -1;   // Distance at which the finish was first discovered.

    auto relax = [&](int nx, int ny, int ns, std::uint8_t act) {
        const int nextId = encode(nx, ny, ns);
        if (action[asSize(nextId)] != kNone) {
            return;
        }
        action[asSize(nextId)] = act;
        if (nextId == goalId) {
            found = true;
            goalDepth = depth + 1;
            return;
        }
        nextFrontier.push_back(nextId);
    };

    while (!frontier.empty() && !found) {
        for (const int id : frontier) {
            const Cell cur = decode(id);

            // Moves: the top-left corner jumps by exactly the current side
            // length, and the destination square must be obstacle-free.
            const int x = cur.x;
            const int y = cur.y;
            const int s = cur.size;
            if (isFree(x, y - s, s)) relax(x, y - s, s, kUp);
            if (isFree(x, y + s, s)) relax(x, y + s, s, kDown);
            if (isFree(x - s, y, s)) relax(x - s, y, s, kLeft);
            if (isFree(x + s, y, s)) relax(x + s, y, s, kRight);

            // Resizing: the top-left corner stays fixed.
            if (s < kMaxSize && isFree(x, y, s + 1)) {
                relax(x, y, s + 1, kEnlarge);
            }
            if (s > 1 && isFree(x, y, s - 1)) {
                relax(x, y, s - 1, kShrink);
            }

            if (found) {
                break;
            }
        }
        frontier.swap(nextFrontier);
        nextFrontier.clear();
        ++depth;
    }

    if (!found) {
        return result;  // Unreachable.
    }

    result.reachable = true;
    result.operations = goalDepth;

    // Walk back from the goal using the recorded actions, then reverse the
    // sequence to obtain the forward path.
    std::vector<Cell> reversed;
    int id = goalId;
    reversed.push_back(decode(id));
    while (id != startId) {
        const Cell cur = decode(id);
        int px = cur.x;
        int py = cur.y;
        int ps = cur.size;
        switch (action[asSize(id)]) {
            case kUp:
                py = cur.y + cur.size;
                break;
            case kDown:
                py = cur.y - cur.size;
                break;
            case kLeft:
                px = cur.x + cur.size;
                break;
            case kRight:
                px = cur.x - cur.size;
                break;
            case kEnlarge:
                ps = cur.size - 1;
                break;
            case kShrink:
                ps = cur.size + 1;
                break;
            default:
                return result;  // Defensive: should never happen.
        }
        id = encode(px, py, ps);
        reversed.push_back({px, py, ps});
    }

    result.states.assign(reversed.rbegin(), reversed.rend());
    return result;
}
