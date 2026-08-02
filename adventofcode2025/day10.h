#ifndef ADVENTOFCODE_DAY10_H
#define ADVENTOFCODE_DAY10_H

#ifndef UTILS_H
#include "utils2025.h"
#endif

constexpr double EPS = 1e-9;

struct Switcher {
    std::vector<char> lights;
    std::vector<char> switches;
    std::vector<std::vector<int>> buttons;
    std::vector<int> joltages;
    int presses = 0;

    void initialise() {
        switches = std::vector<char>(lights.size(), '.');
    }

    void switchOnOff(const int& lightPos) {
        char* light = &switches[lightPos];
        if (*light == '.') {
            *light = '#';
        } else {
            *light = '.';
        }
    }

    void pressButton(const int buttonPos) {
        const std::vector<int>& button = buttons[buttonPos];
        for (const auto& pos : button) {
            switchOnOff(pos);
        }
    }

    bool isCompleted() const {
        return switches == lights;
    }

    std::vector<int> buttonToVector (const int buttonPos) const {
        std::vector<int> button = buttons[buttonPos];
        std::vector<int> v (joltages.size(), 0);
        for (int i : button) {
            v[i] = 1;
        }
        return v;
    }

    std::vector<std::vector<int>> Matrix() const {
        std::vector<std::vector<int>> matrix (joltages.size(), std::vector<int>(buttons.size(), 0));

        //Transform buttons to vectors of switches.

        for (size_t j = 0; j < buttons.size(); ++j) { // 6
            for (size_t i = 0; i < joltages.size(); ++i) { // 4
                std::vector<int> btns = buttonToVector(j); //size: 4
                matrix[i][j] = btns[i];
            }
        }

        for (int i = 0; i < joltages.size(); ++i) {
            matrix[i].push_back(joltages[i]);
        }

        return matrix;
    }

    static void rref(std::vector<std::vector<double>>& matrix) {
        int rows = matrix.size();
        int cols = matrix[0].size();
        int lead = 0;

        for (int r = 0; r < rows; ++r) {
            if (lead >= cols - 1) return;
            int i = r;
            while (std::abs(matrix[i][lead]) < EPS) {
                i++;
                if (i == rows) {
                    i = r;
                    lead++;
                    if (lead == cols - 1) return;
                }
            }
            std::swap(matrix[i], matrix[r]);

            const double lv = matrix[r][lead];
            for (int j = 0; j < cols; ++j) matrix[r][j] /= lv;

            for (int i2 = 0; i2 < rows; ++i2) {
                if (i2 != r) {
                    double lv2 = matrix[i2][lead];
                    for (int j = 0; j < cols; ++j) {
                        matrix[i2][j] -= lv2 * matrix[r][j];
                    }
                }
            }
            lead++;
        }
    }

    std::string toString() {
        std::stringstream ss;

        ss << "lights: ";
        for (const char light : lights) {
            ss << light << "";
        }
        ss << " buttons: ";
        for (auto& i : buttons) {
            ss << " ( ";
            for (const auto x : i) {
                ss << x << " ";
            }
            ss << ") ";
        }
        ss << " joltages: ";
        for (auto& joltage : joltages) {
            ss << joltage << " ";
        }
        return ss.str();
    }
};

inline long Solver::Solve_Day10_part1() {
    std::string line;

    std::vector<Switcher> switchers;

    // Parse switchers data into vector of switchers
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string chunk;
        Switcher switcher;
        while (std::getline(iss, chunk, ' ')) {
            char c = chunk[0];
            chunk = chunk.substr(1, chunk.size() - 2);
            if (c == '[') {
                for (char x : chunk) {
                    switcher.lights.push_back(x);
                }
            } else if (c == '(') {
                std::istringstream _iss(chunk);
                std::vector<int> v;
                while (std::getline(_iss, chunk, ',')) {
                    int val = std::stoi(chunk);
                    v.push_back(val);
                }
                switcher.buttons.push_back(v);
            } else if (c == '{') {
                std::istringstream _iss(chunk);
                while (std::getline(_iss, chunk, ',')) {
                    int val = std::stoi(chunk);
                    switcher.joltages.push_back(val);
                }
            }
        }
        switchers.push_back(switcher);
    }

    long presses = 0;

    // Get minimum number of button presses
    for (auto& switcher : switchers) {
        std::cout << switcher.toString() << std::endl;

        // brute force combinations of switches to find the minimum press to achieve the goal
        // starting from the lowest possible number of presses (n =1) to largest (n=buttons.size())
        int n = switcher.buttons.size();
        for (int k = 0; k <= n; ++k) {

            if (switcher.presses > 0) break; // break if the number of presses has been found

            std::vector<bool> mask(n, false);
            std::fill_n(mask.begin(), k, true);
            std::stringstream ss;

            for (auto item : mask) {
                ss << item << ",";
            }
            std::cout << ss.str() << std::endl;

            do {
                switcher.initialise(); // initialise the switcher lights to all OFF state

                for (int buttonPos = 0; buttonPos < mask.size(); ++buttonPos) {
                    if (mask[buttonPos] == true) {
                        switcher.pressButton(buttonPos);
                    }
                }
                if (switcher.isCompleted()) {
                    switcher.presses = k;
                    presses += k;
                    break;
                }
            } while (std::prev_permutation(mask.begin(), mask.end()));
        }
    }

    return presses;
}

