// objective: test commands without options at the start of a comment and after an inline formula, and a tab-separated include marker
// check: 900__scanner__npos_8cpp.xml
// config: ENABLE_PREPROCESSING = NO
/** \file
 *  \section values The \c data array \f$n\f$\anchor title_anchor
 *  Its \f$n\f$\anchor text_anchor values come from an included file:
 *  see \ref text_anchor.
 */

/** \brief Values from the included file. */
int data[] = {
#	1	"values.inc"	1
  42
#	20	"900_scanner_npos.cpp"	2
};
