// objective: a file-local imported function copy must not hide the using target in another file
// input: more_905_second_import.cpp
// input: more_905_measure.hpp
// check: more__905__second__import_8cpp.xml
// check: 905__imported__using__function__link_8cpp.xml
// check: more__905__measure_8hpp.xml
// config: GENERATE_HTML=YES
// config: SOURCE_BROWSER=YES
// config: EXTRACT_ALL=YES
// config: REFERENCES_RELATION=YES
/** \file */

#include "more_905_measure.hpp"

using mixed::measure;

int first_import(int value)
{
  return measure(value);
}