constexpr void printMatrix(const std::vector<std::vector<double>>& A) {
    for (int k = 0; k <= A.size(); ++k) {
        for (double j : A[k]) {
            std::cout << j << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

inline void optimizeFreeVars(int free_idx,
                             const std::vector<int>& free_vars,
                             const std::vector<int>& pivot_col,
                             const std::vector<std::vector<double>>& A,
                             std::vector<double>& current_b,
                             unsigned int num_vars, int active_rows,
                             long long& min_presses, long& max_presses, bool& solution_found) {

    // Base Case: All free variables have assigned values. Now check dependent pivots.
    if (free_idx == free_vars.size()) {
        std::vector<double> b = current_b;
        bool valid = true;

        for (int r = 0; r < active_rows; ++r) {
            int p_col = pivot_col[r];
            if (p_col == -1) continue; // Row of zeros

            double target = A[r][num_vars]; // Augmented column constant

            // Subtract contributions from all free variables
            for (int f_var : free_vars) {
                target -= A[r][f_var] * b[f_var];
            }

            // Must be non-negative and close to an integer
            if (target < -1e-9 || std::abs(target - std::round(target)) > 1e-9) {
                valid = false;
                break;
            }
            b[p_col] = std::round(target);
        }

        if (valid) {
            long long current_presses = 0;
            for (double val : b) current_presses += static_cast<long long>(val);
            if (current_presses < min_presses) {
                min_presses = current_presses;
                solution_found = true;
            }
        }
        return;
    }

    // Recursively try press counts for the current free variable
    int current_free_var = free_vars[free_idx];

    // 15 is an arbitrary cap based on your problem constraints.
    // You can dynamically set this to the maximum joltage value in the target vector.
    for (int val = 0; val <= 260; ++val) {
        current_b[current_free_var] = val;
        optimizeFreeVars(free_idx + 1, free_vars, pivot_col, A, current_b, num_vars, active_rows, min_presses, max_presses, solution_found);
    }
}

inline long Solver::Solve_Day10_part2() {
    std::string line;

    std::vector<Switcher> switchers;

    // Parse switchers data into vector of switchers
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string chunk;
        Switcher switcher;
        while (std::getline(iss, chunk, ' ')) {
            char c = chunk[0];
            chunk = chunk.substr(1, chunk.size() - 2);
            if (c == '[') {
                for (char x : chunk) {
                    switcher.lights.push_back(x);
                }
            } else if (c == '(') {
                std::istringstream _iss(chunk);
                std::vector<int> v;
                while (std::getline(_iss, chunk, ',')) {
                    int val = std::stoi(chunk);
                    v.push_back(val);
                }
                switcher.buttons.push_back(v);
            } else if (c == '{') {
                std::istringstream _iss(chunk);
                while (std::getline(_iss, chunk, ',')) {
                    int val = std::stoi(chunk);
                    switcher.joltages.push_back(val);
                }
            }
        }
        switchers.push_back(switcher);
    }

    long long total_presses = 0;

    for (auto& switcher : switchers) {

        // Print out machine information
        std::cout << switcher.toString() << std::endl;

        // Dynamically grab dimensions for this specific machine
        unsigned int num_channels = switcher.joltages.size();
        unsigned int num_vars = switcher.buttons.size();

        // Build Augmented Matrix: Rows = Channels, Columns = Buttons + 1 (Constant Column)
        std::vector<std::vector<double>> A_augmented(num_channels, std::vector<double>(num_vars + 1, 0.0));

        for (int j = 0; j < num_channels; ++j) {
            for (int i = 0; i < num_vars; ++i) {
                // Check if button i contains channel j
                if (std::ranges::find(switcher.buttons[i], j) != switcher.buttons[i].end()) {
                    A_augmented[j][i] = 1.0;
                }
            }
            A_augmented[j][num_vars] = switcher.joltages[j]; // Set target value
        }

        // printMatrix(A_augmented);
        Switcher::rref(A_augmented);

        // Dynamically track pivot columns and free variables
        std::vector<int> pivot_col(num_channels, -1);
        std::vector<bool> is_free(num_vars, true);

        int row = 0;
        for (int col = 0; col < num_vars && row < num_channels; ++col) {
            if (std::abs(A_augmented[row][col] - 1.0) < 1e-9) {
                pivot_col[row] = col;
                is_free[col] = false;
                row++;
            }
        }

        std::vector<int> free_vars;
        for (int i = 0; i < num_vars; ++i) {
            if (is_free[i]) free_vars.push_back(i);
        }

        // Optimize using the recursive backtracking search
        long long min_presses = 1e18; // Use a high infinity value
        long max_presses = *std::ranges::max_element(switcher.joltages);
        bool solution_found = false;
        std::vector<double> current_b(num_vars, 0.0);

        optimizeFreeVars(0, free_vars, pivot_col, A_augmented, current_b, num_vars, row, min_presses, max_presses, solution_found);

        if (solution_found) {
            std::cout << "Machine optimal presses: " << min_presses << "\n";
            total_presses += min_presses;
        } else {
            std::cout << "Machine has no valid configuration.\n";
        }
    }

    return total_presses;

}
#endif //ADVENTOFCODE_DAY10_H