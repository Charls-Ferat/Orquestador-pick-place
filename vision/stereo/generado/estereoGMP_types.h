/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: estereoGMP_types.h
 *
 * MATLAB Coder version            : 26.2
 * C/C++ source code generated on  : 30-Nov-2026 14:00:43
 */

#ifndef ESTEREOGMP_TYPES_H
#define ESTEREOGMP_TYPES_H

/* Include Files */
#include "rtwtypes.h"

/* Type Definitions */
#ifndef est_struct_est_emxArray_int32_T
#define est_struct_est_emxArray_int32_T
struct est_emxArray_int32_T {
  int *data;
  int *size;
  int allocatedSize;
  int numDimensions;
  bool canFreeData;
};
#endif /* est_struct_est_emxArray_int32_T */
#ifndef est_typedef_est_emxArray_int32_
#define est_typedef_est_emxArray_int32_
typedef struct est_emxArray_int32_T est_emxArray_int32_T;
#endif /* est_typedef_est_emxArray_int32_ */

#ifndef est_struct_est_emxArray_real_T
#define est_struct_est_emxArray_real_T
struct est_emxArray_real_T {
  double *data;
  int *size;
  int allocatedSize;
  int numDimensions;
  bool canFreeData;
};
#endif /* est_struct_est_emxArray_real_T */
#ifndef est_typedef_est_emxArray_real_T
#define est_typedef_est_emxArray_real_T
typedef struct est_emxArray_real_T est_emxArray_real_T;
#endif /* est_typedef_est_emxArray_real_T */

#ifndef est_struct_est_emxArray_boolean
#define est_struct_est_emxArray_boolean
struct est_emxArray_boolean_T {
  bool *data;
  int *size;
  int allocatedSize;
  int numDimensions;
  bool canFreeData;
};
#endif /* est_struct_est_emxArray_boolean */
#ifndef est_typedef_est_emxArray_boolea
#define est_typedef_est_emxArray_boolea
typedef struct est_emxArray_boolean_T est_emxArray_boolean_T;
#endif /* est_typedef_est_emxArray_boolea */

#endif
/*
 * File trailer for estereoGMP_types.h
 *
 * [EOF]
 */
