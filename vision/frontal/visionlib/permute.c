/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: permute.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "permute.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : const unsigned char a[6220800]
 *                unsigned char b[6220800]
 * Return Type  : void
 */
void permute(const unsigned char a[6220800], unsigned char b[6220800])
{
  int b_k;
  int k;
  for (k = 0; k < 1080; k++) {
    for (b_k = 0; b_k < 1920; b_k++) {
      int b_b_tmp;
      int b_tmp;
      b_tmp = 3 * b_k + 5760 * k;
      b_b_tmp = k + 1080 * b_k;
      b[b_b_tmp] = a[b_tmp];
      b[b_b_tmp + 2073600] = a[b_tmp + 1];
      b[b_b_tmp + 4147200] = a[b_tmp + 2];
    }
  }
}

/*
 * File trailer for permute.c
 *
 * [EOF]
 */
