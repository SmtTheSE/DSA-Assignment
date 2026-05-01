// Swift-Load Logistics: Cargo Management, Routing, and Inventory Search
// Unit 19: Data Structures & Algorithms - Final Assignment
// Implements: Goods ADT, AVL Tree, FIFO Queue, Stack, Bubble Sort,
//             QuickSort, Dijkstra's Algorithm, A*, execution timing

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <map>
#include <limits>
#include <chrono>
#include <algorithm>
#include <iomanip>
using namespace std;

// ============================================================
// GOODS CLASS (Encapsulation & Information Hiding - P1, M3)
// ============================================================
class Goods {
private:
    int id;
    string name;
    string type;
    double weight;

public:
    Goods() : id(0), name(""), type(""), weight(0.0) {}
    Goods(int id, string name, string type, double weight)
        : id(id), name(name), type(type), weight(weight) {}

    int getId() const { return id; }
    string getName() const { return name; }
    string getType() const { return type; }
    double getWeight() const { return weight; }

    bool updateWeight(double newWeight) {
        if (newWeight <= 0.0) {
            cout << "[Error] Weight must be positive. Update rejected.\n";
            return false;
        }
        weight = newWeight;
        return true;
    }

    bool isValid() const {
        if (id <= 0) {
            cout << "[Error] Invalid goods entry rejected: ID must be positive (got " << id << ").\n";
            return false;
        }
        if (name.empty()) {
            cout << "[Error] Invalid goods entry rejected: Name cannot be empty.\n";
            return false;
        }
        if (type.empty()) {
            cout << "[Error] Invalid goods entry rejected: Type cannot be empty.\n";
            return false;
        }
        if (weight <= 0.0) {
            cout << "[Error] Invalid goods entry rejected: Weight must be positive (got " << weight << ").\n";
            return false;
        }
        return true;
    }

    void displayGoods() const {
        cout << "  ID: " << id << " | Name: " << name
             << " | Type: " << type << " | Weight: " << weight << " kg\n";
    }
};

// ============================================================
// AVL TREE (P4, M4, D3, D4)
// ============================================================
struct AVLNode {
    Goods data;
    AVLNode* left;
    AVLNode* right;
    int height;
    AVLNode(Goods g) : data(g), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    AVLNode* root;

    int height(AVLNode* n) {
        return n ? n->height : 0;
    }

    int getBalance(AVLNode* n) {
        return n ? height(n->left) - height(n->right) : 0;
    }

    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;
        return x;
    }

    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;
        return y;
    }

    AVLNode* insert(AVLNode* node, Goods item, bool& inserted) {
        if (!node) {
            inserted = true;
            return new AVLNode(item);
        }
        if (item.getId() < node->data.getId())
            node->left = insert(node->left, item, inserted);
        else if (item.getId() > node->data.getId())
            node->right = insert(node->right, item, inserted);
        else {
            cout << "[Error] Duplicate ID " << item.getId() << " rejected.\n";
            inserted = false;
            return node;
        }

        node->height = max(height(node->left), height(node->right)) + 1;
        int balance = getBalance(node);

        // LL
        if (balance > 1 && item.getId() < node->left->data.getId())
            return rotateRight(node);
        // RR
        if (balance < -1 && item.getId() > node->right->data.getId())
            return rotateLeft(node);
        // LR
        if (balance > 1 && item.getId() > node->left->data.getId()) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        // RL
        if (balance < -1 && item.getId() < node->right->data.getId()) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    AVLNode* search(AVLNode* node, int id) const {
        if (!node) return nullptr;
        if (id == node->data.getId()) return node;
        if (id < node->data.getId()) return search(node->left, id);
        return search(node->right, id);
    }

    void inorder(AVLNode* node) const {
        if (!node) return;
        inorder(node->left);
        node->data.displayGoods();
        inorder(node->right);
    }

    // Linear search helper for comparison timing
    void collectAll(AVLNode* node, vector<Goods>& out) const {
        if (!node) return;
        collectAll(node->left, out);
        out.push_back(node->data);
        collectAll(node->right, out);
    }

public:
    AVLTree() : root(nullptr) {}

    bool insertGoods(Goods item, bool silent = false) {
        if (!item.isValid()) return false;
        bool inserted = false;
        root = insert(root, item, inserted);
        if (inserted && !silent)
            cout << "[OK] Inserted: ID " << item.getId() << " (" << item.getName() << ")\n";
        return inserted;
    }

    bool searchGoods(int id, bool silent = false) const {
        if (!root) {
            if (!silent) cout << "[Info] Inventory is empty.\n";
            return false;
        }
        AVLNode* result = search(root, id);
        if (result) {
            if (!silent) {
                cout << "[Found] ";
                result->data.displayGoods();
            }
            return true;
        }
        if (!silent) cout << "[Not Found] Goods item with ID " << id << " does not exist.\n";
        return false;
    }

    void displayInventory() const {
        if (!root) {
            cout << "[Info] Inventory is empty.\n";
            return;
        }
        cout << "  --- Inventory (in-order by ID) ---\n";
        inorder(root);
    }

    // Returns all items for timing comparison
    vector<Goods> getAllItems() const {
        vector<Goods> items;
        collectAll(root, items);
        return items;
    }
};

