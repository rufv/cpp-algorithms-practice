#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>

using namespace std;

// Scheme A: Open addressing with probing
class HashSchemeA {
private:
    int s, m;
    vector<int> a;
    int d;
    int* table;
    int totalProbes;

    inline int hash(int x, int i) {
        return (static_cast<long long>(x) * a[i]) % s;
    }

public:
    HashSchemeA(int size, int maxProbes, const vector<int>& coefficients)
        : s(size), m(maxProbes), a(coefficients), totalProbes(0) {
        d = a.size();
        table = new int[s];
        memset(table, 0, sizeof(int) * s); 
    }

    ~HashSchemeA() {
        delete[] table;
    }

    int insert(int x) {
        totalProbes = 0;
        int keysToInsert[64]; // Stack for displaced keys
        int top = 0;
        keysToInsert[0] = x;
        bool allInserted = true;

        while (top >= 0 && totalProbes < m) {
            int key = keysToInsert[top--];
            int slots[4]; 
            for (int i = 0; i < d; ++i) {
                slots[i] = hash(key, i);
            }

            bool inserted = false;
            for (int i = 0; i < d && totalProbes < m; ++i) {
                ++totalProbes;
                if (table[slots[i]] == 0) {
                    table[slots[i]] = key;
                    inserted = true;
                    break;
                }
            }

            if (!inserted) {
                if (totalProbes < m) {
                    int j = slots[1] % d;
                    int slot = slots[j];
                    int displacedKey = table[slot];
                    table[slot] = key;

                    if (displacedKey != 0) {
                        if (top + 1 < 64) {
                            keysToInsert[++top] = displacedKey;
                        } else {
                            allInserted = false;
                            break;
                        }
                    }
                } else {
                    allInserted = false;
                    break;
                }
            }
        }

        return (!allInserted || top >= 0) ? m + 1 : totalProbes;
    }
};

// Scheme B: Chaining
class HashSchemeB {
private:
    int s;
    vector<int> a;
    int d;
    vector<vector<int>> table;

    inline int hash(int x, int i) {
        return (static_cast<long long>(x) * a[i]) % s;
    }

public:
    HashSchemeB(int size, const vector<int>& coefficients)
        : s(size), a(coefficients) {
        d = a.size();
        table.resize(s);
        for (auto& chain : table) {
            chain.reserve(16);
        }
    }

    int searchAndInsert(int x) {
        int comparisons = 0;
        bool found = false;
        for (int i = 0; i < d && !found; ++i) {
            int slot = hash(x, i);
            for (int key : table[slot]) {
                ++comparisons;
                if (key == x) {
                    found = true;
                    break;
                }
            }
        }
        if (found) {
            return comparisons;
        }

        int minLength = s + 1;
        int bestSlot = -1;
        int bestI = -1;
        for (int i = 0; i < d; ++i) {
            int slot = hash(x, i);
            int len = table[slot].size();
            if (len < minLength || (len == minLength && i > bestI)) {
                minLength = len;
                bestSlot = slot;
                bestI = i;
            }
        }
        table[bestSlot].push_back(x);
        return comparisons;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream fin("input.txt");
    ofstream foutA("A.txt");
    ofstream foutB("B.txt");

    int n, s, m;
    fin >> n >> s >> m;

    vector<int> coefficients;
    int a;
    while (fin >> a) {
        coefficients.push_back(a);
        if (fin.peek() == '\n' || fin.eof()) break;
    }

    vector<int> keys(n);
    for (int i = 0; i < n; ++i) {
        fin >> keys[i];
    }
    fin.close();

    HashSchemeA schemeA(s, m, coefficients);
    HashSchemeB schemeB(s, coefficients);

    for (int i = 0; i < n; ++i) {
        foutA << schemeA.insert(keys[i]) << ' ';
        foutB << schemeB.searchAndInsert(keys[i]) << ' ';
    }

    foutA.close();
    foutB.close();

    return 0;
}
