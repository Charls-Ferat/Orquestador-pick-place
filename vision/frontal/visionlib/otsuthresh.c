/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: otsuthresh.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "otsuthresh.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : const double counts[256]
 * Return Type  : double
 */
double otsuthresh(const double counts[256])
{
  double mu[256];
  double omega[256];
  double idx;
  double maxval;
  double num_maxval;
  double p;
  double t;
  int k;
  t = 0.0;
  for (k = 0; k < 256; k++) {
    t += counts[k];
  }
  omega[0] = counts[0] / t;
  mu[0] = omega[0];
  for (k = 0; k < 255; k++) {
    p = counts[k + 1] / t;
    omega[k + 1] = omega[k] + p;
    mu[k + 1] = mu[k] + p * ((double)k + 2.0);
  }
  maxval = rtMinusInf;
  idx = 0.0;
  num_maxval = 0.0;
  for (k = 0; k < 255; k++) {
    t = omega[k];
    p = mu[255] * t - mu[k];
    t = p * p / (t * (1.0 - t));
    if (t > maxval) {
      maxval = t;
      idx = (double)k + 1.0;
      num_maxval = 1.0;
    } else if (t == maxval) {
      idx += (double)k + 1.0;
      num_maxval++;
    }
  }
  if (!rtIsInf(maxval)) {
    idx /= num_maxval;
    t = (idx - 1.0) / 255.0;
  } else {
    t = 0.0;
  }
  return t;
}

/*
 * File trailer for otsuthresh.c
 *
 * [EOF]
 */
