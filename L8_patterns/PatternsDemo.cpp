// =============================================================================
// LECTURE 8: Patterns demo — Strategy, Adapter (Observer was in Lecture 6)
// =============================================================================
#include "PatternsDemo.h"
#include "strategy/SortStrategy.h"
#include "adapter/LegacyAdapter.h"

namespace miniwz {

void PatternsDemo::runAll() {
    std::cout << "\n========== LECTURE 8: DESIGN PATTERNS ==========\n";

    // --- STRATEGY ---------------------------------------------
    std::cout << "\n[Strategy]\n";

    BubbleSort    bs;
    SelectionSort ss;
    ReverseSort   rs;

    Sorter sorter(&bs);                     // start with BubbleSort

    std::vector<int> data1 = {5, 2, 8, 1, 9, 3};
    sorter.process(data1);                  // uses BubbleSort

    sorter.setStrategy(&ss);                // ★ swap algorithm at runtime
    std::vector<int> data2 = {5, 2, 8, 1, 9, 3};
    sorter.process(data2);                  // uses SelectionSort

    sorter.setStrategy(&rs);
    std::vector<int> data3 = {5, 2, 8, 1, 9, 3};
    sorter.process(data3);                  // uses ReverseSort

    // The Sorter (Context) NEVER changed. We just plugged in different
    // algorithms. That's the win — Open/Closed Principle in action.

    // --- ADAPTER ----------------------------------------------
    std::cout << "\n[Adapter — object adapter]\n";
    LegacyLogger          legacy;
    LoggerObjectAdapter   adapter(&legacy);
    ModernLogger*         clientView = &adapter;   // client sees Modern interface
    clientView->log("hello via object adapter");

    std::cout << "\n[Adapter — class adapter via multiple inheritance]\n";
    LoggerClassAdapter    adapter2;
    ModernLogger*         clientView2 = &adapter2;
    clientView2->log("hello via class adapter");

    // Observer was demonstrated in Lecture 6 (the MVC counter).
    // It's the same mechanism: Subject keeps a list of Observer*, calls
    // notify() to update all of them when state changes.
}

}   // namespace miniwz
