#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <algorithm>

int main() {
    std::ifstream inFile("input.txt"); 
    std::ofstream outFile("output.txt"); 

    int n;
    inFile >> n;

    std::vector<int> numbers(n);
    for (int i = 0; i < n; ++i) {
        inFile >> numbers[i];
    }

    std::map<int, int> frequency_map;
    for (int num : numbers) {
        frequency_map[num]++;
    }

    std::vector<std::pair<int, int>> sorted_frequency(frequency_map.begin(), frequency_map.end());

    std::sort(sorted_frequency.begin(), sorted_frequency.end(), [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
        if (a.second == b.second) {
            return a.first < b.first; 
        }
        return a.second > b.second; 
    });

     bool first = true;

    for (const auto& item : sorted_frequency) {
        for (int i = 0; i < item.second; ++i) {
            if (!first) {
                outFile << " ";
            }
            outFile << item.first;
            first = false;
        }
    }

    return 0;
}
