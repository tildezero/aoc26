// reader's note: this is a faithful recreation as i deleted the original, ./original.a.out is the original programs executable

#include <fstream>
#include <iostream>
#include <utility>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main(void) {
    ifstream ifs ("in.txt");

    unordered_map<int, int> frequencies;

    if (ifs.is_open()) {
        string line;
        while (ifs >> line) {
            int num = stoi(line);
            frequencies[num]++;
        }
    }

    ifs.close();

    long smallest_product = 1;
    long biggest_product = 1;

    for (int i = 0; i < 3; i++) {
        auto biggest_pointer = max_element(frequencies.begin(), frequencies.end(), [](pair<int, int> a, pair<int, int> b) {
            return a.second < b.second;
        });
        auto smallest_pointer = min_element(frequencies.begin(), frequencies.end(), [](pair<int, int> a, pair<int, int> b) {
            return a.second < b.second;
        });

        auto biggest_pair = *biggest_pointer;
        auto smallest_pair = *smallest_pointer;

        biggest_product *= biggest_pair.first;
        smallest_product *= smallest_pair.first;

        frequencies.erase(biggest_pair.first);
        frequencies.erase(smallest_pair.first);
 
    }

    cout << "part 1: " << biggest_product << endl;
    cout << "part 2: " << smallest_product << endl;

    return 0;
}
