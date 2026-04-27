// =============================================================================
// LECTURE 3: I/O Streams (cin, cout, file streams), << and >> overloading
// =============================================================================
#ifndef STREAM_DEMO_H
#define STREAM_DEMO_H

#include <iostream>     // std::ostream, std::istream — needed for declarations
#include <string>

namespace miniwz {

    // A simple Point class to demonstrate operator overloading for streams
    class Point {
    public:
        double x;
        double y;

        Point(double xv = 0, double yv = 0);

        // FRIEND DECLARATIONS — see Lecture 4 / 9 for friends in depth.
        //
        // Stream operators MUST be free (non-member) functions because the
        // left operand is the stream, not the Point. We declare them as
        // `friend` here so they can access x and y directly.
        //
        // The signature pattern:
        //   ostream& operator<<(ostream& os, const T& obj);
        //   istream& operator>>(istream& is,       T& obj);
        //
        // Returning the stream by reference is what allows CHAINING:
        //   cout << a << b << c;        is parsed as
        //   ((cout << a) << b) << c;    — each call returns the stream
        friend std::ostream& operator<<(std::ostream& os, const Point& p);
        friend std::istream& operator>>(std::istream& is,       Point& p);
    };

    class StreamDemo {
    public:
        static void runAll();
    };

}

#endif
