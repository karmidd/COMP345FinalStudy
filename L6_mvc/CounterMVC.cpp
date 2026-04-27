// =============================================================================
// LECTURE 6: MVC + Observer demo
// =============================================================================
#include "CounterMVC.h"

namespace miniwz {

void MVCDemo::runAll() {
    std::cout << "\n========== LECTURE 6: MVC + OBSERVER ==========\n";

    CounterModel       model;
    CounterController  controller(&model);

    // Two views observing the same model — multi-observer
    CounterView viewA(&model);
    CounterView viewB(&model);

    model.attach(&viewA);
    model.attach(&viewB);

    std::cout << "[click]\n";
    controller.handleClick();    // both views notified

    std::cout << "[click]\n";
    controller.handleClick();

    std::cout << "[detach viewB, then click]\n";
    model.detach(&viewB);
    controller.handleClick();    // only viewA notified now

    std::cout << "[reset]\n";
    controller.handleReset();
}

}
