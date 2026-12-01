/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: sort.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "sort.h"
#include "rt_nonfinite.h"
#include "sortIdx.h"
#include "visionlib_emxutil.h"
#include "visionlib_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : emxArray_real_T *x
 *                emxArray_int32_T *idx
 * Return Type  : void
 */
void sort(emxArray_real_T *x, emxArray_int32_T *idx)
{
  emxArray_int32_T *iwork;
  emxArray_real_T *xwork;
  double *x_data;
  double *xwork_data;
  int b;
  int b_b;
  int b_k;
  int i1;
  int k;
  unsigned int unnamed_idx_0;
  int *idx_data;
  int *iwork_data;
  x_data = x->data;
  unnamed_idx_0 = (unsigned int)x->size[0];
  i1 = idx->size[0];
  idx->size[0] = (int)unnamed_idx_0;
  emxEnsureCapacity_int32_T(idx, i1);
  idx_data = idx->data;
  i1 = (int)unnamed_idx_0;
  for (k = 0; k < i1; k++) {
    idx_data[k] = 0;
  }
  if (x->size[0] != 0) {
    double x4[4];
    int idx4[4];
    int bLen;
    int bLen2;
    int i2;
    int i4;
    int ib;
    int n;
    int nNaNs;
    int quartetOffset;
    int wOffset;
    emxInit_int32_T(&iwork);
    i1 = iwork->size[0];
    iwork->size[0] = (int)unnamed_idx_0;
    emxEnsureCapacity_int32_T(iwork, i1);
    iwork_data = iwork->data;
    i1 = (int)unnamed_idx_0;
    for (k = 0; k < i1; k++) {
      iwork_data[k] = 0;
    }
    emxInit_real_T(&xwork, 1);
    i1 = xwork->size[0];
    xwork->size[0] = (int)unnamed_idx_0;
    emxEnsureCapacity_real_T(xwork, i1);
    xwork_data = xwork->data;
    n = x->size[0];
    x4[0] = 0.0;
    idx4[0] = 0;
    x4[1] = 0.0;
    idx4[1] = 0;
    x4[2] = 0.0;
    idx4[2] = 0;
    x4[3] = 0.0;
    idx4[3] = 0;
    nNaNs = 0;
    ib = 0;
    for (k = 0; k < n; k++) {
      if (rtIsNaN(x_data[k])) {
        i1 = (n - nNaNs) - 1;
        idx_data[i1] = k + 1;
        xwork_data[i1] = x_data[k];
        nNaNs++;
      } else {
        ib++;
        idx4[ib - 1] = k + 1;
        x4[ib - 1] = x_data[k];
        if (ib == 4) {
          double d;
          double d1;
          quartetOffset = k - nNaNs;
          if (x4[0] >= x4[1]) {
            i1 = 1;
            i2 = 2;
          } else {
            i1 = 2;
            i2 = 1;
          }
          if (x4[2] >= x4[3]) {
            ib = 3;
            i4 = 4;
          } else {
            ib = 4;
            i4 = 3;
          }
          d = x4[i1 - 1];
          d1 = x4[ib - 1];
          if (d >= d1) {
            if (x4[i2 - 1] >= d1) {
              bLen = i1;
              bLen2 = i2;
              i1 = ib;
              i2 = i4;
            } else if (x4[i2 - 1] >= x4[i4 - 1]) {
              bLen = i1;
              bLen2 = ib;
              i1 = i2;
              i2 = i4;
            } else {
              bLen = i1;
              bLen2 = ib;
              i1 = i4;
            }
          } else if (d >= x4[i4 - 1]) {
            if (x4[i2 - 1] >= x4[i4 - 1]) {
              bLen = ib;
              bLen2 = i1;
              i1 = i2;
              i2 = i4;
            } else {
              bLen = ib;
              bLen2 = i1;
              i1 = i4;
            }
          } else {
            bLen = ib;
            bLen2 = i4;
          }
          idx_data[quartetOffset - 3] = idx4[bLen - 1];
          idx_data[quartetOffset - 2] = idx4[bLen2 - 1];
          idx_data[quartetOffset - 1] = idx4[i1 - 1];
          idx_data[quartetOffset] = idx4[i2 - 1];
          x_data[quartetOffset - 3] = x4[bLen - 1];
          x_data[quartetOffset - 2] = x4[bLen2 - 1];
          x_data[quartetOffset - 1] = x4[i1 - 1];
          x_data[quartetOffset] = x4[i2 - 1];
          ib = 0;
        }
      }
    }
    wOffset = x->size[0] - nNaNs;
    if (ib > 0) {
      signed char perm[4];
      perm[1] = 0;
      perm[2] = 0;
      perm[3] = 0;
      if (ib == 1) {
        perm[0] = 1;
      } else if (ib == 2) {
        if (x4[0] >= x4[1]) {
          perm[0] = 1;
          perm[1] = 2;
        } else {
          perm[0] = 2;
          perm[1] = 1;
        }
      } else if (x4[0] >= x4[1]) {
        if (x4[1] >= x4[2]) {
          perm[0] = 1;
          perm[1] = 2;
          perm[2] = 3;
        } else if (x4[0] >= x4[2]) {
          perm[0] = 1;
          perm[1] = 3;
          perm[2] = 2;
        } else {
          perm[0] = 3;
          perm[1] = 1;
          perm[2] = 2;
        }
      } else if (x4[0] >= x4[2]) {
        perm[0] = 2;
        perm[1] = 1;
        perm[2] = 3;
      } else if (x4[1] >= x4[2]) {
        perm[0] = 2;
        perm[1] = 3;
        perm[2] = 1;
      } else {
        perm[0] = 3;
        perm[1] = 2;
        perm[2] = 1;
      }
      i1 = (unsigned char)ib;
      for (k = 0; k < i1; k++) {
        quartetOffset = (wOffset - ib) + k;
        i2 = perm[k];
        idx_data[quartetOffset] = idx4[i2 - 1];
        x_data[quartetOffset] = x4[i2 - 1];
      }
    }
    i1 = nNaNs >> 1;
    for (k = 0; k < i1; k++) {
      quartetOffset = wOffset + k;
      i2 = idx_data[quartetOffset];
      ib = (n - k) - 1;
      idx_data[quartetOffset] = idx_data[ib];
      idx_data[ib] = i2;
      x_data[quartetOffset] = xwork_data[ib];
      x_data[ib] = xwork_data[quartetOffset];
    }
    if (((unsigned int)nNaNs & 1U) != 0U) {
      i1 += wOffset;
      x_data[i1] = xwork_data[i1];
    }
    i1 = 2;
    if (wOffset > 1) {
      if (x->size[0] >= 256) {
        int nBlocks;
        nBlocks = wOffset >> 8;
        if (nBlocks > 0) {
          for (b = 0; b < nBlocks; b++) {
            double b_xwork[256];
            int b_iwork[256];
            i4 = (b << 8) - 1;
            for (b_b = 0; b_b < 6; b_b++) {
              bLen = 1 << (b_b + 2);
              bLen2 = bLen << 1;
              n = 256 >> (b_b + 3);
              for (b_k = 0; b_k < n; b_k++) {
                i1 = (i4 + b_k * bLen2) + 1;
                for (k = 0; k < bLen2; k++) {
                  ib = i1 + k;
                  b_iwork[k] = idx_data[ib];
                  b_xwork[k] = x_data[ib];
                }
                i2 = 0;
                quartetOffset = bLen;
                ib = i1 - 1;
                int exitg1;
                do {
                  exitg1 = 0;
                  ib++;
                  if (b_xwork[i2] >= b_xwork[quartetOffset]) {
                    idx_data[ib] = b_iwork[i2];
                    x_data[ib] = b_xwork[i2];
                    if (i2 + 1 < bLen) {
                      i2++;
                    } else {
                      exitg1 = 1;
                    }
                  } else {
                    idx_data[ib] = b_iwork[quartetOffset];
                    x_data[ib] = b_xwork[quartetOffset];
                    if (quartetOffset + 1 < bLen2) {
                      quartetOffset++;
                    } else {
                      ib -= i2;
                      for (k = i2 + 1; k <= bLen; k++) {
                        quartetOffset = ib + k;
                        idx_data[quartetOffset] = b_iwork[k - 1];
                        x_data[quartetOffset] = b_xwork[k - 1];
                      }
                      exitg1 = 1;
                    }
                  }
                } while (exitg1 == 0);
              }
            }
          }
          i1 = nBlocks << 8;
          quartetOffset = wOffset - i1;
          if (quartetOffset > 0) {
            merge_block(idx, x, i1, quartetOffset, 2, iwork, xwork);
          }
          i1 = 8;
        }
      }
      merge_block(idx, x, 0, wOffset, i1, iwork, xwork);
      xwork_data = xwork->data;
      iwork_data = iwork->data;
      x_data = x->data;
      idx_data = idx->data;
    }
    if ((nNaNs > 0) && (wOffset > 0)) {
      for (k = 0; k < nNaNs; k++) {
        i1 = wOffset + k;
        xwork_data[k] = x_data[i1];
        iwork_data[k] = idx_data[i1];
      }
      for (k = wOffset; k >= 1; k--) {
        i1 = (nNaNs + k) - 1;
        x_data[i1] = x_data[k - 1];
        idx_data[i1] = idx_data[k - 1];
      }
      for (k = 0; k < nNaNs; k++) {
        x_data[k] = xwork_data[k];
        idx_data[k] = iwork_data[k];
      }
    }
    emxFree_real_T(&xwork);
    emxFree_int32_T(&iwork);
  }
}

/*
 * File trailer for sort.c
 *
 * [EOF]
 */