// ============================================================
// FIFO QUEUE for Truck Management (M1)
// ============================================================
class TruckQueue {
private:
    queue<string> q;
public:
    void enqueue(const string& truckId) {
        q.push(truckId);
        cout << "  enqueue(" << truckId << ") -> Queue: ";
        printQueue();
    }

    void dequeue() {
        if (q.empty()) {
            cout << "[Error] Queue is empty, cannot dequeue.\n";
            return;
        }
        string truck = q.front();
        q.pop();
        cout << "  dequeue() -> " << truck << " enters loading bay. Queue: ";
        printQueue();
    }

    void printQueue() const {
        queue<string> tmp = q;
        if (tmp.empty()) { cout << "[empty]\n"; return; }
        while (!tmp.empty()) {
            cout << tmp.front();
            tmp.pop();
            if (!tmp.empty()) cout << " -> ";
        }
        cout << "\n";
    }
};

// ============================================================
// ARRAY-BASED STACK for LIFO Loading (P2, P3)
// ============================================================
class GoodsStack {
private:
    vector<Goods> items;
    int maxSize;
public:
    GoodsStack(int capacity) : maxSize(capacity) {}

    bool isEmpty() const { return items.empty(); }
    bool isFull() const { return (int)items.size() >= maxSize; }

    bool push(const Goods& item) {
        if (isFull()) {
            cout << "[Error] Stack overflow: cannot push " << item.getName() << ".\n";
            return false;
        }
        items.push_back(item);
        cout << "  push(" << item.getName() << ") onto stack. Top = " << item.getName() << "\n";
        return true;
    }

    bool pop() {
        if (isEmpty()) {
            cout << "[Error] Stack underflow: stack is empty.\n";
            return false;
        }
        cout << "  pop() -> removed " << items.back().getName() << " from stack.\n";
        items.pop_back();
        return true;
    }

    void peek() const {
        if (isEmpty()) { cout << "[Error] Stack is empty, cannot peek.\n"; return; }
        cout << "  peek() -> top item: " << items.back().getName() << "\n";
    }

    void display() const {
        if (isEmpty()) { cout << "  Stack: [empty]\n"; return; }
        cout << "  Stack (top to bottom): ";
        for (int i = (int)items.size()-1; i >= 0; --i) {
            cout << items[i].getName();
            if (i > 0) cout << " | ";
        }
        cout << "\n";
    }
};

// ============================================================
// SORTING: BUBBLE SORT & QUICKSORT (M2)
// ============================================================
void bubbleSortDescending(vector<double>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] < arr[j+1]) {
                swap(arr[j], arr[j+1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

int partitionDesc(vector<double>& arr, int low, int high) {
    double pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] >= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i+1], arr[high]);
    return i + 1;
}

void quickSortDescending(vector<double>& arr, int low, int high) {
    if (low < high) {
        int pi = partitionDesc(arr, low, high);
        quickSortDescending(arr, low, pi - 1);
        quickSortDescending(arr, pi + 1, high);
    }
}

void printWeights(const vector<double>& arr) {
    for (int i = 0; i < (int)arr.size(); i++) {
        cout << arr[i];
        if (i < (int)arr.size()-1) cout << ", ";
    }
    cout << "\n";
}

// ============================================================
// DIJKSTRA'S ALGORITHM (D1)
// ============================================================
struct Edge { string to; int cost; };

map<string, vector<Edge>> buildGraph() {
    map<string, vector<Edge>> g;
    g["W"] = {{"A",4}, {"B",2}};
    g["A"] = {{"W",4}, {"B",1}, {"C",3}, {"D",10}};
    g["B"] = {{"W",2}, {"A",1}, {"C",7}, {"D",8}};
    g["C"] = {{"A",3}, {"B",7}, {"D",2}};
    g["D"] = {{"A",10}, {"B",8}, {"C",2}};
    return g;
}

