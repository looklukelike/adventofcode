#include "adventofcode2026/day03.h"

int main() {
    std::cout << "Using C++ version " << __cplusplus << std::endl;
    std::string INPUTFILE = std::filesystem::path(__FILE__).parent_path().generic_string() + "/input.txt";

    Solver solver(INPUTFILE);
    int solution = solver.Solve_Day03_part2();
    std::cout << "The Solution is: " << solution << std::endl;

    return 0;
}