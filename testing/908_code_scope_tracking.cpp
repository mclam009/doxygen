// objective: the code parser tracks scopes in undocumented code: a block in a member call's arguments, a constructor's member initializers and a conditional operator after a call; an unqualified name links only to what is visible; the body of a constructor defined outside its class is in that class; an undocumented constructor's body is in its class also for a class template and when its name repeats the namespace, and in the scope around it when its class is not found, also right after a documented definition without a body, and when the class that its name finds is outside the namespace of the definition (another class of that name); a class whose name is qualified from a namespace around the code, and one of the global scope after a class scope that scopeName keeps in part; as in 1.18.0, the name at the head of a class with a documented constructor links to the constructor
// check: 908__code__scope__tracking_8cpp.xml
// config: SOURCE_BROWSER=YES
// config: REFERENCES_RELATION=YES
// config: XML_PROGRAMLISTING=YES
// config: WARN_IF_UNDOCUMENTED=NO
// config: EXTRACT_ANON_NSPACES=YES
/** \file */
#include <algorithm>
#include <initializer_list>

/** A global function with the name of a function in mixed. */
inline void print_row(int v) { (void)v; }
/** A global function with the name of a member of Box. @return 0. */
inline int size() { return 0; }
/** A global function with the name of a function in opt. */
inline void register_all() {}
/** A global function with the name of members of Keeper, opt::Dialog, Box2, sp::Sensor, Gadget, Setting, Pair, Tools, Lamp, Part, Tool and Pump. */
inline void reset() {}

/** Loops. */
namespace tbbx {
/** Runs f for each index from lo to hi. */
template <class F> void parallel_for(int lo, int hi, F f) { for (int i = lo; i < hi; ++i) f(i); }
}

/** A configuration with chained setters. */
struct Cfg {
  int outer = 2; /**< The outer count. */
  /** Sets the ids. @return Itself. */
  Cfg &pattern(std::initializer_list<int> ids) { (void)ids; return *this; }
  /** Sets the tier. @return Itself. */
  Cfg &tier(int t) { outer = t; return *this; }
  /** Sets the threads. @return Itself. */
  Cfg &threads(int n) { outer += n; return *this; }
};

/** Functions with the names of global functions, parameters and locals. */
namespace mixed {
/** Prints a row. */
inline void print_row(int v) { (void)v; }
/** Runs one item. */
inline void body(int i) { (void)i; }
/** A total. @return 0. */
inline int total() { return 0; }
/** Uses a configuration. */
inline void use(Cfg &cfg) { (void)cfg; }
/** A lambda with a nested block after a member access in the arguments, and a braced list in a member call's. */
inline void run(Cfg &cfg) {
  tbbx::parallel_for(0, cfg.outer, [&](int i) {
    if (i > 0) { print_row(i); }
    print_row(i + 1);
  });
  cfg.tier(3).threads(4);
  use(cfg.pattern({1, 2}).tier(3).threads(4));
}
/** A documented function. */
inline void documented() { print_row(1); }
inline void undocumented_after() { print_row(2); }
}

/** A class with a member named like a global function. */
struct Box {
  /** Its size. @return 1. */
  int size() const { return 1; }
  /** Twice its size. @return 2. */
  int twice() const { return 2 * size(); }
  int thrice() const { return 3 * size(); }
};

/** Color codes. */
namespace color {
/** Red. @return 1. */
inline int ERROR() { return 1; }
/** Green. @return 2. */
inline int SUCCESS() { return 2; }
/** Blue, named like a test framework's macro. @return 3. */
inline int INFO() { return 3; }
}

/** A namespace with a class in a nested one. */
namespace opt {
/** Registers everything. */
inline void register_all() {}
/** A nested namespace. */
namespace gui {
/** A panel. */
class Panel {
 public:
  Panel();
  void setup();
 private:
  int x_;
};
}
}

/** A global function between the class and the definitions of its members. */
inline void between() {}

namespace opt {
namespace gui {
Panel::Panel() : x_(0) { setup(); }
void Panel::setup() { register_all(); }
}
}

/** A keeper of a value. */
template <class T> class Keeper {
 public:
  /** Makes one. */
  Keeper();
  /** Resets it. */
  void reset();
 private:
  T v_;
};
template <class T> Keeper<T>::Keeper() : v_() { reset(); }

namespace opt {
/** A dialog. */
class Dialog {
 public:
  /** Makes one. */
  Dialog();
  /** Resets it. */
  void reset();
 private:
  int y_;
};
opt::Dialog::Dialog() : y_(0) { reset(); }
}

/** The default configuration. */
inline Cfg defaults;
/** Takes a count after a member access and a braced default argument. */
inline void tune(int n = defaults.outer, Cfg c = {}) { (void)c; print_row(n); }

