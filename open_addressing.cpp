#include <iostream>
#include <vector>
using namespace std;

class LinearProbingHash {
    static const int SIZE = 11;
    vector<int> table;
    vector<bool> occupied;
    int hashFunction(int key) const { return ((key % SIZE) + SIZE) % SIZE; }
public:
    LinearProbingHash(): table(SIZE), occupied(SIZE, false) {}
    bool insert(int key) {
        int start = hashFunction(key);
        for (int i = 0; i < SIZE; ++i) {
            int index = (start + i) % SIZE; // linear probing
            if (!occupied[index]) {
                table[index] = key; occupied[index] = true; return true;
            }
            if (table[index] == key) return true;
        }
        return false;
    }
    bool search(int key) const {
        int start = hashFunction(key);
        for (int i = 0; i < SIZE; ++i) {
            int index = (start + i) % SIZE;
            if (!occupied[index]) return false;
            if (table[index] == key) return true;
        }
        return false;
    }
    void display() const {
        for (int i = 0; i < SIZE; ++i) {
            cout << i << ": ";
            if (occupied[i]) cout << table[i]; else cout << "EMPTY";
            cout << '\n';
        }
    }
};
int main() {
    LinearProbingHash h;
    for (int x : {22, 33, 44, 55, 66}) h.insert(x);
    h.display();
    cout << "Search 44: " << (h.search(44) ? "Found" : "Not found") << '\n';
}
