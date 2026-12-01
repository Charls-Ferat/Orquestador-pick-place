/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: imhmax.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "imhmax.h"
#include "NeighborhoodProcessor.h"
#include "minOrMax.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : const double b_I[2073600]
 *                double J[2073600]
 * Return Type  : void
 */
void imhmax(const double b_I[2073600], double J[2073600])
{
  static int locationStack[4147200];
  double J_data[9];
  double d;
  int imnhSubs[18];
  int iv1[18];
  int imnhInds_[9];
  int imnhInds_data[9];
  int iv[9];
  int b_pixelSub[2];
  int b_k;
  int b_x;
  int i;
  int pInd;
  int r;
  int stackTop;
  int x;
  int z;
  bool isInside[9];
  bool exitg1;
  for (i = 0; i < 2073600; i++) {
    d = b_I[i];
    J[i] = d - 0.05000000000000004;
    if (d - 0.05000000000000004 > d) {
      J[i] = d;
    }
  }
  for (i = 0; i < 9; i++) {
    iv[i] = 0;
  }
  int k[2];
  int pixelSub[2];
  memset(&iv1[0], 0, 18U * sizeof(int));
  c_NeighborhoodProcessor_compute(iv, imnhInds_, iv1, pixelSub, k);
  for (pInd = 0; pInd < 2073600; pInd++) {
    for (i = 0; i < 9; i++) {
      imnhInds_[i] = (iv[i] + pInd) + 1;
    }
    r = pInd - 1080 * (int)((unsigned int)pInd / 1080U);
    x = pInd - r;
    if (x >= 0) {
      b_x = x;
    } else {
      b_x = -x;
    }
    z = (int)((unsigned int)b_x / 1080U);
    b_x -= z * 1080;
    if (b_x >= 540) {
      z++;
    }
    if (x < 0) {
      z = -z;
    }
    b_pixelSub[1] = z + 1;
    b_pixelSub[0] = r + 1;
    for (i = 0; i < 2; i++) {
      r = b_pixelSub[i];
      for (b_k = 0; b_k < 9; b_k++) {
        x = b_k + 9 * i;
        imnhSubs[x] = iv1[x] + r;
      }
    }
    z = 0;
    r = 0;
    for (i = 0; i < 9; i++) {
      isInside[i] = true;
      x = 0;
      exitg1 = false;
      while (!exitg1 && (x < 2)) {
        b_x = imnhSubs[i + 9 * x];
        if ((b_x < 1) || (b_x > 840 * x + 1080)) {
          isInside[i] = false;
          exitg1 = true;
        } else {
          x++;
        }
      }
      if (isInside[i]) {
        z++;
        imnhInds_data[r] = imnhInds_[i];
        r++;
      }
    }
    for (i = 0; i < z; i++) {
      J_data[i] = J[imnhInds_data[i] - 1];
    }
    J[pInd] = fmin(b_maximum(J_data, z), b_I[pInd]);
  }
  stackTop = -1;
  for (pInd = 2073599; pInd >= 0; pInd--) {
    for (i = 0; i < 9; i++) {
      imnhInds_[i] = (iv[i] + pInd) + 1;
    }
    r = pInd - 1080 * (int)((unsigned int)pInd / 1080U);
    x = pInd - r;
    if (x >= 0) {
      b_x = x;
    } else {
      b_x = -x;
    }
    z = (int)((unsigned int)b_x / 1080U);
    b_x -= z * 1080;
    if (b_x >= 540) {
      z++;
    }
    if (x < 0) {
      z = -z;
    }
    b_pixelSub[1] = z + 1;
    b_pixelSub[0] = r + 1;
    for (i = 0; i < 2; i++) {
      r = b_pixelSub[i];
      for (b_k = 0; b_k < 9; b_k++) {
        x = b_k + 9 * i;
        imnhSubs[x] = iv1[x] + r;
      }
    }
    z = 0;
    r = 0;
    for (i = 0; i < 9; i++) {
      isInside[i] = true;
      x = 0;
      exitg1 = false;
      while (!exitg1 && (x < 2)) {
        b_x = imnhSubs[i + 9 * x];
        if ((b_x < 1) || (b_x > 840 * x + 1080)) {
          isInside[i] = false;
          exitg1 = true;
        } else {
          x++;
        }
      }
      if (isInside[i]) {
        z++;
        imnhInds_data[r] = imnhInds_[i];
        r++;
      }
    }
    for (i = 0; i < z; i++) {
      J_data[i] = J[imnhInds_data[i] - 1];
    }
    J[pInd] = fmin(b_maximum(J_data, z), b_I[pInd]);
    r = 0;
    exitg1 = false;
    while (!exitg1 && (r <= z - 1)) {
      d = J[imnhInds_data[r] - 1];
      if ((d < J[pInd]) && (d < b_I[imnhInds_data[r] - 1])) {
        stackTop++;
        locationStack[stackTop] = pInd + 1;
        exitg1 = true;
      } else {
        r++;
      }
    }
  }
  while (stackTop + 1 > 0) {
    int b_pInd;
    b_pInd = locationStack[stackTop] - 1;
    stackTop--;
    for (i = 0; i < 9; i++) {
      imnhInds_[i] = (iv[i] + b_pInd) + 1;
    }
    r = b_pInd - 1080 * (b_pInd / 1080);
    x = b_pInd - r;
    if (x >= 0) {
      b_x = x;
    } else if (x == MIN_int32_T) {
      b_x = MAX_int32_T;
    } else {
      b_x = -x;
    }
    z = (int)((unsigned int)b_x / 1080U);
    b_x -= z * 1080;
    if (b_x >= 540) {
      z++;
    }
    if (x < 0) {
      z = -z;
    }
    b_pixelSub[1] = z + 1;
    b_pixelSub[0] = r + 1;
    for (i = 0; i < 2; i++) {
      r = b_pixelSub[i];
      for (b_k = 0; b_k < 9; b_k++) {
        x = b_k + 9 * i;
        imnhSubs[x] = iv1[x] + r;
      }
    }
    z = 0;
    r = 0;
    for (i = 0; i < 9; i++) {
      isInside[i] = true;
      x = 0;
      exitg1 = false;
      while (!exitg1 && (x < 2)) {
        b_x = imnhSubs[i + 9 * x];
        if ((b_x < 1) || (b_x > 840 * x + 1080)) {
          isInside[i] = false;
          exitg1 = true;
        } else {
          x++;
        }
      }
      if (isInside[i]) {
        z++;
        imnhInds_data[r] = imnhInds_[i];
        r++;
      }
    }
    for (i = 0; i < z; i++) {
      r = imnhInds_data[i];
      d = J[r - 1];
      if (d < J[b_pInd]) {
        double d1;
        d1 = b_I[r - 1];
        if (d != d1) {
          J[r - 1] = fmin(J[b_pInd], d1);
          stackTop++;
          locationStack[stackTop] = r;
        }
      }
    }
  }
}

/*
 * File trailer for imhmax.c
 *
 * [EOF]
 */
