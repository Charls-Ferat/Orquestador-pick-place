/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: findHelper.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "findHelper.h"
#include "rt_nonfinite.h"
#include "visionlib_emxutil.h"
#include "visionlib_types.h"

/* Function Definitions */
/*
 * Arguments    : const bool x_data[]
 *                int x_size
 *                int i_data[]
 * Return Type  : int
 */
int findHelper(const bool x_data[], int x_size, int i_data[])
{
  emxArray_int8_T *i;
  int b_i;
  int i_size;
  int ii;
  signed char *b_i_data;
  bool exitg1;
  i_size = 0;
  ii = 0;
  exitg1 = false;
  while (!exitg1 && (ii <= x_size - 1)) {
    if (x_data[ii]) {
      i_size++;
      i_data[i_size - 1] = ii + 1;
      if (i_size >= x_size) {
        exitg1 = true;
      } else {
        ii++;
      }
    } else {
      ii++;
    }
  }
  emxInit_int8_T(&i);
  ii = i->size[0];
  i->size[0] = x_size;
  emxEnsureCapacity_int8_T(i, ii);
  b_i_data = i->data;
  for (b_i = 0; b_i < x_size; b_i++) {
    b_i_data[b_i] = (signed char)i_data[b_i];
  }
  if ((x_size == 1) && (i_size == 0)) {
    i->size[0] = 0;
  } else {
    ii = i->size[0];
    if (i_size < 1) {
      i->size[0] = 0;
    } else {
      i->size[0] = i_size;
    }
    emxEnsureCapacity_int8_T(i, ii);
    b_i_data = i->data;
  }
  ii = i->size[0];
  i_size = i->size[0];
  for (b_i = 0; b_i < ii; b_i++) {
    i_data[b_i] = b_i_data[b_i];
  }
  emxFree_int8_T(&i);
  return i_size;
}

/*
 * File trailer for findHelper.c
 *
 * [EOF]
 */
