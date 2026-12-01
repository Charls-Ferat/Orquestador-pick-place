/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: hypot.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "hypot.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
/*
 * Arguments    : double x
 *                double y
 * Return Type  : double
 */
double b_hypot(double x, double y)
{
  double b;
  double r;
  r = fabs(x);
  b = fabs(y);
  if (r < b) {
    r /= b;
    r = b * sqrt(r * r + 1.0);
  } else if (r > b) {
    b /= r;
    r *= sqrt(b * b + 1.0);
  } else if (rtIsNaN(b)) {
    r = rtNaN;
  } else {
    r *= 1.4142135623730951;
  }
  return r;
}

/*
 * File trailer for hypot.c
 *
 * [EOF]
 */
