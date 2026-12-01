/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: regionprops.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "regionprops.h"
#include "bwconncomp.h"
#include "rt_nonfinite.h"
#include "sum.h"
#include "visionlib_emxutil.h"
#include "visionlib_types.h"
#include <string.h>

/* Function Declarations */
static void binary_expand_op(double in1[2], int in2,
                             const b_emxArray_struct_T *in3, int in4,
                             double in5);

/* Function Definitions */
/*
 * Arguments    : double in1[2]
 *                int in2
 *                const b_emxArray_struct_T *in3
 *                int in4
 *                double in5
 * Return Type  : void
 */
static void binary_expand_op(double in1[2], int in2,
                             const b_emxArray_struct_T *in3, int in4,
                             double in5)
{
  const b_struct_T *in3_data;
  emxArray_real_T *b_in3;
  double *b_in3_data;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  stride_1_0 = in3_data[in4].PixelList->size[0];
  emxInit_real_T(&b_in3, 1);
  i = in3_data[in4].PixelValues->size[0];
  if (i == 1) {
    loop_ub = stride_1_0;
  } else {
    loop_ub = i;
  }
  stride_0_0 = b_in3->size[0];
  b_in3->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in3, stride_0_0);
  b_in3_data = b_in3->data;
  stride_0_0 = (stride_1_0 != 1);
  stride_1_0 = (i != 1);
  for (i1 = 0; i1 < loop_ub; i1++) {
    b_in3_data[i1] =
        in3_data[in4].PixelList->data[i1 * stride_0_0 +
                                      in3_data[in4].PixelList->size[0] * in2] *
        in3_data[in4].PixelValues->data[i1 * stride_1_0];
  }
  in1[in2] = sum(b_in3) / in5;
  emxFree_real_T(&b_in3);
}

/*
 * Arguments    : const bool varargin_1[2073600]
 *                const double varargin_2[2073600]
 *                emxArray_struct_T *outstats
 * Return Type  : void
 */
