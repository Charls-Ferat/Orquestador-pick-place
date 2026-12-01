/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: mean.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "mean.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : const double x[8]
 *                double y[2]
 * Return Type  : void
 */
void mean(const double x[8], double y[2])
{
  int xi;
  for (xi = 0; xi < 2; xi++) {
    int xpageoffset;
    xpageoffset = xi << 2;
    y[xi] = (((x[xpageoffset] + x[xpageoffset + 1]) + x[xpageoffset + 2]) +
             x[xpageoffset + 3]) /
            4.0;
  }
}

/*
 * File trailer for mean.c
 *
 * [EOF]
 */
