// objective: an unqualified call is looked up in the scope of the code: a function does not reference itself, a call in an undocumented member or function links to its class's or namespace's function rather than a global one, and a member chain on a temporary links; as in 1.18.0, Builder's name at its head and as a return type links to its documented constructor, and build() does not reference the constructor
// check: 907__unqualified__call__scope_8cpp.xml
// config: SOURCE_BROWSER=YES
// config: REFERENCES_RELATION=YES
// config: REFERENCED_BY_RELATION=YES
// config: XML_PROGRAMLISTING=YES
// config: WARN_IF_UNDOCUMENTED=NO
/** \file */

/** Without a colon. */
void without_colon()
{
}

/** With a colon. */
void with_colon()
{
}

/** Calls both. @return 0. */
int caller()
{
  without_colon();
  with_colon();
  return 0;
}

/** A global function with the name of a member of Box. @return 0. */
inline int size() { return 0; }
/** A global function with the name of a function in beta. */
inline void print_row(int v) { (void)v; }

/** A class with a member named like a global function. */
struct Box {
  /** Its size. @return 1. */
  int size() const { return 1; }
  /** Twice its size. @return 2. */
  int twice() const { return 2 * size(); }
  int thrice() const { return 3 * size(); }
};

/** A namespace with a function named like a global one. */
namespace beta {
/** Prints a row. */
inline void print_row(int v) { (void)v; }
/** A documented function. */
inline void documented() { print_row(1); }
inline void undocumented_after() { print_row(2); }
}

/** A builder. */
class Builder {
 public:
  /** Makes one. */
  Builder() {}
  /** Sets the name. @return Itself. */
  Builder &name(const char *n) { (void)n; return *this; }
  /** Sets the threads. @return Itself. */
  Builder &threads(int n) { (void)n; return *this; }
  /** Runs it. */
  void run() {}
};

/** Builds and runs. */
inline void build() { Builder().name("x").threads(2).run(); }
inline void build_undocumented() {
  Builder().name("y")
      .threads(4)
      .run();
}
