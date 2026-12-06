#include <iostream>
#include <vector>
#include <list>
using namespace std;

class HashTable {
    static const int SIZE = 10;
    vector<list<int>> table;
    int hashFunction(int key) const { return ((key % SIZE) + SIZE) % SIZE; }
public:
    HashTable(): table(SIZE) {}
    void insert(int key) {
        int index = hashFunction(key);
        for (int x : table[index]) if (x == key) return;
        table[index].push_back(key);
    }
    bool search(int key) const {
        int index = hashFunction(key);
        for (int x : table[index]) if (x == key) return true;
        return false;
    }
    void remove(int key) { table[hashFunction(key)].remove(key); }
    void display() const {
        for (int i = 0; i < SIZE; ++i) {
            cout << i << ": ";
            for (int x : table[i]) cout << x << " -> ";
            cout << "NULL\n";
        }
    }
};
int main() {
    HashTable h;
    for (int x : {15, 25, 35, 12, 22}) h.insert(x);
    h.display();
    cout << "Search 25: " << (h.search(25) ? "Found" : "Not found") << '\n';
    h.remove(25); cout << "After deletion:\n"; h.display();
}