void dijkstra(const map<string, vector<Edge>>& graph, const string& start, const string& dest) {
    map<string, int> dist;
    map<string, string> prev;
    for (auto& p : graph) dist[p.first] = INT_MAX;
    dist[start] = 0;

    // min-heap: (cost, node)
    priority_queue<pair<int,string>, vector<pair<int,string>>, greater<>> pq;
    pq.push({0, start});

    cout << "\n  Dijkstra from " << start << " to " << dest << ":\n";
    cout << "  " << left << setw(8) << "Step" << setw(12) << "Visited" << "Distances\n";
    int step = 0;

    while (!pq.empty()) {
        auto [cost, u] = pq.top(); pq.pop();
        if (cost > dist[u]) continue;

        cout << "  " << setw(8) << ++step << setw(12) << u;
        for (auto& [node, d] : dist)
            cout << node << "=" << (d==INT_MAX ? string("inf") : to_string(d)) << " ";
        cout << "\n";

        for (auto& e : graph.at(u)) {
            if (dist[u] + e.cost < dist[e.to]) {
                dist[e.to] = dist[u] + e.cost;
                prev[e.to] = u;
                pq.push({dist[e.to], e.to});
            }
        }
    }

    // Reconstruct path
    vector<string> path;
    for (string at = dest; !at.empty(); at = prev.count(at) ? prev[at] : "") {
        path.push_back(at);
        if (at == start) break;
        if (!prev.count(at)) { path.clear(); break; }
    }
    reverse(path.begin(), path.end());
    cout << "  Shortest path: ";
    for (int i = 0; i < (int)path.size(); i++) {
        cout << path[i];
        if (i < (int)path.size()-1) cout << " -> ";
    }
    cout << " | Total cost: " << dist[dest] << "\n";
}

// ============================================================
// A* ALGORITHM (D1)
// ============================================================
void astar(const map<string, vector<Edge>>& graph, const string& start, const string& dest) {
    map<string, int> h = {{"W",6},{"A",4},{"B",5},{"C",2},{"D",0}};
    map<string, int> g;
    map<string, string> prev;
    for (auto& p : graph) g[p.first] = INT_MAX;
    g[start] = 0;

    priority_queue<pair<int,string>, vector<pair<int,string>>, greater<>> open;
    open.push({h[start], start});

    cout << "\n  A* from " << start << " to " << dest << ":\n";
    cout << "  " << left << setw(6) << "Step" << setw(10) << "Node" << "f=g+h\n";
    int step = 0;

    while (!open.empty()) {
        auto [f, u] = open.top(); open.pop();
        cout << "  " << setw(6) << ++step << setw(10) << u
             << "f=" << f << " (g=" << g[u] << "+h=" << h[u] << ")\n";
        if (u == dest) break;
        for (auto& e : graph.at(u)) {
            int ng = g[u] + e.cost;
            if (ng < g[e.to]) {
                g[e.to] = ng;
                prev[e.to] = u;
                open.push({ng + h[e.to], e.to});
            }
        }
    }

    vector<string> path;
    for (string at = dest; !at.empty(); at = prev.count(at) ? prev[at] : "") {
        path.push_back(at);
        if (at == start) break;
        if (!prev.count(at)) { path.clear(); break; }
    }
    reverse(path.begin(), path.end());
    cout << "  A* path: ";
    for (int i = 0; i < (int)path.size(); i++) {
        cout << path[i];
        if (i < (int)path.size()-1) cout << " -> ";
    }
    cout << " | Total cost: " << g[dest] << "\n";
}

