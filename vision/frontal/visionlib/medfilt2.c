/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: medfilt2.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "medfilt2.h"
#include "medfilt21.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : const double varargin_1[2073600]
 *                double b[2073600]
 * Return Type  : void
 */
void medfilt2(const double varargin_1[2073600], double b[2073600])
{
  static double inImg[2085616];
  int b_i;
  int c_i;
  int i;
  int i1;
  for (i = 0; i < 1084; i++) {
    inImg[i] = 0.0;
    inImg[i + 2083448] = 0.0;
    inImg[i + 1084] = 0.0;
    inImg[i + 2084532] = 0.0;
  }
  for (i = 0; i < 1920; i++) {
    int inImg_tmp;
    inImg_tmp = 1084 * (i + 2);
    inImg[inImg_tmp] = 0.0;
    inImg[inImg_tmp + 1082] = 0.0;
    inImg[inImg_tmp + 1] = 0.0;
    inImg[inImg_tmp + 1083] = 0.0;
    memcpy(&inImg[inImg_tmp + 2], &varargin_1[i * 1080],
           1080U * sizeof(double));
  }
  for (i = 0; i < 1920; i++) {
    for (b_i = 0; b_i < 1080; b_i++) {
      double b_inImg[25];
      for (c_i = 0; c_i < 5; c_i++) {
        for (i1 = 0; i1 < 5; i1++) {
          b_inImg[i1 + 5 * c_i] = inImg[(i1 + b_i) + 1084 * (c_i + i)];
        }
      }
      b[b_i + 1080 * i] = median25(b_inImg);
    }
  }
}

/*
 * File trailer for medfilt2.c
 *
 * [EOF]
 */
