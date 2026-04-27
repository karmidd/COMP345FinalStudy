// =============================================================================
// LECTURE 6: MVC + Observer Pattern
// =============================================================================
// MVC (Model-View-Controller) splits a UI into three roles:
//
//   MODEL       -- the data and business logic. Knows nothing about UI.
//   VIEW        -- displays the model. Subscribes for change notifications.
//   CONTROLLER  -- handles user input, mutates the model.
//
// Why? SEPARATION OF CONCERNS. You can swap the view (CLI ↔ GUI) without
// touching the model. You can have multiple views observing the same model.
//
// The OBSERVER pattern is what wires Model -> View. The model is the SUBJECT;
// views are OBSERVERS. When the model changes, it notifies all observers.
//
// Java comparison: Java had built-in `Observable`/`Observer` (deprecated in 9+).
// Modern Java does this via PropertyChangeListener or reactive streams.
// =============================================================================
#ifndef COUNTER_MVC_H
#define COUNTER_MVC_H

#include <iostream>
#include <list>

namespace miniwz {

    // --- OBSERVER INTERFACE ----------------------------------------------
    // Pure abstract class — like a Java interface.
    // Lecture 7 covers why we need a virtual destructor.
    class IObserver {
    public:
        virtual void update() = 0;       // pure virtual = "no body, must override"
        virtual ~IObserver() {}
    };

    // --- SUBJECT BASE ----------------------------------------------------
    // Anything that wants to be observable inherits this.
    class Subject {
    private:
        std::list<IObserver*> observers;   // raw pointers — Subject does NOT
                                           // own its observers; they live
                                           // independently. Be careful: an
                                           // observer that dies must detach
                                           // first to avoid dangling pointers.
    public:
        virtual ~Subject() {}
        void attach(IObserver* o) { observers.push_back(o); }
        void detach(IObserver* o) { observers.remove(o); }
        void notify() {
            // Walk the list and ping everyone.
            for (auto* o : observers) o->update();
        }
    };

    // --- MODEL: the data + state ----------------------------------------
    // Inherits from Subject so it can have observers.
    class CounterModel : public Subject {
    private:
        int count = 0;
    public:
        int  getCount() const { return count; }
        void increment() {
            ++count;
            notify();        // ★ notify all views that we changed
        }
        void reset() {
            count = 0;
            notify();
        }
    };

    // --- VIEW: presents the model -------------------------------------
    // Implements IObserver so it gets called when the model changes.
    class CounterView : public IObserver {
    private:
        const CounterModel* model;        // pointer, NOT owned by the view
                                          // (the controller owns the model)
    public:
        explicit CounterView(const CounterModel* m) : model(m) {}
        void update() override {
            std::cout << "[VIEW] count is now: " << model->getCount() << "\n";
        }
    };

    // --- CONTROLLER: handles input, mutates model -----------------------
    class CounterController {
    private:
        CounterModel* model;              // the controller drives the model
    public:
        explicit CounterController(CounterModel* m) : model(m) {}
        void handleClick()  { model->increment(); }
        void handleReset()  { model->reset(); }
    };

    class MVCDemo {
    public:
        static void runAll();
    };

}

#endif
