// objective: test that a multi-line raw string in a function body keeps the line numbers of what follows it
// check: 902__raw__string__lines_8cpp.xml
/** \file */

/** Returns a source text. */
const char *source()
{
  return R"(
first line
second line
third line
)";
}

/** Follows the raw string. */
int after()
{
  return 1;
}
