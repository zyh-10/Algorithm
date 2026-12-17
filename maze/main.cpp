#include "MazeSolver.h"

#include <chrono>
#include <climits>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <new>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::size_t asSize(int value) {
    return static_cast<std::size_t>(value);
}

struct InputData {
    int rows = 0;
    int cols = 0;
    Point start;
    Point finish;
    std::vector<std::string> grid;
};

// Reads the input file. Both "......" and ". . . . . ." map formats work,
// because operator>> skips all whitespace between characters.
bool readInputFile(const std::string& path, InputData& data, std::string& error) {
    std::ifstream in(path);
    if (!in) {
        error = "Cannot open input file: " + path;
        return false;
    }

    if (!(in >> data.rows >> data.cols)) {
        error = "Invalid input: the first line must contain n and m";
        return false;
    }
    if (!(in >> data.start.x >> data.start.y >> data.finish.x >> data.finish.y)) {
        error = "Invalid input: the second line must contain sx sy fx fy";
        return false;
    }
    if (data.rows <= 0 || data.cols <= 0) {
        error = "Invalid input: n and m must be positive integers";
        return false;
    }
    if (1LL * data.rows * data.cols * MazeSolver::kMaxSize > INT_MAX) {
        error = "The map is too large for this program's index range";
        return false;
    }

    data.grid.assign(asSize(data.rows), std::string(asSize(data.cols), '.'));
    for (int y = 0; y < data.rows; ++y) {
        for (int x = 0; x < data.cols; ++x) {
            char ch = '\0';
            if (!(in >> ch)) {
                error = "Invalid input: the map data is incomplete";
                return false;
            }
            if (ch != '.' && ch != '#') {
                error = std::string("Invalid input: unexpected character '") + ch +
                        "' in the map";
                return false;
            }
            data.grid[asSize(y)][asSize(x)] = ch;
        }
    }

    auto inRange = [&](const Point& p) {
        return p.x >= 1 && p.x <= data.cols && p.y >= 1 && p.y <= data.rows;
    };
    if (!inRange(data.start) || !inRange(data.finish)) {
        error = "Invalid input: start or finish coordinate is outside the map";
        return false;
    }

    return true;
}

// Formats the second output line: the start position followed by one token
// per operation. A move prints the new top-left coordinate; a resize prints
// '*' or '%'. To match the sample, a resize immediately after the start is
// attached to the start token, e.g. "(1,1)*".
std::string formatPath(const std::vector<Cell>& states) {
    std::ostringstream out;
    out << "(" << states[0].x << "," << states[0].y << ")";
    for (std::size_t i = 1; i < states.size(); ++i) {
        if (states[i].size == states[i - 1].size) {
            out << " (" << states[i].x << "," << states[i].y << ")";
        } else {
            const char marker = (states[i].size > states[i - 1].size) ? '*' : '%';
            if (i == 1) {
                out << marker;
            } else {
                out << " " << marker;
            }
        }
    }
    return out.str();
}

bool writeOutputFile(const std::string& path, const SolveResult& result,
                     std::string& error) {
    std::ofstream out(path);
    if (!out) {
        error = "Cannot create output file: " + path;
        return false;
    }
    if (!result.reachable) {
        out << 0 << '\n';
    } else {
        out << result.operations << '\n'
            << formatPath(result.states) << '\n';
    }
    if (!out) {
        error = "Failed to write output file: " + path;
        return false;
    }
    return true;
}

}  // namespace

int main(int argc, char* argv[]) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string inputPath;
    std::string outputPath;

    if (argc >= 2) {
        inputPath = argv[1];
    } else {
        std::cout << "Input file [default: test1.txt]: " << std::flush;
        std::getline(std::cin, inputPath);
        if (inputPath.empty()) {
            inputPath = "test1.txt";
        }
    }

    if (argc >= 3) {
        outputPath = argv[2];
    } else if (argc == 2) {
        outputPath = "result.txt";
    } else {
        std::cout << "Output file [default: result.txt]: " << std::flush;
        std::getline(std::cin, outputPath);
        if (outputPath.empty()) {
            outputPath = "result.txt";
        }
    }

    InputData data;
    std::string error;
    if (!readInputFile(inputPath, data, error)) {
        std::cerr << "[ERROR] " << error << '\n';
        return 1;
    }

    std::cout << "Input: " << inputPath << " (" << data.rows << " rows x "
              << data.cols << " columns)\n";
    std::cout << "Start: (" << data.start.x << "," << data.start.y
              << ")  Finish: (" << data.finish.x << "," << data.finish.y << ")\n";

    if (data.grid[asSize(data.start.y - 1)][asSize(data.start.x - 1)] == '#' ||
        data.grid[asSize(data.finish.y - 1)][asSize(data.finish.x - 1)] == '#') {
        std::cout << "[NOTE] Start or finish is on an obstacle; treated as unreachable.\n";
    }

    SolveResult result;
    const auto begin = std::chrono::steady_clock::now();
    try {
        MazeSolver solver(data.rows, data.cols, data.grid, data.start, data.finish);
        result = solver.solve();
    } catch (const std::bad_alloc&) {
        std::cerr << "[ERROR] Out of memory during the search.\n";
        return 1;
    }
    const auto end = std::chrono::steady_clock::now();
    const auto elapsedMs =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count();

    if (!result.reachable) {
        std::cout << "Finish is unreachable; operation count reported as 0.\n";
    } else {
        std::cout << "Minimum operations: " << result.operations << '\n';
        std::cout << "Operation sequence: " << formatPath(result.states) << '\n';
    }
    std::cout << "Solve time: " << elapsedMs << " ms\n";

    if (!writeOutputFile(outputPath, result, error)) {
        std::cerr << "[ERROR] " << error << '\n';
        return 1;
    }
    std::cout << "Result saved to: " << outputPath << '\n';
    return 0;
}
