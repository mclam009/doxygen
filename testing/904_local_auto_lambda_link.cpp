// objective: a call of a local auto variable does not link to a function of the same name, and other calls still link
// input: more_904_measure.cpp
// check: 904__local__auto__lambda__link_8cpp.xml
// check: more__904__measure_8cpp.xml
// config: GENERATE_HTML=YES
// config: SOURCE_BROWSER=YES
// config: EXTRACT_ALL=YES
// config: REFERENCES_RELATION=YES
// config: XML_PROGRAMLISTING=YES
// config: EXTRACT_ANON_NSPACES=YES
/** \file */

/** A function with the name of a local lambda below. */
int helper(int value) { return value; }

int invoke_local_lambda()
{
  const auto measure = [](int value) { return value; };
  auto&& helper = [](int value) { return value + 1; };
  return measure(42) + helper(1);
}

/** Calls helper() after the scope of the lambda of that name has ended. */
int call_helper()
{
  return helper(2);
}

extern "C" {
/** A status. */
typedef int status_t;
/** A function that returns a status. */
typedef status_t (*query_fn)(int);
}

namespace ui {
/** A default width. */
int width = 800;
/** A panel. */
struct Panel {
  /** Its width. */
  int width() const { return w; }
  /** Twice its width. */
  int twice() const { return 2 * width(); }
  int w = 10; /**< The width. */
};
}

/** A point. */
struct Pt {
  int v = 0; /**< The value. */
  /** Assigns. */
  auto operator=(const Pt &o) -> Pt & { v = o.v; return *this; }
};

/** A worker. */
class Worker {
 public:
  /** A signal. */
  void progressUpdated(int percent);
  /** Runs. */
  void run() { emit progressUpdated(1); emit progressUpdated(2); }
};

namespace geo {
/** Squares a value: a lambda at namespace scope, not a local. */
inline const auto square = [](double x) { return x * x; };
/** Calls square(). */
inline double area(double r) { return 3.14 * square(r); }
/** An auto variable at namespace scope with the name of a member function below. */
inline constexpr auto height = 600;
/** A box. */
struct Box {
  /** Its height. */
  int height() const { return h; }
  /** Twice its height. */
  int twice() const { return 2 * height(); }
  int h = 10; /**< The height. */
};
}

/** Takes a callback: a function head with nested parentheses. */
void run_callback(void (*callback)(int)) { callback(1); }
/** Doubles a value: a lambda at file scope, after that head. */
const auto doubled = [](int v) { return 2 * v; };
/** Calls doubled(). */
int four() { return doubled(2); }

namespace {
/** Triples a value: a lambda in an anonymous namespace, not a local. */
const auto tripled = [](int v) { return 3 * v; };
}
/** Calls tripled(). */
int nine() { return tripled(3); }

/** A widget. */
struct Wd {
  /** Its width. */
  int width() const { return 3; }
  /** Calls width() through this, in a local auto variable of that name, and calls that variable. */
  int twice() const { auto width = [this] { return 2 * this->width(); }; return width(); }
};

namespace
{
/** Quadruples a value: a lambda in an anonymous namespace whose brace is on the next line, not a local. */
const auto quadrupled = [](int v) { return 4 * v; };
/** Calls quadrupled() in that namespace. */
int sixteen() { return quadrupled(4); }
}

namespace{
/** Quintuples a value: a lambda in an anonymous namespace with no blank before its brace, not a local. */
const auto quintupled = [](int v) { return 5 * v; };
/** Calls quintupled() in that namespace. */
int twentyfive() { return quintupled(5); }
}

/** A counter. */
struct Ctr {
  int n = 0; /**< A count. */
  /** Sets n through this, then calls a local lambda with the name of helper(). */
  int count() { auto helper = [](int v) { return v; }; this->n = 1; return helper(n); }
};

/** A gauge. */
struct Gauge {
  /** Its size. */
  int size() const { return 2; }
};

/** A meter. */
struct Meter {
  /** Its size. */
  int size() const { return 3; }
};

/** A pane. */
struct Pane {
  Gauge gauge; /**< Its gauge. */
  /** A local auto variable named like the member gauge: its size() is not looked up in the member's class, this->gauge's is; as in 1.18.0, the local's name links to the member. */
  int local() const { auto gauge = Meter(); return gauge.size() + this->gauge.size(); }
};
