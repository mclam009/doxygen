// objective: a class name that ends without a body (a forward declaration, a pointer or a variable of a class that is not known) does not make the next anonymous namespace that class, in each spelling of the namespace: the namespace's names link in its undocumented code
// check: 909__class__name__end_8cpp.xml
// config: SOURCE_BROWSER=YES
// config: REFERENCES_RELATION=YES
// config: XML_PROGRAMLISTING=YES
// config: WARN_IF_UNDOCUMENTED=NO
// config: EXTRACT_ANON_NSPACES=YES
/** \file */

struct ident;
namespace {
/** A count. @return 1. */
int one() { return 1; }
int first() { return one(); }
}

struct ident *last_ident = nullptr;
namespace{
/** A count. @return 2. */
int two() { return 2; }
int second() { return two(); }
}

// a variable of a class from a header that Doxygen does not read
struct timespec start_time = {0, 0};
namespace
{
/** A count. @return 3. */
int three() { return 3; }
int third() { return three(); }
}