// ============================================================
// TIMING: AVL SEARCH vs LINEAR SEARCH (P7, D3)
// ============================================================
void timingComparison(const AVLTree& tree) {
    vector<Goods> items = tree.getAllItems();
    if (items.empty()) { cout << "[Info] No items to time.\n"; return; }

    int searchIdSmall = items.back().getId();
    
    auto avlStartSmall = chrono::high_resolution_clock::now();
    bool avlFoundSmall = tree.searchGoods(searchIdSmall, true);
    auto avlEndSmall = chrono::high_resolution_clock::now();

    auto linStartSmall = chrono::high_resolution_clock::now();
    bool linFoundSmall = false;
    for (auto& g : items) {
        if (g.getId() == searchIdSmall) { linFoundSmall = true; break; }
    }
    auto linEndSmall = chrono::high_resolution_clock::now();

    cout << "  --- Small Dataset (n = " << items.size() << ") ---\n";
    cout << "  AVL search time    : " << chrono::duration_cast<chrono::microseconds>(avlEndSmall - avlStartSmall).count() << " microseconds\n";
    cout << "  Linear search time : " << chrono::duration_cast<chrono::microseconds>(linEndSmall - linStartSmall).count() << " microseconds\n\n";

    int numItems = 10000;
    cout << "  --- Large Dataset (n = " << numItems << ") ---\n";
    cout << "  Generating dataset...\n";
    
    AVLTree largeTree;
    vector<Goods> linearList;
    for (int i = 1; i <= numItems; i++) {
        Goods g(i, "Item_" + to_string(i), "General", 1.0);
        largeTree.insertGoods(g, true);
        linearList.push_back(g);
    }
    
    int searchId = 9999; // Search for an item near the end to demonstrate O(n) worst-case
    
    auto avlStart = chrono::high_resolution_clock::now();
    bool avlFound = largeTree.searchGoods(searchId, true);
    auto avlEnd = chrono::high_resolution_clock::now();

    auto linStart = chrono::high_resolution_clock::now();
    bool linFound = false;
    for (auto& g : linearList) {
        if (g.getId() == searchId) { linFound = true; break; }
    }
    auto linEnd = chrono::high_resolution_clock::now();

    cout << "  AVL tree search time  : " << chrono::duration_cast<chrono::microseconds>(avlEnd - avlStart).count() << " microseconds\n";
    cout << "  Linear search time    : " << chrono::duration_cast<chrono::microseconds>(linEnd - linStart).count() << " microseconds\n";
    cout << "  AVL is O(log n), linear is O(n).\n";
}

