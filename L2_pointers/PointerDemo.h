// =============================================================================
// LECTURE 2: Pointers, references, smart pointers, casts
// =============================================================================
// THIS IS A WEAK-AREA DEEP DIVE. Read every comment carefully.
// =============================================================================
#ifndef POINTER_DEMO_H
#define POINTER_DEMO_H

namespace miniwz {

    // Forward declarations for cast demo
    class Animal;
    class Dog;

    class PointerDemo {
    public:
        static void runAll();      // entry point — runs every sub-demo

    private:
        static void rawPointers();
        static void pointerArithmetic();
        static void constAndPointers();
        static void specialPointers();   // null, void, dangling, wild
        static void stackVsHeap();
        static void references();
        static void parameterPassing();
        static void smartPointers();
        static void casts();
    };

}   // namespace miniwz

#endif
