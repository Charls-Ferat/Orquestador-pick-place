/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: graythresh.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "graythresh.h"
#include "imhist.h"
#include "otsuthresh.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : const float b_I[2073600]
 * Return Type  : double
 */
double graythresh(const float b_I[2073600])
{
  static unsigned char c_I[2073600];
  int b_index;
  for (b_index = 0; b_index < 2073600; b_index++) {
    float val;
    val = b_I[b_index] * 255.0F;
    if (val > 255.0F) {
      c_I[b_index] = MAX_uint8_T;
    } else {
      c_I[b_index] = (unsigned char)(val + 0.5F);
    }
  }
  double dv[256];
  imhist(c_I, dv);
  return otsuthresh(dv);
}

/*
 * File trailer for graythresh.c
 *
 * [EOF]
 */
