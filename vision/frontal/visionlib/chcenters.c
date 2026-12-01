/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: chcenters.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "chcenters.h"
#include "imhmax.h"
#include "imregionalmax.h"
#include "medfilt2.h"
#include "regionprops.h"
#include "rt_nonfinite.h"
#include "sort.h"
#include "visionlib_emxutil.h"
#include "visionlib_types.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
/*
 * Arguments    : const creal_T varargin_1[2073600]
 *                emxArray_real_T *centers
 *                emxArray_real_T *metric
 * Return Type  : void
 */
void chcenters(const creal_T varargin_1[2073600], emxArray_real_T *centers,
               emxArray_real_T *metric)
{
  static double Hd[2073600];
  static double accumMatrixRe[2073600];
  static double dv[2073600];
  static bool bw[2073600];
  emxArray_int32_T *iidx;
  emxArray_real_T *b_x;
  emxArray_real_T *x;
  emxArray_real_T *y;
  emxArray_struct_T *s;
  struct_T *s_data;
  double a;
  double *centers_data;
  double *metric_data;
  double *x_data;
  double *y_data;
  int b_i;
  int b_k;
  int idx;
  int k;
  int *iidx_data;
  bool exitg1;
  bool flat;
  centers->size[0] = 0;
  centers->size[1] = 0;
  metric->size[0] = 0;
  metric->size[1] = 0;
  for (k = 0; k < 2073600; k++) {
    double b;
    a = fabs(varargin_1[k].re);
    b = fabs(varargin_1[k].im);
    if (a < b) {
      a /= b;
      accumMatrixRe[k] = b * sqrt(a * a + 1.0);
    } else if (a > b) {
      b /= a;
      accumMatrixRe[k] = a * sqrt(b * b + 1.0);
    } else if (rtIsNaN(b)) {
      accumMatrixRe[k] = rtNaN;
    } else {
      accumMatrixRe[k] = a * 1.4142135623730951;
    }
    bw[k] = (accumMatrixRe[k] == accumMatrixRe[0]);
  }
  flat = true;
  b_k = 0;
  exitg1 = false;
  while (!exitg1 && (b_k <= 2073599)) {
    if (!bw[b_k]) {
      flat = false;
      exitg1 = true;
    } else {
      b_k++;
    }
  }
  if (!flat) {
    medfilt2(accumMatrixRe, dv);
    imhmax(dv, Hd);
    imregionalmax(Hd, bw);
    emxInit_struct_T(&s);
    regionprops(bw, accumMatrixRe, s);
    s_data = s->data;
    if (s->size[0] != 0) {
      int i;
      int i1;
      int nrows;
      i = s->size[0];
      b_k = centers->size[0] * centers->size[1];
      centers->size[0] = s->size[0];
      centers->size[1] = 2;
      emxEnsureCapacity_real_T(centers, b_k);
      centers_data = centers->data;
      for (k = 0; k < i; k++) {
        centers_data[k] = s_data[k].WeightedCentroid[0];
        centers_data[k + centers->size[0]] = s_data[k].WeightedCentroid[1];
      }
      i1 = centers->size[0] - 1;
      for (idx = 0; idx < i; idx++) {
        b_k = i1 - idx;
        if (rtIsNaN(centers_data[b_k]) ||
            rtIsNaN(centers_data[b_k + centers->size[0]])) {
          nrows = centers->size[0];
          for (k = 0; k < 2; k++) {
            for (b_i = b_k + 1; b_i < nrows; b_i++) {
              centers_data[(b_i + centers->size[0] * k) - 1] =
                  centers_data[b_i + centers->size[0] * k];
            }
          }
          if (centers->size[0] - 1 < 1) {
            nrows = 0;
          } else {
            nrows = centers->size[0] - 1;
          }
          for (k = 0; k < 2; k++) {
            for (b_i = 0; b_i < nrows; b_i++) {
              centers_data[b_i + nrows * k] =
                  centers_data[b_i + centers->size[0] * k];
            }
          }
          b_k = centers->size[0] * centers->size[1];
          centers->size[0] = nrows;
          centers->size[1] = 2;
          emxEnsureCapacity_real_T(centers, b_k);
          centers_data = centers->data;
        }
      }
      if (centers->size[0] != 0) {
        emxInit_real_T(&x, 1);
        nrows = centers->size[0];
        b_k = x->size[0];
        x->size[0] = centers->size[0];
        emxEnsureCapacity_real_T(x, b_k);
        metric_data = x->data;
        emxInit_real_T(&b_x, 1);
        b_k = b_x->size[0];
        b_x->size[0] = centers->size[0];
        emxEnsureCapacity_real_T(b_x, b_k);
        x_data = b_x->data;
        for (k = 0; k < nrows; k++) {
          a = centers_data[k + centers->size[0]];
          if (fabs(a) < 4.503599627370496E+15) {
            if (a >= 0.5) {
              a = floor(a + 0.5);
            } else if (a > -0.5) {
              a *= 0.0;
            } else {
              a = ceil(a - 0.5);
            }
          }
          metric_data[k] = a;
          a = centers_data[k];
          if (fabs(a) < 4.503599627370496E+15) {
            if (a >= 0.5) {
              a = floor(a + 0.5);
            } else if (a > -0.5) {
              a *= 0.0;
            } else {
              a = ceil(a - 0.5);
            }
          }
          x_data[k] = a;
        }
        emxInit_real_T(&y, 1);
        b_k = y->size[0];
        y->size[0] = centers->size[0];
        emxEnsureCapacity_real_T(y, b_k);
        y_data = y->data;
        for (k = 0; k < nrows; k++) {
          y_data[k] =
              Hd[((int)metric_data[k] + 1080 * ((int)x_data[k] - 1)) - 1];
        }
        emxFree_real_T(&b_x);
        emxFree_real_T(&x);
        emxInit_int32_T(&iidx);
        sort(y, iidx);
        iidx_data = iidx->data;
        y_data = y->data;
        nrows = y->size[0];
        b_k = metric->size[0] * metric->size[1];
        metric->size[0] = y->size[0];
        metric->size[1] = 1;
        emxEnsureCapacity_real_T(metric, b_k);
        metric_data = metric->data;
        for (k = 0; k < nrows; k++) {
          metric_data[k] = y_data[k];
        }
        emxFree_real_T(&y);
        emxInit_real_T(&metric, 2);
        nrows = iidx->size[0];
        b_k = metric->size[0] * metric->size[1];
        metric->size[0] = iidx->size[0];
        metric->size[1] = 2;
        emxEnsureCapacity_real_T(metric, b_k);
        metric_data = metric->data;
        for (k = 0; k < 2; k++) {
          for (b_i = 0; b_i < nrows; b_i++) {
            metric_data[b_i + metric->size[0] * k] =
                centers_data[(iidx_data[b_i] + centers->size[0] * k) - 1];
          }
        }
        b_k = centers->size[0] * centers->size[1];
        centers->size[0] = iidx->size[0];
        emxFree_int32_T(&iidx);
        centers->size[1] = 2;
        emxEnsureCapacity_real_T(centers, b_k);
        centers_data = centers->data;
        b_k = metric->size[0] * 2;
        for (k = 0; k < b_k; k++) {
          centers_data[k] = metric_data[k];
        }
        emxFree_real_T(&metric);
      }
    }
    emxFree_struct_T(&s);
  }
}

/*
 * File trailer for chcenters.c
 *
 * [EOF]
 */
