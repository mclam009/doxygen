// objective: test that a call to a file-local static links to the static of the caller's own file
// input: more_901_b.cpp
// check: 901__static__code__link_8cpp.xml
// check: more__901__b_8cpp.xml
// config: EXTRACT_STATIC=YES
// config: REFERENCES_RELATION=YES
/** \file */

/** The helper of this file. */
static int helper()
{
  return 1;
}

/** Calls the helper of this file. */
int first()
{
  return helper();
}
