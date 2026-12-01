/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: imhist.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "imhist.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : const unsigned char varargin_1[2073600]
 *                double yout[256]
 * Return Type  : void
 */
void imhist(const unsigned char varargin_1[2073600], double yout[256])
{
  double localBins1[256];
  double localBins2[256];
  double localBins3[256];
  int b_i;
  int i;
  memset(&yout[0], 0, 256U * sizeof(double));
  memset(&localBins1[0], 0, 256U * sizeof(double));
  memset(&localBins2[0], 0, 256U * sizeof(double));
  memset(&localBins3[0], 0, 256U * sizeof(double));
  for (i = 0; i + 4 <= 2073600; i += 4) {
    int localBins2_tmp;
    localBins1[varargin_1[i]]++;
    localBins2_tmp = varargin_1[i + 1];
    localBins2[localBins2_tmp]++;
    localBins2_tmp = varargin_1[i + 2];
    localBins3[localBins2_tmp]++;
    localBins2_tmp = varargin_1[i + 3];
    yout[localBins2_tmp]++;
  }
  while (i + 1 <= 2073600) {
    yout[varargin_1[i]]++;
    i++;
  }
  for (b_i = 0; b_i < 256; b_i++) {
    yout[b_i] =
        ((yout[b_i] + localBins1[b_i]) + localBins2[b_i]) + localBins3[b_i];
  }
}

/*
 * File trailer for imhist.c
 *
 * [EOF]
 */
