/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xnrm2.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "xnrm2.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
/*
 * Arguments    : int n
 *                const double x[8]
 *                int ix0
 * Return Type  : double
 */
double b_xnrm2(int n, const double x[8], int ix0)
{
  double scale;
  double y;
  int k;
  int kend;
  bool b;
  y = 0.0;
  scale = 3.312168642111238E-170;
  kend = ix0 + n;
  for (k = ix0; k < kend; k++) {
    double absxk;
    absxk = fabs(x[k - 1]);
    if (absxk > scale) {
      double t;
      t = scale / absxk;
      y = y * t * t + 1.0;
      scale = absxk;
    } else {
      double t;
      t = absxk / scale;
      y += t * t;
    }
  }
  y = scale * sqrt(y);
  b = rtIsNaN(y);
  if (b) {
    int b_k;
    b_k = ix0;
    int exitg1;
    do {
      exitg1 = 0;
      if (b_k <= kend - 1) {
        if (rtIsNaN(x[b_k - 1])) {
          exitg1 = 1;
        } else {
          b_k++;
        }
      } else {
        y = rtInf;
        exitg1 = 1;
      }
    } while (exitg1 == 0);
  }
  return y;
}

/*
 * Arguments    : int n
 *                const double x[64]
 *                int ix0
 * Return Type  : double
 */
double xnrm2(int n, const double x[64], int ix0)
{
  double scale;
  double y;
  int k;
  int kend;
  bool b;
  y = 0.0;
  scale = 3.312168642111238E-170;
  kend = ix0 + n;
  for (k = ix0; k < kend; k++) {
    double absxk;
    absxk = fabs(x[k - 1]);
    if (absxk > scale) {
      double t;
      t = scale / absxk;
      y = y * t * t + 1.0;
      scale = absxk;
    } else {
      double t;
      t = absxk / scale;
      y += t * t;
    }
  }
  y = scale * sqrt(y);
  b = rtIsNaN(y);
  if (b) {
    int b_k;
    b_k = ix0;
    int exitg1;
    do {
      exitg1 = 0;
      if (b_k <= kend - 1) {
        if (rtIsNaN(x[b_k - 1])) {
          exitg1 = 1;
        } else {
          b_k++;
        }
      } else {
        y = rtInf;
        exitg1 = 1;
      }
    } while (exitg1 == 0);
  }
  return y;
}

/*
 * File trailer for xnrm2.c
 *
 * [EOF]
 */
