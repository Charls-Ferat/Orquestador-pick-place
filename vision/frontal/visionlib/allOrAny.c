/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: allOrAny.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "allOrAny.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : const bool x_data[]
 *                int x_size
 * Return Type  : bool
 */
bool vectorAny(const bool x_data[], int x_size)
{
  int k;
  bool exitg1;
  bool y;
  y = false;
  k = 0;
  exitg1 = false;
  while (!exitg1 && (k <= x_size - 1)) {
    if (x_data[k]) {
      y = true;
      exitg1 = true;
    } else {
      k++;
    }
  }
  return y;
}

/*
 * File trailer for allOrAny.c
 *
 * [EOF]
 */
