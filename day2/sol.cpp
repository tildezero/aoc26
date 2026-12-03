#include <fstream>
#include <unordered_map>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <iterator>
#include <string>

using namespace std;

int main(void) {
    ifstream ifs ("in.txt");

    unordered_map<string, unordered_map<string, int>> lookup = 
    {
        {"r",
            {
                {"r", 6},
                {"o", 1},
                {"y", 2},
                {"g", 3},
                {"b", 4},
                {"v", 5}
            }
        },
        {"o",
            {
                {"r", 5},
                {"o", 6},
                {"y", 1},
                {"g", 2},
                {"b", 3},
                {"v", 4}
            }
        },
        {"y",
            {
                {"r", 4},
                {"o", 5},
                {"y", 6},
                {"g", 1},
                {"b", 2},
                {"v", 3}
            }
        },
        {"g",
            {
                {"r", 3},
                {"o", 4},
                {"y", 5},
                {"g", 6},
                {"b", 1},
                {"v", 2}
            }
        },
        {"b",
            {
                {"r", 2},
                {"o", 3},
                {"y", 4},
                {"g", 5},
                {"b", 6},
                {"v", 1},
            }
        },
        {"v",
            {
                {"r", 1},
                {"o", 2},
                {"y", 3},
                {"g", 4},
                {"b", 5},
                {"v", 6}
            }
        }
    };

    string program;
    if (ifs.is_open()) {
        ifs >> program; // its all on one line
    }

    string current = "r";
    long distance = 0;
    unordered_map<string, int> frequencies;
    for (int i = 0; i < program.size(); i++) {
        string next{program[i]};
        distance += lookup[current][next];
        frequencies[next]++;
        current = next;
    }

    cout << "part 1: " << distance << endl;

    // for part 2: optimal is red -> violet -> blue -> green -> yellow -> orange
    string rearranged_program = string(frequencies["r"], 'r');
    rearranged_program += string(frequencies["v"], 'v');
    rearranged_program += string(frequencies["b"], 'b');
    rearranged_program += string(frequencies["g"], 'g');
    rearranged_program += string(frequencies["y"], 'y');
    rearranged_program += string(frequencies["o"], 'o');
    long rearranged_distance = 0;
    current = "r";
    for (int j = 0; j < rearranged_program.size(); j++) {
        string next{rearranged_program[j]};
        rearranged_distance += lookup[current][next];
        current = next;
    }
    
    cout << "part 2: " << rearranged_distance << endl;

    return 0;
}
