/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: bwconncomp.h
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

#ifndef BWCONNCOMP_H
#define BWCONNCOMP_H

/* Include Files */
#include "rtwtypes.h"
#include "visionlib_types.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
double bwconncomp(const bool varargin_1[2073600], double CC_ImageSize[2],
                  emxArray_real_T *CC_RegionIndices,
                  emxArray_int32_T *CC_RegionLengths,
                  emxArray_cell_wrap_46 *CC_PixelIdxList,
                  double *CC_NumObjects);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for bwconncomp.h
 *
 * [EOF]
 */
