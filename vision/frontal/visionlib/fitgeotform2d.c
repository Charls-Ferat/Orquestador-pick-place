/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: fitgeotform2d.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "fitgeotform2d.h"
#include "rt_nonfinite.h"
#include "svd.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : const double fixedPoints[8]
 *                double tform_A_[9]
 * Return Type  : void
 */
void fitgeotform2d(const double fixedPoints[8], double tform_A_[9])
{
  static const double b_b[9] = {0.5, 0.0, 0.0, 0.0, 0.5, 0.0, 0.0, 0.0, 1.0};
  static const signed char b_X[8] = {-1, 1, 1, -1, -1, -1, 1, 1};
  double X[64];
  double Tvec[9];
  double y[9];
  double s[8];
  double accumulatedData[2];
  double absx31;
  double b_s;
  double c_sumOfPointDistancesFromOrigin;
  double d;
  double d1;
  double d2;
  double d3;
  double y_idx_1;
  double y_idx_2;
  int i;
  int ijA;
  int j;
  int mmj;
  int r2;
  int r3;
  int xpageoffset;
  signed char ipiv[8];
  bool p;
  for (i = 0; i < 2; i++) {
    xpageoffset = i << 2;
    c_sumOfPointDistancesFromOrigin = fixedPoints[xpageoffset + 1];
    b_s = fixedPoints[xpageoffset + 2];
    absx31 = fixedPoints[xpageoffset + 3];
    y_idx_1 = fixedPoints[xpageoffset];
    y_idx_2 =
        (((y_idx_1 + c_sumOfPointDistancesFromOrigin) + b_s) + absx31) / 4.0;
    accumulatedData[i] = y_idx_2;
    s[xpageoffset] = y_idx_1 - y_idx_2;
    s[xpageoffset + 1] = c_sumOfPointDistancesFromOrigin - y_idx_2;
    s[xpageoffset + 2] = b_s - y_idx_2;
    s[xpageoffset + 3] = absx31 - y_idx_2;
  }
  c_sumOfPointDistancesFromOrigin = fabs(s[0]);
  b_s = fabs(s[4]);
  if (c_sumOfPointDistancesFromOrigin < b_s) {
    c_sumOfPointDistancesFromOrigin /= b_s;
    c_sumOfPointDistancesFromOrigin =
        b_s *
        sqrt(c_sumOfPointDistancesFromOrigin * c_sumOfPointDistancesFromOrigin +
             1.0);
  } else if (c_sumOfPointDistancesFromOrigin > b_s) {
    b_s /= c_sumOfPointDistancesFromOrigin;
    c_sumOfPointDistancesFromOrigin *= sqrt(b_s * b_s + 1.0);
  } else if (rtIsNaN(b_s)) {
    c_sumOfPointDistancesFromOrigin = rtNaN;
  } else {
    c_sumOfPointDistancesFromOrigin *= 1.4142135623730951;
  }
  absx31 = c_sumOfPointDistancesFromOrigin * c_sumOfPointDistancesFromOrigin;
  c_sumOfPointDistancesFromOrigin = fabs(s[1]);
  b_s = fabs(s[5]);
  if (c_sumOfPointDistancesFromOrigin < b_s) {
    c_sumOfPointDistancesFromOrigin /= b_s;
    c_sumOfPointDistancesFromOrigin =
        b_s *
        sqrt(c_sumOfPointDistancesFromOrigin * c_sumOfPointDistancesFromOrigin +
             1.0);
  } else if (c_sumOfPointDistancesFromOrigin > b_s) {
    b_s /= c_sumOfPointDistancesFromOrigin;
    c_sumOfPointDistancesFromOrigin *= sqrt(b_s * b_s + 1.0);
  } else if (rtIsNaN(b_s)) {
    c_sumOfPointDistancesFromOrigin = rtNaN;
  } else {
    c_sumOfPointDistancesFromOrigin *= 1.4142135623730951;
  }
  y_idx_1 = c_sumOfPointDistancesFromOrigin * c_sumOfPointDistancesFromOrigin;
  c_sumOfPointDistancesFromOrigin = fabs(s[2]);
  b_s = fabs(s[6]);
  if (c_sumOfPointDistancesFromOrigin < b_s) {
    c_sumOfPointDistancesFromOrigin /= b_s;
    c_sumOfPointDistancesFromOrigin =
        b_s *
        sqrt(c_sumOfPointDistancesFromOrigin * c_sumOfPointDistancesFromOrigin +
             1.0);
  } else if (c_sumOfPointDistancesFromOrigin > b_s) {
    b_s /= c_sumOfPointDistancesFromOrigin;
    c_sumOfPointDistancesFromOrigin *= sqrt(b_s * b_s + 1.0);
  } else if (rtIsNaN(b_s)) {
    c_sumOfPointDistancesFromOrigin = rtNaN;
  } else {
    c_sumOfPointDistancesFromOrigin *= 1.4142135623730951;
  }
  y_idx_2 = c_sumOfPointDistancesFromOrigin * c_sumOfPointDistancesFromOrigin;
  c_sumOfPointDistancesFromOrigin = fabs(s[3]);
  b_s = fabs(s[7]);
  if (c_sumOfPointDistancesFromOrigin < b_s) {
    c_sumOfPointDistancesFromOrigin /= b_s;
    c_sumOfPointDistancesFromOrigin =
        b_s *
        sqrt(c_sumOfPointDistancesFromOrigin * c_sumOfPointDistancesFromOrigin +
             1.0);
  } else if (c_sumOfPointDistancesFromOrigin > b_s) {
    b_s /= c_sumOfPointDistancesFromOrigin;
    c_sumOfPointDistancesFromOrigin *= sqrt(b_s * b_s + 1.0);
  } else if (rtIsNaN(b_s)) {
    c_sumOfPointDistancesFromOrigin = rtNaN;
  } else {
    c_sumOfPointDistancesFromOrigin *= 1.4142135623730951;
  }
  c_sumOfPointDistancesFromOrigin =
      ((absx31 + y_idx_1) + y_idx_2) +
      c_sumOfPointDistancesFromOrigin * c_sumOfPointDistancesFromOrigin;
  if (c_sumOfPointDistancesFromOrigin > 0.0) {
    c_sumOfPointDistancesFromOrigin =
        2.8284271247461903 / sqrt(c_sumOfPointDistancesFromOrigin);
  } else {
    c_sumOfPointDistancesFromOrigin = 1.0;
  }
  for (i = 0; i < 8; i++) {
    s[i] *= c_sumOfPointDistancesFromOrigin;
  }
  y_idx_1 = 1.0 / c_sumOfPointDistancesFromOrigin;
  tform_A_[0] = y_idx_1;
  tform_A_[3] = 0.0;
  tform_A_[6] = 0.0;
  tform_A_[1] = 0.0;
  tform_A_[4] = y_idx_1;
  tform_A_[7] = 0.0;
  tform_A_[2] = accumulatedData[0];
  tform_A_[5] = accumulatedData[1];
  tform_A_[8] = 1.0;
  X[0] = s[0];
  X[8] = s[4];
  X[16] = 1.0;
  X[24] = 0.0;
  X[32] = 0.0;
  X[40] = 0.0;
  X[48] = s[0];
  X[56] = s[4];
  X[4] = 0.0;
  X[12] = 0.0;
  X[20] = 0.0;
  X[28] = s[0];
  X[36] = s[4];
  X[44] = 1.0;
  X[52] = s[0];
  X[60] = s[4];
  X[1] = s[1];
  X[9] = s[5];
  X[17] = 1.0;
  X[25] = 0.0;
  X[33] = 0.0;
  X[41] = 0.0;
  X[49] = -s[1];
  X[57] = -s[5];
  X[5] = 0.0;
  X[13] = 0.0;
  X[21] = 0.0;
  X[29] = s[1];
  X[37] = s[5];
  X[45] = 1.0;
  X[53] = s[1];
  X[61] = s[5];
  X[2] = s[2];
  X[10] = s[6];
  X[18] = 1.0;
  X[26] = 0.0;
  X[34] = 0.0;
  X[42] = 0.0;
  X[50] = -s[2];
  X[58] = -s[6];
  X[6] = 0.0;
  X[14] = 0.0;
  X[22] = 0.0;
  X[30] = s[2];
  X[38] = s[6];
  X[46] = 1.0;
  X[54] = -s[2];
  X[62] = -s[6];
  X[3] = s[3];
  X[11] = s[7];
  X[19] = 1.0;
  X[27] = 0.0;
  X[35] = 0.0;
  X[43] = 0.0;
  X[51] = s[3];
  X[59] = s[7];
  X[7] = 0.0;
  X[15] = 0.0;
  X[23] = 0.0;
  X[31] = s[3];
  X[39] = s[7];
  X[47] = 1.0;
  X[55] = -s[3];
  X[63] = -s[7];
  p = true;
  for (i = 0; i < 64; i++) {
    if (p) {
      c_sumOfPointDistancesFromOrigin = X[i];
      if (rtIsInf(c_sumOfPointDistancesFromOrigin) ||
          rtIsNaN(c_sumOfPointDistancesFromOrigin)) {
        p = false;
      }
    } else {
      p = false;
    }
  }
  if (p) {
    svd(X, s);
  } else {
    for (i = 0; i < 8; i++) {
      s[i] = rtNaN;
    }
  }
  c_sumOfPointDistancesFromOrigin = fabs(s[0]);
  if (!rtIsInf(c_sumOfPointDistancesFromOrigin) &&
      !rtIsNaN(c_sumOfPointDistancesFromOrigin) &&
      !(c_sumOfPointDistancesFromOrigin < 4.450147717014403E-308)) {
    frexp(c_sumOfPointDistancesFromOrigin, &r2);
  }
  for (i = 0; i < 8; i++) {
    ipiv[i] = (signed char)(i + 1);
  }
  for (j = 0; j < 7; j++) {
    int b;
    int jj;
    mmj = 6 - j;
    b = j * 9;
    jj = j * 9;
    xpageoffset = 9 - j;
    r2 = 0;
    c_sumOfPointDistancesFromOrigin = fabs(X[jj]);
    for (i = 2; i < xpageoffset; i++) {
      b_s = fabs(X[(b + i) - 1]);
      if (b_s > c_sumOfPointDistancesFromOrigin) {
        r2 = i - 1;
        c_sumOfPointDistancesFromOrigin = b_s;
      }
    }
    if (X[jj + r2] != 0.0) {
      if (r2 != 0) {
        r2 += j;
        ipiv[j] = (signed char)(r2 + 1);
        for (i = 0; i < 8; i++) {
          xpageoffset = i << 3;
          r3 = j + xpageoffset;
          c_sumOfPointDistancesFromOrigin = X[r3];
          xpageoffset += r2;
          X[r3] = X[xpageoffset];
          X[xpageoffset] = c_sumOfPointDistancesFromOrigin;
        }
      }
      xpageoffset = (jj - j) + 8;
      for (i = b + 2; i <= xpageoffset; i++) {
        X[i - 1] /= X[jj];
      }
    }
    xpageoffset = jj;
    for (i = 0; i <= mmj; i++) {
      c_sumOfPointDistancesFromOrigin = X[(b + (i << 3)) + 8];
      if (c_sumOfPointDistancesFromOrigin != 0.0) {
        r2 = (xpageoffset - j) + 16;
        for (ijA = xpageoffset + 10; ijA <= r2; ijA++) {
          X[ijA - 1] += X[((jj + ijA) - xpageoffset) - 9] *
                        -c_sumOfPointDistancesFromOrigin;
        }
      }
      xpageoffset += 8;
    }
  }
  for (i = 0; i < 8; i++) {
    s[i] = b_X[i];
  }
  for (i = 0; i < 7; i++) {
    signed char b_i;
    b_i = ipiv[i];
    if (b_i != i + 1) {
      xpageoffset = (int)s[i];
      s[i] = s[b_i - 1];
      s[b_i - 1] = xpageoffset;
    }
  }
  for (i = 0; i < 8; i++) {
    xpageoffset = i << 3;
    if (s[i] != 0.0) {
      for (ijA = i + 2; ijA < 9; ijA++) {
        s[ijA - 1] -= s[i] * X[(ijA + xpageoffset) - 1];
      }
    }
  }
  for (i = 7; i >= 0; i--) {
    xpageoffset = i << 3;
    c_sumOfPointDistancesFromOrigin = s[i];
    if (c_sumOfPointDistancesFromOrigin != 0.0) {
      c_sumOfPointDistancesFromOrigin /= X[i + xpageoffset];
      s[i] = c_sumOfPointDistancesFromOrigin;
      for (ijA = 0; ijA < i; ijA++) {
        s[ijA] -= s[i] * X[ijA + xpageoffset];
      }
    }
  }
  memcpy(&Tvec[0], &s[0], 8U * sizeof(double));
  Tvec[8] = 1.0;
  memset(&y[0], 0, 9U * sizeof(double));
  for (i = 0; i < 3; i++) {
    c_sumOfPointDistancesFromOrigin = y[3 * i];
    xpageoffset = 3 * i + 1;
    r2 = 3 * i + 2;
    for (ijA = 0; ijA < 3; ijA++) {
      b_s = b_b[ijA + 3 * i];
      c_sumOfPointDistancesFromOrigin += Tvec[3 * ijA] * b_s;
      y[xpageoffset] += Tvec[3 * ijA + 1] * b_s;
      y[r2] += Tvec[3 * ijA + 2] * b_s;
    }
    y[3 * i] = c_sumOfPointDistancesFromOrigin;
  }
  xpageoffset = 0;
  r2 = 1;
  r3 = 2;
  if (fabs(accumulatedData[0]) > y_idx_1) {
    xpageoffset = 2;
    r3 = 0;
  }
  tform_A_[1] = 0.0 / tform_A_[xpageoffset];
  tform_A_[r3] /= tform_A_[xpageoffset];
  tform_A_[4] -= tform_A_[1] * tform_A_[xpageoffset + 3];
  tform_A_[r3 + 3] -= tform_A_[r3] * tform_A_[xpageoffset + 3];
  tform_A_[7] = 0.0 - tform_A_[1] * tform_A_[xpageoffset + 6];
  tform_A_[r3 + 6] -= tform_A_[r3] * tform_A_[xpageoffset + 6];
  if (fabs(tform_A_[r3 + 3]) > fabs(tform_A_[4])) {
    r2 = r3;
    r3 = 1;
  }
  tform_A_[r3 + 3] /= tform_A_[r2 + 3];
  tform_A_[r3 + 6] -= tform_A_[r3 + 3] * tform_A_[r2 + 6];
  d = y[xpageoffset];
  d1 = y[r2] - d * tform_A_[r2];
  c_sumOfPointDistancesFromOrigin = tform_A_[r3 + 3];
  b_s = tform_A_[r3 + 6];
  d2 =
      ((y[r3] - d * tform_A_[r3]) - d1 * c_sumOfPointDistancesFromOrigin) / b_s;
  Tvec[2] = d2;
  y_idx_1 = tform_A_[xpageoffset + 6];
  d -= d2 * y_idx_1;
  y_idx_2 = tform_A_[r2 + 6];
  d1 -= d2 * y_idx_2;
  absx31 = tform_A_[r2 + 3];
  d1 /= absx31;
  Tvec[1] = d1;
  d3 = tform_A_[xpageoffset + 3];
  d -= d1 * d3;
  d /= tform_A_[xpageoffset];
  Tvec[0] = d;
  d = y[xpageoffset + 3];
  d1 = y[r2 + 3] - d * tform_A_[r2];
  d2 = ((y[r3 + 3] - d * tform_A_[r3]) - d1 * c_sumOfPointDistancesFromOrigin) /
       b_s;
  Tvec[5] = d2;
  d -= d2 * y_idx_1;
  d1 -= d2 * y_idx_2;
  d1 /= absx31;
  Tvec[4] = d1;
  d -= d1 * d3;
  d /= tform_A_[xpageoffset];
  Tvec[3] = d;
  d = y[xpageoffset + 6];
  d1 = y[r2 + 6] - d * tform_A_[r2];
  d2 = ((y[r3 + 6] - d * tform_A_[r3]) - d1 * c_sumOfPointDistancesFromOrigin) /
       b_s;
  Tvec[8] = d2;
  d -= d2 * y_idx_1;
  d1 -= d2 * y_idx_2;
  d1 /= absx31;
  Tvec[7] = d1;
  d -= d1 * d3;
  d /= tform_A_[xpageoffset];
  Tvec[6] = d;
  memcpy(&tform_A_[0], &Tvec[0], 9U * sizeof(double));
  xpageoffset = 0;
  r2 = 3;
  r3 = 6;
  c_sumOfPointDistancesFromOrigin = fabs(Tvec[0]);
  b_s = fabs(Tvec[1]);
  absx31 = fabs(Tvec[2]);
  if ((b_s > c_sumOfPointDistancesFromOrigin) && (b_s > absx31)) {
    xpageoffset = 3;
    r2 = 0;
    tform_A_[0] = Tvec[1];
    tform_A_[1] = Tvec[0];
    tform_A_[3] = Tvec[4];
    tform_A_[4] = Tvec[3];
    tform_A_[6] = d1;
    tform_A_[7] = d;
  } else if (absx31 > c_sumOfPointDistancesFromOrigin) {
    xpageoffset = 6;
    r3 = 0;
    tform_A_[0] = Tvec[2];
    tform_A_[2] = Tvec[0];
    tform_A_[3] = Tvec[5];
    tform_A_[5] = Tvec[3];
    tform_A_[6] = d2;
    tform_A_[8] = d;
  }
  tform_A_[1] /= tform_A_[0];
  tform_A_[2] /= tform_A_[0];
  tform_A_[4] -= tform_A_[1] * tform_A_[3];
  tform_A_[5] -= tform_A_[2] * tform_A_[3];
  tform_A_[7] -= tform_A_[1] * tform_A_[6];
  tform_A_[8] -= tform_A_[2] * tform_A_[6];
  if (fabs(tform_A_[5]) > fabs(tform_A_[4])) {
    mmj = r2;
    r2 = r3;
    r3 = mmj;
    c_sumOfPointDistancesFromOrigin = tform_A_[1];
    tform_A_[1] = tform_A_[2];
    tform_A_[2] = c_sumOfPointDistancesFromOrigin;
    c_sumOfPointDistancesFromOrigin = tform_A_[4];
    tform_A_[4] = tform_A_[5];
    tform_A_[5] = c_sumOfPointDistancesFromOrigin;
    c_sumOfPointDistancesFromOrigin = tform_A_[7];
    tform_A_[7] = tform_A_[8];
    tform_A_[8] = c_sumOfPointDistancesFromOrigin;
  }
  tform_A_[5] /= tform_A_[4];
  tform_A_[8] -= tform_A_[5] * tform_A_[7];
  c_sumOfPointDistancesFromOrigin =
      (tform_A_[1] * tform_A_[5] - tform_A_[2]) / tform_A_[8];
  b_s = -(tform_A_[1] + tform_A_[7] * c_sumOfPointDistancesFromOrigin) /
        tform_A_[4];
  Tvec[xpageoffset] = ((1.0 - tform_A_[3] * b_s) -
                       tform_A_[6] * c_sumOfPointDistancesFromOrigin) /
                      tform_A_[0];
  Tvec[xpageoffset + 1] = b_s;
  Tvec[xpageoffset + 2] = c_sumOfPointDistancesFromOrigin;
  c_sumOfPointDistancesFromOrigin = -tform_A_[5] / tform_A_[8];
  b_s = (1.0 - tform_A_[7] * c_sumOfPointDistancesFromOrigin) / tform_A_[4];
  Tvec[r2] =
      -(tform_A_[3] * b_s + tform_A_[6] * c_sumOfPointDistancesFromOrigin) /
      tform_A_[0];
  Tvec[r2 + 1] = b_s;
  Tvec[r2 + 2] = c_sumOfPointDistancesFromOrigin;
  c_sumOfPointDistancesFromOrigin = 1.0 / tform_A_[8];
  b_s = -tform_A_[7] * c_sumOfPointDistancesFromOrigin / tform_A_[4];
  Tvec[r3] =
      -(tform_A_[3] * b_s + tform_A_[6] * c_sumOfPointDistancesFromOrigin) /
      tform_A_[0];
  Tvec[r3 + 1] = b_s;
  Tvec[r3 + 2] = c_sumOfPointDistancesFromOrigin;
  c_sumOfPointDistancesFromOrigin = Tvec[8];
  for (i = 0; i < 9; i++) {
    Tvec[i] /= c_sumOfPointDistancesFromOrigin;
  }
  for (i = 0; i < 3; i++) {
    tform_A_[3 * i] = Tvec[i];
    tform_A_[3 * i + 1] = Tvec[i + 3];
    tform_A_[3 * i + 2] = Tvec[i + 6];
  }
}

/*
 * File trailer for fitgeotform2d.c
 *
 * [EOF]
 */
