/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: imfindcircles.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "imfindcircles.h"
#include "chaccum.h"
#include "chcenters.h"
#include "rt_nonfinite.h"
#include "visionlib_emxutil.h"
#include "visionlib_types.h"
#include "rt_defines.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
/*
 * Arguments    : const unsigned char varargin_1[2073600]
 *                emxArray_real_T *centers
 *                emxArray_real_T *r_estimated
 * Return Type  : void
 */
void imfindcircles(const unsigned char varargin_1[2073600],
                   emxArray_real_T *centers, emxArray_real_T *r_estimated)
{
  static creal_T accumMatrix[2073600];
  static float gradientImg[2073600];
  emxArray_boolean_T *x;
  emxArray_creal_T *c_x;
  emxArray_int32_T *ii;
  emxArray_real_T *b_centers;
  emxArray_real_T *b_x;
  emxArray_real_T *idx2Keep;
  emxArray_real_T *metric;
  creal_T *b_x_data;
  double *centers_data;
  double *idx2Keep_data;
  double *r_estimated_data;
  int b_k;
  int i;
  int k;
  int *ii_data;
  bool exitg1;
  bool y;
  bool *x_data;
  centers->size[0] = 0;
  centers->size[1] = 0;
  r_estimated->size[0] = 0;
  r_estimated->size[1] = 0;
  chaccum(varargin_1, accumMatrix, gradientImg);
  y = false;
  k = 0;
  exitg1 = false;
  while (!exitg1 && (k < 2073600)) {
    if (((accumMatrix[k].re == 0.0) && (accumMatrix[k].im == 0.0)) ||
        (rtIsNaN(accumMatrix[k].re) || rtIsNaN(accumMatrix[k].im))) {
      k++;
    } else {
      y = true;
      exitg1 = true;
    }
  }
  emxInit_real_T(&idx2Keep, 1);
  emxInit_real_T(&metric, 2);
  emxInit_boolean_T(&x, 2);
  emxInit_int32_T(&ii);
  emxInit_real_T(&b_x, 1);
  emxInit_creal_T(&c_x, 1);
  emxInit_real_T(&b_centers, 2);
  if (y) {
    chcenters(accumMatrix, centers, metric);
    r_estimated_data = metric->data;
    centers_data = centers->data;
    if ((centers->size[0] != 0) && (centers->size[1] != 0)) {
      int idx;
      int loop_ub;
      k = x->size[0] * x->size[1];
      x->size[0] = metric->size[0];
      x->size[1] = metric->size[1];
      emxEnsureCapacity_boolean_T(x, k);
      x_data = x->data;
      loop_ub = metric->size[0] * metric->size[1];
      for (b_k = 0; b_k < loop_ub; b_k++) {
        x_data[b_k] = (r_estimated_data[b_k] >= 0.050000000000000044);
      }
      idx = 0;
      k = ii->size[0];
      ii->size[0] = loop_ub;
      emxEnsureCapacity_int32_T(ii, k);
      ii_data = ii->data;
      k = 0;
      exitg1 = false;
      while (!exitg1 && (k <= loop_ub - 1)) {
        if (x_data[k]) {
          idx++;
          ii_data[idx - 1] = k + 1;
          if (idx >= loop_ub) {
            exitg1 = true;
          } else {
            k++;
          }
        } else {
          k++;
        }
      }
      if ((loop_ub == 1) && (idx == 0)) {
        ii->size[0] = 0;
      } else {
        k = ii->size[0];
        if (idx < 1) {
          ii->size[0] = 0;
        } else {
          ii->size[0] = idx;
        }
        emxEnsureCapacity_int32_T(ii, k);
        ii_data = ii->data;
      }
      idx = ii->size[0];
      k = idx2Keep->size[0];
      idx2Keep->size[0] = ii->size[0];
      emxEnsureCapacity_real_T(idx2Keep, k);
      idx2Keep_data = idx2Keep->data;
      for (b_k = 0; b_k < idx; b_k++) {
        idx2Keep_data[b_k] = ii_data[b_k];
      }
      loop_ub = centers->size[1];
      k = b_centers->size[0] * b_centers->size[1];
      b_centers->size[0] = ii->size[0];
      b_centers->size[1] = centers->size[1];
      emxEnsureCapacity_real_T(b_centers, k);
      r_estimated_data = b_centers->data;
      for (b_k = 0; b_k < loop_ub; b_k++) {
        for (i = 0; i < idx; i++) {
          r_estimated_data[i + b_centers->size[0] * b_k] =
              centers_data[((int)idx2Keep_data[i] + centers->size[0] * b_k) -
                           1];
        }
      }
      k = centers->size[0] * centers->size[1];
      centers->size[0] = ii->size[0];
      centers->size[1] = loop_ub;
      emxEnsureCapacity_real_T(centers, k);
      centers_data = centers->data;
      k = b_centers->size[0] * b_centers->size[1];
      for (b_k = 0; b_k < k; b_k++) {
        centers_data[b_k] = r_estimated_data[b_k];
      }
      if (idx2Keep->size[0] == 0) {
        centers->size[0] = 0;
        centers->size[1] = 0;
      } else {
        double d_x;
        k = idx2Keep->size[0];
        idx2Keep->size[0] = ii->size[0];
        emxEnsureCapacity_real_T(idx2Keep, k);
        idx2Keep_data = idx2Keep->data;
        k = b_x->size[0];
        b_x->size[0] = ii->size[0];
        emxEnsureCapacity_real_T(b_x, k);
        r_estimated_data = b_x->data;
        for (b_k = 0; b_k < idx; b_k++) {
          d_x = centers_data[b_k + centers->size[0]];
          if (fabs(d_x) < 4.503599627370496E+15) {
            if (d_x >= 0.5) {
              d_x = floor(d_x + 0.5);
            } else if (d_x > -0.5) {
              d_x *= 0.0;
            } else {
              d_x = ceil(d_x - 0.5);
            }
          }
          idx2Keep_data[b_k] = d_x;
          d_x = centers_data[b_k];
          if (fabs(d_x) < 4.503599627370496E+15) {
            if (d_x >= 0.5) {
              d_x = floor(d_x + 0.5);
            } else if (d_x > -0.5) {
              d_x *= 0.0;
            } else {
              d_x = ceil(d_x - 0.5);
            }
          }
          r_estimated_data[b_k] = d_x;
        }
        k = c_x->size[0];
        c_x->size[0] = idx;
        emxEnsureCapacity_creal_T(c_x, k);
        b_x_data = c_x->data;
        for (b_k = 0; b_k < idx; b_k++) {
          b_x_data[b_k] =
              accumMatrix[((int)idx2Keep_data[b_k] +
                           1080 * ((int)r_estimated_data[b_k] - 1)) -
                          1];
        }
        k = idx2Keep->size[0];
        idx2Keep->size[0] = idx;
        emxEnsureCapacity_real_T(idx2Keep, k);
        idx2Keep_data = idx2Keep->data;
        for (b_k = 0; b_k < idx; b_k++) {
          double e_x;
          d_x = b_x_data[b_k].im;
          e_x = b_x_data[b_k].re;
          if (rtIsNaN(d_x) || rtIsNaN(e_x)) {
            d_x = rtNaN;
          } else if (rtIsInf(d_x) && rtIsInf(e_x)) {
            if (d_x > 0.0) {
              k = 1;
            } else {
              k = -1;
            }
            if (e_x > 0.0) {
              loop_ub = 1;
            } else {
              loop_ub = -1;
            }
            d_x = atan2(k, loop_ub);
          } else if (e_x == 0.0) {
            if (d_x > 0.0) {
              d_x = RT_PI / 2.0;
            } else if (d_x < 0.0) {
              d_x = -(RT_PI / 2.0);
            } else {
              d_x = 0.0;
            }
          } else {
            d_x = atan2(d_x, e_x);
          }
          idx2Keep_data[b_k] = d_x;
        }
        for (b_k = 0; b_k < idx; b_k++) {
          idx2Keep_data[b_k] = (idx2Keep_data[b_k] + 3.141592653589793) /
                                   6.283185307179586 * 0.7884573603642706 +
                               3.912023005428146;
        }
        for (b_k = 0; b_k < idx; b_k++) {
          idx2Keep_data[b_k] = exp(idx2Keep_data[b_k]);
        }
        k = r_estimated->size[0] * r_estimated->size[1];
        r_estimated->size[0] = idx;
        r_estimated->size[1] = 1;
        emxEnsureCapacity_real_T(r_estimated, k);
        r_estimated_data = r_estimated->data;
        for (b_k = 0; b_k < idx; b_k++) {
          r_estimated_data[b_k] = idx2Keep_data[b_k];
        }
      }
    }
  }
  emxFree_real_T(&b_centers);
  emxFree_creal_T(&c_x);
  emxFree_real_T(&b_x);
  emxFree_int32_T(&ii);
  emxFree_boolean_T(&x);
  emxFree_real_T(&metric);
  emxFree_real_T(&idx2Keep);
}

/*
 * File trailer for imfindcircles.c
 *
 * [EOF]
 */
