// objective: test that the braces of a default argument are not taken for the function body
// check: namespacebeta.xml
// check: 903__default__arg__braces_8cpp.xml
// config: REFERENCES_RELATION=YES
// config: XML_PROGRAMLISTING=YES
/** \file */
#include <vector>

/** A global function with the name of the namespace's own. */
inline void print_row(const char *label) { (void)label; }

/** A namespace. */
namespace beta {
/** Prints a label. */
inline void print_row(const char *label) { (void)label; }

/** Calls print_row(), without a default argument. */
inline void plain(const std::vector<int> &args) {
  print_row("x");
}

/** Calls print_row(), with an empty initializer list as the default argument. */
inline void report(const std::vector<int> &args = {}) {
  print_row("x");
}

/** Calls print_row(), with a braced temporary as the default argument. */
inline void report_typed(const std::vector<int> &args = std::vector<int>{}) {
  print_row("y");
}

/** Two members, the second an array. */
struct Pair {
  int a;    /**< The first. */
  int b[2]; /**< The second. */
};

/** Calls print_row(), with nested braces in the default argument. */
inline void nested(Pair p = {1, {2, 3}}) {
  print_row("n");
}

/** Calls print_row(), with a lambda as the default argument. */
inline void with_callback(void (*callback)(int) = [](int c) { (void)c; }) {
  print_row("c");
}

/** Takes a callback. */
inline bool add(const char *name, void (*callback)(int)) { (void)name; (void)callback; return true; }

/** A variable whose initializer passes a lambda that calls print_row(). */
const bool registered = add("v", [](int c) { (void)c; print_row("v"); });
}
