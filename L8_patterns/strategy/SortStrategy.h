// =============================================================================
// LECTURE 8: STRATEGY PATTERN
// =============================================================================
// INTENT: Define a family of algorithms, encapsulate each one, and make them
//         interchangeable AT RUNTIME.
//
// PROBLEM IT SOLVES:
//   Without Strategy, varying behavior usually means a big switch/if-else:
//     void doWork() {
//         if (mode == AGGRESSIVE) { ... }
//         else if (mode == BENEVOLENT) { ... }
//         else if (mode == NEUTRAL) { ... }
//     }
//   This violates the Open/Closed Principle: every new mode requires editing
//   this function.
//
//   With Strategy, the algorithm is an OBJECT. Adding a new behavior = adding
//   a new class. The user code never changes.
//
// KEY ROLES:
//   Strategy (abstract)         -- declares the algorithm interface
//   ConcreteStrategy            -- one specific implementation
//   Context                     -- holds a Strategy*, delegates to it
//
// Java comparison:
//   Strategy is the pattern behind java.util.Comparator. Sorting a list with
//   different Comparators is exactly Strategy: same context (Collections.sort),
//   different algorithms (the comparators). In modern Java, lambdas/functional
//   interfaces make Strategy very lightweight. Modern C++ can do the same with
//   std::function/lambdas — but the classical OO form is what you'll be tested on.
// =============================================================================
#ifndef SORT_STRATEGY_H
#define SORT_STRATEGY_H

#include <iostream>
#include <vector>
#include <string>

namespace miniwz {

    // --- STRATEGY interface (abstract base) ----------------------------
    // Pure-virtual method = the algorithm to be defined by concretes.
    class SortStrategy {
    public:
        virtual void sort(std::vector<int>& data) = 0;
        virtual std::string name() const = 0;
        virtual ~SortStrategy() = default;     // virtual dtor — Lecture 7
    };

    // --- ConcreteStrategy 1: Bubble sort -------------------------------
    class BubbleSort : public SortStrategy {
    public:
        void sort(std::vector<int>& data) override {
            for (size_t i = 0; i < data.size(); ++i) {
                for (size_t j = 0; j + 1 < data.size() - i; ++j) {
                    if (data[j] > data[j+1]) std::swap(data[j], data[j+1]);
                }
            }
        }
        std::string name() const override { return "BubbleSort"; }
    };

    // --- ConcreteStrategy 2: Selection sort ----------------------------
    class SelectionSort : public SortStrategy {
    public:
        void sort(std::vector<int>& data) override {
            for (size_t i = 0; i < data.size(); ++i) {
                size_t minIdx = i;
                for (size_t j = i+1; j < data.size(); ++j) {
                    if (data[j] < data[minIdx]) minIdx = j;
                }
                std::swap(data[i], data[minIdx]);
            }
        }
        std::string name() const override { return "SelectionSort"; }
    };

    // --- ConcreteStrategy 3: Reverse sort ------------------------------
    // Demonstrates that the "algorithm" can be anything — it's just behavior.
    class ReverseSort : public SortStrategy {
    public:
        void sort(std::vector<int>& data) override {
            // simple bubble in REVERSE order
            for (size_t i = 0; i < data.size(); ++i) {
                for (size_t j = 0; j + 1 < data.size() - i; ++j) {
                    if (data[j] < data[j+1]) std::swap(data[j], data[j+1]);
                }
            }
        }
        std::string name() const override { return "ReverseSort"; }
    };

    // --- CONTEXT class -------------------------------------------------
    // Holds a pointer to a Strategy. Can swap it at runtime via setStrategy().
    // Note: this Context does NOT own its strategy — caller manages lifetime.
    // (You could use unique_ptr if you wanted ownership.)
    class Sorter {
    private:
        SortStrategy* strategy;
    public:
        explicit Sorter(SortStrategy* s = nullptr) : strategy(s) {}

        // Runtime swap — the heart of Strategy.
        void setStrategy(SortStrategy* s) { strategy = s; }

        void process(std::vector<int>& data) {
            if (!strategy) {
                std::cout << "(no strategy set)\n"; return;
            }
            std::cout << "Sorting with " << strategy->name() << "...\n";
            strategy->sort(data);              // DELEGATION
            for (int x : data) std::cout << x << " ";
            std::cout << "\n";
        }
    };

}

#endif