// ============================================================
// MAIN: TEST CASES T1-T8
// ============================================================
int main() {
    cout << "================================================================\n";
    cout << "  Swift-Load Logistics - DSA Final Assignment\n";
    cout << "  Unit 19: Data Structures & Algorithms\n";
    cout << "================================================================\n\n";

    AVLTree inventory;

    // --- T1: Insert valid goods ---
    cout << "=== T1: Insert valid goods ===\n";
    inventory.insertGoods(Goods(50, "Laptop", "Electronics", 2.5));
    cout << "\n";

    // --- T2: Insert multiple goods triggering rotations ---
    cout << "=== T2: Insert multiple goods (triggers AVL rotations) ===\n";
    inventory.insertGoods(Goods(30, "Rice Bag", "Food", 25.0));
    inventory.insertGoods(Goods(20, "Medicine Box", "Medical", 5.0));  // LL rotation
    inventory.insertGoods(Goods(40, "Chair", "Furniture", 12.0));
    inventory.insertGoods(Goods(10, "Bread Crate", "Food", 8.0));
    inventory.insertGoods(Goods(60, "Monitor", "Electronics", 6.5));
    inventory.insertGoods(Goods(70, "Printer", "Electronics", 9.0));   // RR rotation
    inventory.insertGoods(Goods(25, "Bandage Pack", "Medical", 1.2));  // LR case
    cout << "\n";

    // --- T3: Search existing item ---
    cout << "=== T3: Search existing item (ID 40) ===\n";
    inventory.searchGoods(40);
    cout << "\n";

    // --- T4: Search non-existing item ---
    cout << "=== T4: Search non-existing item (ID 999) ===\n";
    inventory.searchGoods(999);
    cout << "\n";

    // --- T5: Insert invalid goods ---
    cout << "=== T5: Insert invalid goods (error handling) ===\n";
    inventory.insertGoods(Goods(-5, "BadItem", "Test", 10.0));  // negative ID
    inventory.insertGoods(Goods(100, "", "Electronics", 5.0));   // empty name
    inventory.insertGoods(Goods(101, "Widget", "", 5.0));         // empty type
    inventory.insertGoods(Goods(102, "NegWeight", "Test", -3.0));// negative weight
    cout << "\n";

    // --- T6: Insert duplicate ID ---
    cout << "=== T6: Insert duplicate ID ===\n";
    inventory.insertGoods(Goods(50, "Another Laptop", "Electronics", 3.0));
    cout << "\n";

    // --- T7: Display inventory (in-order) ---
    cout << "=== T7: Display inventory (ascending ID order) ===\n";
    inventory.displayInventory();
    cout << "\n";

    // --- T8: AVL search vs linear search timing ---
    cout << "=== T8: AVL search vs linear search timing ===\n";
    timingComparison(inventory);
    cout << "\n";

    // ============================================================
    // FIFO QUEUE DEMO (M1)
    // ============================================================
    cout << "================================================================\n";
    cout << "  FIFO QUEUE: Truck Loading Bay\n";
    cout << "================================================================\n";
    TruckQueue bay;
    bay.enqueue("T101");
    bay.enqueue("T102");
    bay.enqueue("T103");
    bay.dequeue();
    bay.enqueue("T104");
    bay.dequeue();
    cout << "\n";

    // ============================================================
    // STACK DEMO (P2, P3)
    // ============================================================
    cout << "================================================================\n";
    cout << "  STACK: LIFO Cargo Loading\n";
    cout << "================================================================\n";
    GoodsStack cargoStack(5);
    cargoStack.push(Goods(1, "Box A", "General", 10.0));
    cargoStack.push(Goods(2, "Box B", "General", 15.0));
    cargoStack.push(Goods(3, "Box C", "General", 8.0));
    cargoStack.peek();
    cargoStack.display();
    cargoStack.pop();
    cargoStack.display();
    // Test overflow
    GoodsStack smallStack(2);
    smallStack.push(Goods(1, "Item1", "Test", 1.0));
    smallStack.push(Goods(2, "Item2", "Test", 2.0));
    smallStack.push(Goods(3, "Item3 (overflow)", "Test", 3.0));
    // Test underflow
    GoodsStack emptyStack(3);
    emptyStack.pop();
    emptyStack.peek();
    cout << "\n";

    // ============================================================
    // SORTING DEMO (M2)
    // ============================================================
    cout << "================================================================\n";
    cout << "  SORTING: 12 Cargo Weights (Descending)\n";
    cout << "================================================================\n";
    vector<double> weights = {42, 15, 78, 23, 56, 90, 11, 67, 34, 85, 29, 50};
    cout << "  Original : "; printWeights(weights);

    vector<double> bubbleArr = weights;
    auto bStart = chrono::high_resolution_clock::now();
    bubbleSortDescending(bubbleArr);
    auto bEnd = chrono::high_resolution_clock::now();
    cout << "  Bubble   : "; printWeights(bubbleArr);
    cout << "  Bubble Sort time: "
         << chrono::duration_cast<chrono::microseconds>(bEnd-bStart).count()
         << " microseconds\n";

    vector<double> quickArr = weights;
    auto qStart = chrono::high_resolution_clock::now();
    quickSortDescending(quickArr, 0, quickArr.size()-1);
    auto qEnd = chrono::high_resolution_clock::now();
    cout << "  QuickSort: "; printWeights(quickArr);
    cout << "  QuickSort time  : "
         << chrono::duration_cast<chrono::microseconds>(qEnd-qStart).count()
         << " microseconds\n";
    cout << "\n";

    // ============================================================
    // DIJKSTRA'S + A* ROUTING (D1)
    // ============================================================
    cout << "================================================================\n";
    cout << "  ROUTING ALGORITHMS: Delivery Route W -> D\n";
    cout << "================================================================\n";
    cout << "  Graph edges: W-A=4, W-B=2, A-B=1, A-C=3, A-D=10,\n";
    cout << "               B-C=7, B-D=8, C-D=2\n";
    auto graph = buildGraph();
    dijkstra(graph, "W", "D");
    astar(graph, "W", "D");
    cout << "\n";

    // ============================================================
    // BIG-O SUMMARY (P6)
    // ============================================================
    cout << "================================================================\n";
    cout << "  BIG-O COMPLEXITY SUMMARY\n";
    cout << "================================================================\n";
    cout << "  Operation             | Complexity\n";
    cout << "  ----------------------|------------------\n";
    cout << "  Queue enqueue/dequeue | O(1)\n";
    cout << "  Stack push/pop        | O(1)\n";
    cout << "  Bubble Sort           | O(n^2)\n";
    cout << "  QuickSort (avg)       | O(n log n)\n";
    cout << "  Linear search         | O(n)\n";
    cout << "  AVL search/insert     | O(log n)\n";
    cout << "  Dijkstra (PQ)         | O((V+E) log V)\n";
    cout << "\n";

    cout << "================================================================\n";
    cout << "  All tests complete. See output above for results.\n";
    cout << "================================================================\n";
    return 0;
}
