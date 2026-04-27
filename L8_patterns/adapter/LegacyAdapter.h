// =============================================================================
// LECTURE 8: ADAPTER PATTERN
// =============================================================================
// INTENT: Convert the interface of a class into another interface that
//         clients expect. Lets classes with incompatible interfaces work
//         together WITHOUT modifying either of them.
//
// REAL-WORLD ANALOGY: Power outlet adapter.
//   - Wall socket has interface A (e.g. North American 110V plug shape)
//   - Your device has plug interface B (e.g. European)
//   - The adapter translates B's plug into A's socket
//
// KEY ROLES:
//   Target     -- the interface clients expect
//   Adaptee    -- the existing class with incompatible interface
//   Adapter    -- implements Target, internally uses Adaptee
//
// TWO FLAVORS:
//   1. OBJECT ADAPTER (composition) -- Adapter HAS-A Adaptee
//      Most common, more flexible. Works in any OOP language.
//
//   2. CLASS ADAPTER (multiple inheritance) -- Adapter IS-A Adaptee AND IS-A Target
//      C++ specific (Java can't do it: no multiple class inheritance).
//      Tighter coupling but no extra indirection.
//
// Java comparison: Adapter in Java = object adapter only. There's no class-
// adapter form because Java forbids multiple class inheritance. Common Java
// example: java.io.InputStreamReader adapts InputStream (bytes) to Reader (chars).
// =============================================================================
#ifndef LEGACY_ADAPTER_H
#define LEGACY_ADAPTER_H

#include <iostream>
#include <string>

namespace miniwz {

    // --- TARGET: interface our modern code uses ----------------------
    class ModernLogger {
    public:
        virtual void log(const std::string& msg) = 0;
        virtual ~ModernLogger() = default;
    };

    // --- ADAPTEE: existing class with an incompatible interface -----
    // Imagine this came from a 3rd-party C library or legacy code.
    // We can't change it. Its interface uses C-strings and a "level" int.
    class LegacyLogger {
    public:
        void writeMessage(int level, const char* text) {
            const char* tag = (level == 0 ? "INFO " :
                               level == 1 ? "WARN " : "ERROR");
            std::cout << "[Legacy " << tag << "] " << text << "\n";
        }
    };

    // --- 1. OBJECT ADAPTER (composition) -----------------------------
    // Adapter HAS a LegacyLogger and FORWARDS calls.
    class LoggerObjectAdapter : public ModernLogger {
    private:
        LegacyLogger* legacy;        // composition — HAS-A relationship
                                     // could be owned (unique_ptr) or borrowed
    public:
        explicit LoggerObjectAdapter(LegacyLogger* l) : legacy(l) {}

        // Translate the modern call into the legacy form.
        void log(const std::string& msg) override {
            // .c_str() converts std::string -> const char* (C-string)
            legacy->writeMessage(0, msg.c_str());
        }
    };

    // --- 2. CLASS ADAPTER (multiple inheritance) ---------------------
    // Adapter IS A LegacyLogger (privately, so its interface stays hidden)
    // AND IS A ModernLogger (publicly, the interface clients see).
    //
    // PRIVATE inheritance = "implemented in terms of" — we get LegacyLogger's
    // members but they're private to us. Clients only see the ModernLogger
    // interface.
    class LoggerClassAdapter : public ModernLogger, private LegacyLogger {
    public:
        void log(const std::string& msg) override {
            // We can call writeMessage directly because we ARE a LegacyLogger.
            writeMessage(0, msg.c_str());
        }
    };

}

#endif
