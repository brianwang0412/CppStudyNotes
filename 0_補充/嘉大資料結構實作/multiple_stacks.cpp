// Multiple Stacks - Data Structures Chapter 3 (pp. 52-56)
// C++17: g++ -std=c++17 -Wall -Wextra -pedantic multiple_stacks.cpp -o multiple_stacks
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

constexpr int MEMORY_SIZE = 100;
constexpr int MAX_STACKS = 101; // 100 stacks + sentinel boundary[n]

struct element {
    int key;
};

element memory[MEMORY_SIZE];
int top[MAX_STACKS];
int boundary[MAX_STACKS];
int n = 0;

// From the textbook initialization (p. 54): every stack starts empty.
void initialize(int stackCount) {
    if (stackCount < 1 || stackCount > MEMORY_SIZE)
        throw invalid_argument("Number of stacks must be between 1 and 100.");
    n = stackCount;
    top[0] = boundary[0] = -1;
    for (int i = 1; i < n; ++i)
        top[i] = boundary[i] = (MEMORY_SIZE / n) * i;
    boundary[n] = MEMORY_SIZE - 1;
}

void checkStackNumber(int i) {
    if (i < 0 || i >= n)
        throw out_of_range("Invalid stack number.");
}

// The textbook calls stackFull/stackEmpty without supplying implementations.
// This example reports errors and DOES NOT relocate neighboring stacks.
[[noreturn]] void stackFull(int i) {
    throw overflow_error("Stack " + to_string(i) + " is full (fixed partition).");
}

[[noreturn]] element stackEmpty(int i) {
    throw underflow_error("Stack " + to_string(i) + " is empty.");
}

// Textbook Program 3.16 (p. 55)
void push(int i, element item) {
    checkStackNumber(i);
    if (top[i] == boundary[i + 1])
        stackFull(i);
    memory[++top[i]] = item; // Increment top FIRST, then store.
}

// Textbook Program 3.17 (p. 55)
element pop(int i) {
    checkStackNumber(i);
    if (top[i] == boundary[i])
        return stackEmpty(i);
    return memory[top[i]--]; // Read/return FIRST, then decrement top.
}

bool isEmpty(int i) {
    checkStackNumber(i);
    return top[i] == boundary[i];
}

bool isFull(int i) {
    checkStackNumber(i);
    return top[i] == boundary[i + 1];
}

int sizeOf(int i) {
    checkStackNumber(i);
    return top[i] - boundary[i];
}

void printStacks() {
    for (int i = 0; i < n; ++i) {
        cout << "Stack " << i << " (boundary=" << boundary[i]
             << ", top=" << top[i] << ", limit=" << boundary[i + 1]
             << ", size=" << sizeOf(i) << "): [bottom] ";
        for (int j = boundary[i] + 1; j <= top[i]; ++j)
            cout << memory[j].key << ' ';
        cout << "[top]\n";
    }
}

void require(bool cond, const string& what) {
    if (!cond) throw runtime_error("TEST FAILED: " + what);
    cout << "[PASS] " << what << '\n';
}

void runTests() {
    cout << "=== Automatic tests ===\n";
    initialize(3);
    require(isEmpty(0) && isEmpty(1) && isEmpty(2), "All stacks initially empty");
    push(0, {10}); push(0, {20}); push(1, {100}); push(2, {999});
    require(sizeOf(0) == 2 && sizeOf(1) == 1 && sizeOf(2) == 1,
            "Independent stack sizes");
    require(pop(0).key == 20 && pop(0).key == 10, "Stack 0 is LIFO");
    require(pop(1).key == 100 && pop(2).key == 999, "Stacks do not interfere");
    try {
        pop(0);
        require(false, "Popping empty stack must fail");
    } catch (const underflow_error&) {
        require(true, "Empty stack detected");
    }

    initialize(3);
    const int capacity0 = boundary[1] - boundary[0];
    for (int k = 0; k < capacity0; ++k) push(0, {k});
    require(isFull(0) && sizeOf(0) == capacity0, "Full stack detected");
    try {
        push(0, {12345});
        require(false, "Pushing full stack must fail");
    } catch (const overflow_error&) {
        require(true, "Overflow rejected without changing top");
    }
    require(pop(0).key == capacity0 - 1, "Last pushed item survives overflow");
    push(1, {777});
    require(pop(1).key == 777, "Other stacks still work when stack 0 fills");

    initialize(1);
    for (int k = 0; k < MEMORY_SIZE; ++k) push(0, {k});
    require(isFull(0) && pop(0).key == 99, "Single stack uses all 100 positions");
    cout << "All automatic tests passed.\n\n";
}

int main() {
    try {
        runTests();
        cout << "Enter number of stacks (1-100, or 0 to quit): ";
        int count;
        if (!(cin >> count) || count == 0) return 0;
        initialize(count);
        while (true) {
            cout << "\n1.Push  2.Pop  3.Show all stacks  4.Reset  0.Exit\nChoice: ";
            int choice;
            if (!(cin >> choice) || choice == 0) break;
            try {
                if (choice == 1) {
                    int i, value;
                    cout << "Stack number and integer value: ";
                    if (!(cin >> i >> value)) break;
                    push(i, {value});
                    cout << "Pushed " << value << " into stack " << i << ".\n";
                } else if (choice == 2) {
                    int i;
                    cout << "Stack number: ";
                    if (!(cin >> i)) break;
                    cout << "Popped: " << pop(i).key << '\n';
                } else if (choice == 3) {
                    printStacks();
                } else if (choice == 4) {
                    initialize(n);
                    cout << "All stacks reset.\n";
                } else {
                    cout << "Unknown choice.\n";
                }
            } catch (const exception& e) {
                cout << "Error: " << e.what() << '\n';
            }
        }
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}

// Generated by ChatGPT 20261028