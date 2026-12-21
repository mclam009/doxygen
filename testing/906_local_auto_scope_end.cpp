// objective: a local auto variable ends with its block, also in an undocumented function and in a code block that leaves a block open: after it, a call of its name links to the function of that name, and a member of a class member of its name links; in a member function defined outside its class, a local auto variable named like a member hides the member's class from the calls on it
// check: 906__local__auto__scope__end_8cpp.xml
// config: SOURCE_BROWSER=YES
// config: REFERENCES_RELATION=YES
// config: XML_PROGRAMLISTING=YES
// config: WARN_IF_UNDOCUMENTED=NO
/** \file */
#include <algorithm>
#include <thread>

/** The function that the local lambda below shares its name with. */
int measure(int value) { return value; }

int bench(int n)
{
  auto measure = [&](int value) { return value + n; };
  return measure(std::max(n, 1));
}

/** Calls measure() after the undocumented bench(), whose local lambda has ended. */
int real(int value) { return measure(value); }

/** A configuration. */
struct Config {
  /** Its size. */
  int size() const { return 1; }
};

int tune(int n)
{
  auto cfg = [&](int value) { return value + n; };
  return cfg(std::max(n, 1));
}

/** A holder. */
struct Holder {
  Config cfg; /**< Its configuration. */
  /** Calls cfg.size() after the undocumented tune(), whose local lambda of that name has ended. */
  int real() const;
};

int Holder::real() const { return cfg.size(); }

/** A manager. */
class Mgr {
 public:
  /** The instance. @return It. */
  static Mgr &instance();
  /** Clears a slot. */
  void clear(int slot);
};

void require(bool c, const char *m) { (void)c; (void)m; }

void late_clear() {
    auto& hp = Mgr::instance();
    struct Rendezvous {
        bool released = false;
        bool await(bool Rendezvous::*flag, const char* what) { (void)what; return this->*flag; }
    } r;
    std::thread a([&] {
        struct LateClear {
            Mgr& hp;
            Rendezvous& r;
            ~LateClear() {
                if (r.await(&Rendezvous::released, "not released")) hp.clear(0);
            }
        };
        thread_local LateClear late{hp, r};
        (void)late;
    });
    a.join();
}

/** \file
 *  A code block that leaves a block open, then a call of measure() in the next code block.
 *  \code
 *  void open() {
 *    auto measure = [](int value) { return value; };
 *  \endcode
 *  \code
 *  int k = measure(1);
 *  \endcode
 */

/** A meter. */
struct Meter {
  /** Its size. */
  int size() const { return 3; }
};

/** A keeper of a configuration. */
struct Keep {
  Config cfg; /**< Its configuration. */
  /** A local auto variable named like the member cfg: its size() is not Config's; as in 1.18.0, the local's name links to the member. @return Its size. */
  int shadow() const;
};

int Keep::shadow() const { auto cfg = Meter(); return cfg.size(); }