void regionprops(const bool varargin_1[2073600],
                 const double varargin_2[2073600], emxArray_struct_T *outstats)
{
  b_emxArray_struct_T *stats;
  b_struct_T statsOneObj;
  b_struct_T *stats_data;
  emxArray_cell_wrap_46 *expl_temp;
  emxArray_int32_T *idxCount;
  emxArray_int32_T *regionLengths;
  emxArray_real_T *CC_RegionIndices;
  struct_T s;
  struct_T *outstats_data;
  double wc[2];
  double sumIntensity;
  double *CC_RegionIndices_data;
  int b_k;
  int b_loop_ub;
  int c_k;
  int c_loop_ub;
  int d_loop_ub;
  int k;
  int loop_ub;
  int *idxCount_data;
  int *regionLengths_data;
  emxInit_real_T(&CC_RegionIndices, 1);
  emxInit_int32_T(&regionLengths);
  emxInit_cell_wrap_46(&expl_temp);
  bwconncomp(varargin_1, wc, CC_RegionIndices, regionLengths, expl_temp,
             &sumIntensity);
  regionLengths_data = regionLengths->data;
  CC_RegionIndices_data = CC_RegionIndices->data;
  emxFree_cell_wrap_46(&expl_temp);
  s.WeightedCentroid[0] = 0.0;
  s.WeightedCentroid[1] = 0.0;
  loop_ub = (int)sumIntensity;
  b_loop_ub = outstats->size[0];
  outstats->size[0] = (int)sumIntensity;
  emxEnsureCapacity_struct_T(outstats, b_loop_ub);
  outstats_data = outstats->data;
  for (k = 0; k < loop_ub; k++) {
    outstats_data[k] = s;
  }
  emxInitStruct_struct_T(&statsOneObj);
  statsOneObj.Area = 0.0;
  statsOneObj.Centroid[0] = 0.0;
  statsOneObj.Centroid[1] = 0.0;
  statsOneObj.BoundingBox[0] = 0.0;
  statsOneObj.BoundingBox[1] = 0.0;
  statsOneObj.BoundingBox[2] = 0.0;
  statsOneObj.BoundingBox[3] = 0.0;
  statsOneObj.MajorAxisLength = 0.0;
  statsOneObj.MinorAxisLength = 0.0;
  statsOneObj.Eccentricity = 0.0;
  statsOneObj.Orientation = 0.0;
  statsOneObj.Image.size[0] = 0;
  statsOneObj.Image.size[1] = 0;
  statsOneObj.FilledImage.size[0] = 0;
  statsOneObj.FilledImage.size[1] = 0;
  statsOneObj.FilledArea = 0.0;
  statsOneObj.EulerNumber = 0.0;
  memset(&statsOneObj.Extrema[0], 0, 16U * sizeof(double));
  statsOneObj.EquivDiameter = 0.0;
  statsOneObj.Extent = 0.0;
  statsOneObj.PixelIdxList->size[0] = 0;
  statsOneObj.PixelList->size[0] = 0;
  statsOneObj.PixelList->size[1] = 2;
  statsOneObj.Perimeter = 0.0;
  statsOneObj.Circularity = 0.0;
  statsOneObj.BoundaryCoordinates.size[0] = 0;
  statsOneObj.BoundaryCoordinates.size[1] = 2;
  statsOneObj.PixelValues->size[0] = 0;
  statsOneObj.MeanIntensity = 0.0;
  statsOneObj.MinIntensity = 0.0;
  statsOneObj.MaxIntensity = 0.0;
  statsOneObj.SubarrayIdx.size[0] = 1;
  statsOneObj.SubarrayIdx.size[1] = 0;
  statsOneObj.WeightedCentroid[0] = 0.0;
  statsOneObj.SubarrayIdxLengths[0] = 0.0;
  statsOneObj.WeightedCentroid[1] = 0.0;
  statsOneObj.SubarrayIdxLengths[1] = 0.0;
  emxInit_struct_T1(&stats);
  b_loop_ub = stats->size[0];
  stats->size[0] = loop_ub;
  emxEnsureCapacity_struct_T1(stats, b_loop_ub);
  stats_data = stats->data;
  for (k = 0; k < loop_ub; k++) {
    emxCopyStruct_struct_T(&stats_data[k], &statsOneObj);
  }
  emxFreeStruct_struct_T(&statsOneObj);
  emxInit_int32_T(&idxCount);
  if (sumIntensity != 0.0) {
    if ((regionLengths->size[0] != 1) && (regionLengths->size[0] != 0) &&
        (regionLengths->size[0] != 1)) {
      b_loop_ub = regionLengths->size[0];
      for (k = 0; k <= b_loop_ub - 2; k++) {
        regionLengths_data[k + 1] += regionLengths_data[k];
      }
    }
    b_loop_ub = idxCount->size[0];
    idxCount->size[0] = regionLengths->size[0] + 1;
    emxEnsureCapacity_int32_T(idxCount, b_loop_ub);
    idxCount_data = idxCount->data;
    idxCount_data[0] = 0;
    b_loop_ub = regionLengths->size[0];
    for (k = 0; k < b_loop_ub; k++) {
      idxCount_data[k + 1] = regionLengths_data[k];
    }
    for (c_k = 0; c_k < loop_ub; c_k++) {
      b_loop_ub = idxCount_data[c_k + 1];
      if (idxCount_data[c_k] + 1 > b_loop_ub) {
        d_loop_ub = 0;
        b_loop_ub = 0;
      } else {
        d_loop_ub = idxCount_data[c_k];
      }
      c_loop_ub = b_loop_ub - d_loop_ub;
      b_loop_ub = stats_data[c_k].PixelIdxList->size[0];
      stats_data[c_k].PixelIdxList->size[0] = c_loop_ub;
      emxEnsureCapacity_real_T(stats_data[c_k].PixelIdxList, b_loop_ub);
      for (k = 0; k < c_loop_ub; k++) {
        stats_data[c_k].PixelIdxList->data[k] =
            CC_RegionIndices_data[d_loop_ub + k];
      }
    }
  }
  for (b_k = 0; b_k < loop_ub; b_k++) {
    c_loop_ub = stats_data[b_k].PixelIdxList->size[0];
    if (c_loop_ub != 0) {
      b_loop_ub = regionLengths->size[0];
      regionLengths->size[0] = c_loop_ub;
      emxEnsureCapacity_int32_T(regionLengths, b_loop_ub);
      regionLengths_data = regionLengths->data;
      for (k = 0; k < c_loop_ub; k++) {
        regionLengths_data[k] = (int)stats_data[b_k].PixelIdxList->data[k] - 1;
      }
      b_loop_ub = idxCount->size[0];
      idxCount->size[0] = c_loop_ub;
      emxEnsureCapacity_int32_T(idxCount, b_loop_ub);
      idxCount_data = idxCount->data;
      for (k = 0; k < c_loop_ub; k++) {
        b_loop_ub = regionLengths_data[k] / 1080;
        idxCount_data[k] = b_loop_ub;
        regionLengths_data[k] -= b_loop_ub * 1080;
      }
      b_loop_ub = stats_data[b_k].PixelList->size[0] *
                  stats_data[b_k].PixelList->size[1];
      stats_data[b_k].PixelList->size[0] = c_loop_ub;
      stats_data[b_k].PixelList->size[1] = 2;
      emxEnsureCapacity_real_T(stats_data[b_k].PixelList, b_loop_ub);
      for (k = 0; k < c_loop_ub; k++) {
        stats_data[b_k].PixelList->data[k] = idxCount_data[k] + 1;
        stats_data[b_k]
            .PixelList->data[k + stats_data[b_k].PixelList->size[0]] =
            regionLengths_data[k] + 1;
      }
    } else {
      stats_data[b_k].PixelList->size[0] = 0;
      stats_data[b_k].PixelList->size[1] = 2;
    }
  }
  for (c_k = 0; c_k < loop_ub; c_k++) {
    c_loop_ub = stats_data[c_k].PixelIdxList->size[0];
    b_loop_ub = stats_data[c_k].PixelValues->size[0];
    stats_data[c_k].PixelValues->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(stats_data[c_k].PixelValues, b_loop_ub);
    d_loop_ub = stats_data[c_k].PixelIdxList->size[0];
    b_loop_ub = regionLengths->size[0];
    regionLengths->size[0] = d_loop_ub;
    emxEnsureCapacity_int32_T(regionLengths, b_loop_ub);
    regionLengths_data = regionLengths->data;
    for (k = 0; k < c_loop_ub; k++) {
      regionLengths_data[k] = (int)stats_data[c_k].PixelIdxList->data[k] - 1;
    }
    b_loop_ub = idxCount->size[0];
    idxCount->size[0] = d_loop_ub;
    emxEnsureCapacity_int32_T(idxCount, b_loop_ub);
    idxCount_data = idxCount->data;
    for (k = 0; k < d_loop_ub; k++) {
      b_loop_ub = regionLengths_data[k] / 1080;
      idxCount_data[k] = b_loop_ub;
      regionLengths_data[k] -= b_loop_ub * 1080;
    }
    for (k = 0; k < d_loop_ub; k++) {
      regionLengths_data[k]++;
      idxCount_data[k]++;
    }
    b_loop_ub = stats_data[c_k].PixelValues->size[0];
    for (k = 0; k < b_loop_ub; k++) {
      stats_data[c_k].PixelValues->data[k] =
          varargin_2[(regionLengths_data[k] + 1080 * (idxCount_data[k] - 1)) -
                     1];
    }
  }
  emxFree_int32_T(&idxCount);
  emxFree_int32_T(&regionLengths);
  for (c_k = 0; c_k < loop_ub; c_k++) {
    sumIntensity = sum(stats_data[c_k].PixelValues);
    for (b_k = 0; b_k < 2; b_k++) {
      c_loop_ub = stats_data[c_k].PixelList->size[0];
      if (c_loop_ub == stats_data[c_k].PixelValues->size[0]) {
        b_loop_ub = CC_RegionIndices->size[0];
        CC_RegionIndices->size[0] = c_loop_ub;
        emxEnsureCapacity_real_T(CC_RegionIndices, b_loop_ub);
        CC_RegionIndices_data = CC_RegionIndices->data;
        for (k = 0; k < c_loop_ub; k++) {
          CC_RegionIndices_data[k] =
              stats_data[c_k]
                  .PixelList
                  ->data[k + stats_data[c_k].PixelList->size[0] * b_k] *
              stats_data[c_k].PixelValues->data[k];
        }
        wc[b_k] = sum(CC_RegionIndices) / sumIntensity;
      } else {
        binary_expand_op(wc, b_k, stats, c_k, sumIntensity);
      }
    }
    stats_data[c_k].WeightedCentroid[0] = wc[0];
    stats_data[c_k].WeightedCentroid[1] = wc[1];
  }
  emxFree_real_T(&CC_RegionIndices);
  b_loop_ub = stats->size[0];
  for (k = 0; k < b_loop_ub; k++) {
    outstats_data[k].WeightedCentroid[0] = stats_data[k].WeightedCentroid[0];
    outstats_data[k].WeightedCentroid[1] = stats_data[k].WeightedCentroid[1];
  }
  emxFree_struct_T1(&stats);
}

/*
 * File trailer for regionprops.c
 *
 * [EOF]
 */
