/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: isequal.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "isequal.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : const bool varargin_1[2073600]
 *                const bool varargin_2[2073600]
 * Return Type  : bool
 */
bool isequal(const bool varargin_1[2073600], const bool varargin_2[2073600])
{
  int k;
  bool exitg1;
  bool p;
  p = true;
  k = 0;
  exitg1 = false;
  while (!exitg1 && (k < 2073600)) {
    if ((signed char)varargin_1[k] != (signed char)varargin_2[k]) {
      p = false;
      exitg1 = true;
    } else {
      k++;
    }
  }
  return p;
}

/*
 * File trailer for isequal.c
 *
 * [EOF]
 */