/** Counts. */
struct Stats {
  int n = 0;   /**< The count. */
  int min = 0; /**< The minimum. */
};

template <class Body>
static int each(int n, const Body &body) {
  int total = 0;
  for (int i = 0; i < n; ++i) { body(i); total++; }
  return total;
}

int checks(bool pass, Stats &s, int v) {
  INFO(v); // a test framework's macro, from a header that is not an input
  s.min = s.n == 0 ? std::max(v, 0) : std::min(s.min, v);
  s.n++;
  return pass ? color::SUCCESS() : color::ERROR();
}

/** A box of two values. */
template <class T> class Box2 {
 public:
  Box2();
  /** Resets it. */
  void reset();
 private:
  T v_;
};
namespace
{
/** A gizmo in an anonymous namespace, whose constructor's class is not found from its name. */
struct Gizmo {
  Gizmo();
  int z; /**< A value. */
};
}
/** A global tick. */
inline void tick() {}
/** A ticker. */
struct Ticker {
  /** Ticks it. */
  void tick();
  /** Resets it. */
  void reset();
};
/** Ticks a ticker. */
void Ticker::tick() {}
template <class T> Box2<T>::Box2() : v_() { reset(); }
namespace
{
Gizmo::Gizmo() : z(0) { tick(); }
}

namespace sp {
/** A sensor. */
struct Sensor {
  Sensor();
  /** Resets it. */
  void reset();
  int s; /**< A value. */
};
/** A probe. */
struct Probe {
  /** Resets it. */
  void reset();
};
/** Resets a probe. */
void Probe::reset() {}
sp::Sensor::Sensor() : s(0) { reset(); }
}

namespace outer {
namespace inner {
/** A part, whose constructor is named from inside outer::inner. */
struct Part {
  Part();
  /** Resets it. */
  void reset();
  int q; /**< A value. */
};
}
}
/** A global function with a body, which ends the search for one that Part's documented member q leaves on. */
inline void settle() {}
namespace outer {
namespace inner {
inner::Part::Part() : q(0) { reset(); }
}
}

namespace
{
/** A gadget in an anonymous namespace. */
struct Gadget {
  /** Makes one. */
  Gadget();
  /** Resets it. */
  void reset();
  int g; /**< A value. */
};
Gadget::Gadget() : g(1) { reset(); }
}

// after the documented constructor of a class in an anonymous namespace and after a nested namespace definition,
// scopeName keeps part of their scopes at file scope (U4379), so Tool's declaration of reset links the global one
/** A tool. */
struct Tool {
  Tool();
  /** Resets it. */
  void reset();
  int t; /**< A value. */
};
/** Resets a tool. */
void Tool::reset() {}
Tool::Tool() : t(0) { reset(); }
namespace app::core {
/** An engine. */
struct Engine {
  /** Runs it. */
  void run();
};
/** Runs an engine. */
void Engine::run() {}
}
/** A pump. */
struct Pump {
  Pump();
  /** Resets it. */
  void reset();
  int p; /**< A value. */
};
/** Resets a pump. */
void Pump::reset() {}
Pump::Pump() : p(0) { reset(); }

/** A setting. */
struct Setting {
  /** Makes one. */
  Setting();
  /** Resets it. */
  void reset();
  int v; /**< A value. */
};
#ifdef _WIN32
static void init(void *) {
#else
static void init(int) {
#endif
}
Setting::Setting() : v(0) { reset(); }

/** A pair of values. */
template <class T> struct Pair {
  /** Makes one. */
  Pair();
  /** Resets it. */
  void reset();
  T v; /**< A value. */
};
#ifdef _WIN32
static void start(void *) {
#else
static void start(int) {
#endif
}
template <class T> Pair<T>::Pair() : v() { reset(); }

namespace
{
/** A widget in an anonymous namespace, whose constructor's class is not found from its name. */
struct Widget {
  Widget();
  int w; /**< A value. */
};
}
/** A tool box. */
struct Tools {
  /** Resets it. */
  void reset();
  /** A level: the last documented definition before Widget's constructor, and without a body. */
  int level = 0;
};
Widget::Widget() : w(0) { reset(); }

/** A lamp. */
struct Lamp {
  /** Resets it. */
  void reset();
};
/** Resets a lamp. */
void Lamp::reset() {}
#ifdef DOXYGEN_SKIPS_THIS
namespace lm {
// another class Lamp, which Doxygen does not know, as one from a header that it does not read
struct Lamp { Lamp(); int l; };
Lamp::Lamp() : l(0) { reset(); }
}
#endif

/** A knob. */
struct Knob {
  /** Turns it. */
  void turn();
};
/** Turns a knob. */
void Knob::turn() {}
/** A global function with the name of a member of Knob. */
inline void turn() {}
namespace
{
struct Knob { Knob(); int k; };
Knob::Knob() : k(0) { turn(); }
}
