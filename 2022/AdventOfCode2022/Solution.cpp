#include "Solution.h"

Solutions& Solutions::get() {
  static Solutions s_solutions;
  return s_solutions;
}