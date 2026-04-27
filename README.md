# MiniWarzone — COMP 345 Final Exam Reference Project

A single C++17 project covering every topic on the COMP 345 final exam.
Each lecture has its own folder; each folder is heavily commented and
self-contained.

## Build & Run

```bash
make          # builds ./miniwz
./miniwz      # runs every demo, lecture by lecture
make clean    # remove generated files
```

Requires a C++17 compiler (g++ ≥ 7 or clang++ ≥ 5).

---

## Topic → File Map

| Lecture | Topic | File(s) |
|---------|-------|---------|
| **L1** | program structure, headers, includes, redundant includes, namespaces | `L1_basics/Greeter.h .cpp` |
| **L2** ⭐ | pointers (raw, null, void, dangling, wild), pointer arithmetic, const+pointers (4 flavors), stack vs heap, references, parameter passing (value/ptr/ref/const-ref), smart pointers (unique/shared/weak), all 4 named casts, up/downcasting | `L2_pointers/PointerDemo.h .cpp` |
| **L3** | streams (cin/cout/cerr), file streams (ifstream/ofstream), string streams, `<<` and `>>` operator overloading via friends | `L3_streams/StreamDemo.h .cpp` |
| **L4** | class vs struct, ctors/dtors, init lists, copy ctor + assignment (deep vs shallow), self-assignment check, inline/static/const, **friends** (function and class), inheritance, override vs overload, ctor/dtor call chain, multiple inheritance, **diamond problem**, **virtual inheritance** | `L4_classes/Vehicle.h .cpp`, `Car.h .cpp`, `DiamondDemo.h .cpp` |
| **L5** | static arrays (1D/2D), dynamic arrays (`new[]`/`delete[]`), array decay into pointer, `std::array`, STL containers (`vector`, `list`, `map`), iterators, range-for | `L5_arrays/ArrayDemo.h .cpp` |
| **L6** | MVC roles (Model/View/Controller), Observer pattern as the wiring | `L6_mvc/CounterMVC.h .cpp` |
| **L7** | polymorphism, virtual / pure virtual / abstract, virtual destructors, value semantics & object slicing, reference semantics, function pointers, vtable mental model | `L7_polymorphism/Shape.h .cpp` |
| **L8** ⭐ | Strategy (with 3 swappable sort algorithms), **Adapter — both object and class adapter** (multiple inheritance form is C++ exclusive) | `L8_patterns/strategy/`, `L8_patterns/adapter/`, `PatternsDemo.cpp` |
| **L9** ⭐ | operator overloading (member vs free vs friend), `const` placement, self-assignment check, return-`*this` for chaining, member-only operators (`=`, `[]`, `()`, `->`), pre vs post increment, custom `new`/`delete` | `L9_operators/Money.h .cpp`, `OperatorDemo.h .cpp` |
| **L10** | try/throw/catch, custom exception classes (deriving `std::runtime_error`), stack unwinding, catch by reference, catch order, re-throwing, `noexcept`, RAII vs raw new under exceptions | `L10_exceptions/ExceptionDemo.h .cpp` |
| **L11** ⭐ | function templates, class templates, **explicit specialization** (`Box<bool>`), per-instantiation static members, multi-parameter templates (`Pair`), smart-pointer-from-scratch, why definitions live in headers, templates vs Java generics | `L11_templates/Templates.h`, `TemplateDemo.h .cpp` |

⭐ = your weak areas; these got the deepest coverage.

---

## Java ↔ C++ Quick Reference

| Concept | Java | C++ |
|---------|------|-----|
| Pointers | (none — has references) | raw `T*`, smart `unique_ptr<T>`, `shared_ptr<T>` |
| References | `Object o = ...;` (= C++ pointer) | `T& r = x;` (alias, never null, never reseats) |
| Multiple class inheritance | not allowed | allowed; `virtual` inheritance fixes the diamond |
| Default virtual | every method is virtual | only `virtual` ones are |
| GC | yes — non-deterministic | no — RAII gives deterministic destruction |
| Generics | type erasure (one compiled class) | templates (one compiled class per instantiation) |
| `friend` | no equivalent (closest: package-private) | grants access to private/protected members |
| Operator overloading | no (except `+` for String) | yes |
| Checked exceptions | yes (must declare or catch) | no |
| Catching | by reference automatically (all refs) | use `catch (const T&)`; value catches slice |

---

## Tips for Reading the Code

- The HEAD of each `.cpp` and `.h` has a fat comment block introducing the topic
- Look for `★` or `WEAK AREA` markers — those are the high-value comments
- Search the codebase for "Java comparison" to find every Java/C++ contrast point
- The friend-rule recap appears in `Vehicle.h` and `Money.h` — same five rules in both, by design
