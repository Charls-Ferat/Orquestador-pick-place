/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: conv2.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "conv2.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : const double a[2079604]
 *                const double b[9]
 *                double c[2073600]
 * Return Type  : void
 */
void conv2(const double a[2079604], const double b[9], double c[2073600])
{
  int i;
  int ib;
  int j;
  int jb;
  memset(&c[0], 0, 2073600U * sizeof(double));
  for (j = 0; j < 1920; j++) {
    int cColOffset;
    cColOffset = j * 1080;
    for (jb = 0; jb < 3; jb++) {
      int aColOffset;
      int bColOffset;
      aColOffset = (j + jb) * 1082;
      bColOffset = 8 - jb * 3;
      for (ib = 0; ib < 3; ib++) {
        double bij;
        int ia;
        bij = b[bColOffset - ib];
        ia = aColOffset + ib;
        for (i = 0; i < 1080; i++) {
          int c_tmp;
          c_tmp = cColOffset + i;
          c[c_tmp] += bij * a[ia + i];
        }
      }
    }
  }
}

/*
 * File trailer for conv2.c
 *
 * [EOF]
 */
