#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

int main() {
    ifstream fileA("A.txt");
    int nA;
    fileA >> nA;
    vector<int> a(nA);
    for (int i = 0; i < nA; ++i) {
        fileA >> a[i];
    }
    fileA.close();

    ifstream fileB("B.txt");
    int nB;
    fileB >> nB;
    vector<int> b(nB);
    set<int> bSet; 
    vector<int> bOrder;  
    for (int i = 0; i < nB; ++i) {
        fileB >> b[i];
        if (bSet.find(b[i]) == bSet.end()) {
            bOrder.push_back(b[i]); 
            bSet.insert(b[i]);   
        }
    }
    fileB.close();

    map<int, int> aCount;
    for (int val : a) {
        aCount[val]++;
    }

    vector<int> result;

    for (int val : bOrder) {
        while (aCount[val] > 0) {
            result.push_back(val);
            aCount[val]--;
        }
    }

    vector<int> rest;
    for (auto &pair : aCount) {
        while (pair.second-- > 0) {
            rest.push_back(pair.first);
        }
    }
    sort(rest.begin(), rest.end());

    result.insert(result.end(), rest.begin(), rest.end());

    ofstream outFile("output.txt");
    for (size_t i = 0; i < result.size(); ++i) {
        outFile << result[i];
        if (i + 1 < result.size()) {
            outFile << ' ';
        }
    }
    outFile.close();

    return 0;
}
