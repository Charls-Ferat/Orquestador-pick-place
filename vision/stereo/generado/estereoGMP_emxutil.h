/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: estereoGMP_emxutil.h
 *
 * MATLAB Coder version            : 26.2
 * C/C++ source code generated on  : 30-Nov-2026 14:00:43
 */

#ifndef ESTEREOGMP_EMXUTIL_H
#define ESTEREOGMP_EMXUTIL_H

/* Include Files */
#include "estereoGMP_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
extern void est_emxEnsureCapacity_boolean_T(est_emxArray_boolean_T *emxArray,
                                            int oldNumel);

extern void est_emxEnsureCapacity_int32_T(est_emxArray_int32_T *emxArray,
                                          int oldNumel);

extern void est_emxEnsureCapacity_real_T(est_emxArray_real_T *emxArray,
                                         int oldNumel);

extern void est_emxFree_boolean_T(est_emxArray_boolean_T **pEmxArray);

extern void est_emxFree_int32_T(est_emxArray_int32_T **pEmxArray);

extern void est_emxFree_real_T(est_emxArray_real_T **pEmxArray);

extern void est_emxInit_boolean_T(est_emxArray_boolean_T **pEmxArray,
                                  int numDimensions);

extern void est_emxInit_int32_T(est_emxArray_int32_T **pEmxArray);

extern void est_emxInit_real_T(est_emxArray_real_T **pEmxArray,
                               int numDimensions);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for estereoGMP_emxutil.h
 *
 * [EOF]
 */
