// =============================================================================
// LECTURE 3: Streams + << and >> overloading
// =============================================================================
// Mental model:
//   A "stream" is an abstraction over a sequence of bytes flowing in or out.
//   It hides whether the source is a console, a file, a string, or a network
//   socket — the same operators (<< for output, >> for input) work on all.
//
// The standard streams:
//   std::cin    -- input  (keyboard by default)
//   std::cout   -- output (screen)
//   std::cerr   -- error output (unbuffered)
//   std::clog   -- log output (buffered)
//
// File streams (in <fstream>):
//   std::ofstream — output file stream
//   std::ifstream — input  file stream
//   std::fstream  — both directions
//
// Java comparison:
//   Java's System.out.println uses PrintStream/PrintWriter. C++ uses operator
//   overloading instead — `cout << x` is literally a function call to a
//   `<<` operator that knows how to print x's type.
// =============================================================================

#include "StreamDemo.h"
#include <fstream>      // file streams
#include <sstream>      // string streams (in-memory streams)

namespace miniwz {

Point::Point(double xv, double yv) : x(xv), y(yv) {}

// --- operator<< definition --------------------------------------------------
// Why std::ostream& and not std::ostream?
//   Streams are NOT copyable. Returning by reference both avoids the copy
//   AND lets the caller chain: `cout << p1 << p2`.
std::ostream& operator<<(std::ostream& os, const Point& p) {
    os << "(" << p.x << ", " << p.y << ")";   // write into the stream
    return os;                                  // return it for chaining
}

// --- operator>> definition --------------------------------------------------
// Reads "x y" from the stream into the Point.
// Note: takes Point& (non-const) because we're modifying it.
std::istream& operator>>(std::istream& is, Point& p) {
    is >> p.x >> p.y;       // read two doubles
    return is;
}

void StreamDemo::runAll() {
    std::cout << "\n========== LECTURE 3: STREAMS ==========\n";

    // --- Custom <<  -----------------------------------------------------
    Point p(3.0, 4.0);
    std::cout << "Custom << on Point: " << p << "\n";

    // --- String streams: parse from / format to a string ---------------
    // sstream is hugely useful — same interface as cin/cout but reads
    // from / writes to an in-memory string.
    std::istringstream iss("1.5 2.5");      // "input string stream"
    Point parsed;
    iss >> parsed;
    std::cout << "Parsed from string: " << parsed << "\n";

    std::ostringstream oss;                 // "output string stream"
    oss << "Origin = " << Point(0, 0);
    std::string result = oss.str();         // grab the accumulated string
    std::cout << "Built string: " << result << "\n";

    // --- File streams ---------------------------------------------------
    // Lifecycle:
    //   1. Declare the stream (this opens the file if you pass a path)
    //   2. Read or write with >> / <<
    //   3. close() when done. (Destructor also closes — RAII.)
    {
        std::ofstream out("demo.txt");      // opens for writing (truncates)
        if (out.is_open()) {                // ALWAYS check — open can fail
            out << "Hello from file stream\n";
            out << Point(7, 8) << "\n";
            out.close();                    // explicit close (optional here)
        }
    }
    {
        std::ifstream in("demo.txt");       // opens for reading
        if (in.is_open()) {
            std::string line;
            while (std::getline(in, line)) {
                std::cout << "  read line: " << line << "\n";
            }
        }
    }

    // --- The "MFC serialization" topic is marked (X) - not on the exam.
}

}   // namespace miniwz
