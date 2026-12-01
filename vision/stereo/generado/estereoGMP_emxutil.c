/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: estereoGMP_emxutil.c
 *
 * MATLAB Coder version            : 26.2
 * C/C++ source code generated on  : 30-Nov-2026 14:00:43
 */

/* Include Files */
#include "estereoGMP_emxutil.h"
#include "estereoGMP_types.h"
#include "rt_nonfinite.h"
#include <stdlib.h>
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : est_emxArray_boolean_T *emxArray
 *                int oldNumel
 * Return Type  : void
 */
void est_emxEnsureCapacity_boolean_T(est_emxArray_boolean_T *emxArray,
                                     int oldNumel)
{
  int i;
  int newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }
  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }
  if (newNumel > emxArray->allocatedSize) {
    int newCapacity;
    newCapacity = emxArray->allocatedSize;
    if (newCapacity < 16) {
      newCapacity = 16;
    }
    while (newCapacity < newNumel) {
      if (newCapacity > 1073741823) {
        newCapacity = MAX_int32_T;
      } else {
        newCapacity *= 2;
      }
    }
    newData = malloc((unsigned int)newCapacity * sizeof(bool));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(bool) * (unsigned int)oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }
    emxArray->data = (bool *)newData;
    emxArray->allocatedSize = newCapacity;
    emxArray->canFreeData = true;
  }
}

/*
 * Arguments    : est_emxArray_int32_T *emxArray
 *                int oldNumel
 * Return Type  : void
 */
void est_emxEnsureCapacity_int32_T(est_emxArray_int32_T *emxArray, int oldNumel)
{
  int i;
  int newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }
  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }
  if (newNumel > emxArray->allocatedSize) {
    int newCapacity;
    newCapacity = emxArray->allocatedSize;
    if (newCapacity < 16) {
      newCapacity = 16;
    }
    while (newCapacity < newNumel) {
      if (newCapacity > 1073741823) {
        newCapacity = MAX_int32_T;
      } else {
        newCapacity *= 2;
      }
    }
    newData = malloc((unsigned int)newCapacity * sizeof(int));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(int) * (unsigned int)oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }
    emxArray->data = (int *)newData;
    emxArray->allocatedSize = newCapacity;
    emxArray->canFreeData = true;
  }
}

/*
 * Arguments    : est_emxArray_real_T *emxArray
 *                int oldNumel
 * Return Type  : void
 */
void est_emxEnsureCapacity_real_T(est_emxArray_real_T *emxArray, int oldNumel)
{
  int i;
  int newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }
  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }
  if (newNumel > emxArray->allocatedSize) {
    int newCapacity;
    newCapacity = emxArray->allocatedSize;
    if (newCapacity < 16) {
      newCapacity = 16;
    }
    while (newCapacity < newNumel) {
      if (newCapacity > 1073741823) {
        newCapacity = MAX_int32_T;
      } else {
        newCapacity *= 2;
      }
    }
    newData = malloc((unsigned int)newCapacity * sizeof(double));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(double) * (unsigned int)oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }
    emxArray->data = (double *)newData;
    emxArray->allocatedSize = newCapacity;
    emxArray->canFreeData = true;
  }
}

/*
 * Arguments    : est_emxArray_boolean_T **pEmxArray
 * Return Type  : void
 */
void est_emxFree_boolean_T(est_emxArray_boolean_T **pEmxArray)
{
  if (*pEmxArray != (est_emxArray_boolean_T *)NULL) {
    if (((*pEmxArray)->data != (bool *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }
    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (est_emxArray_boolean_T *)NULL;
  }
}

/*
 * Arguments    : est_emxArray_int32_T **pEmxArray
 * Return Type  : void
 */
void est_emxFree_int32_T(est_emxArray_int32_T **pEmxArray)
{
  if (*pEmxArray != (est_emxArray_int32_T *)NULL) {
    if (((*pEmxArray)->data != (int *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }
    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (est_emxArray_int32_T *)NULL;
  }
}

/*
 * Arguments    : est_emxArray_real_T **pEmxArray
 * Return Type  : void
 */
void est_emxFree_real_T(est_emxArray_real_T **pEmxArray)
{
  if (*pEmxArray != (est_emxArray_real_T *)NULL) {
    if (((*pEmxArray)->data != (double *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }
    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (est_emxArray_real_T *)NULL;
  }
}

/*
 * Arguments    : est_emxArray_boolean_T **pEmxArray
 *                int numDimensions
 * Return Type  : void
 */
void est_emxInit_boolean_T(est_emxArray_boolean_T **pEmxArray,
                           int numDimensions)
{
  est_emxArray_boolean_T *emxArray;
  int i;
  *pEmxArray = (est_emxArray_boolean_T *)malloc(sizeof(est_emxArray_boolean_T));
  emxArray = *pEmxArray;
  emxArray->data = (bool *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int *)malloc(sizeof(int) * (unsigned int)numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

/*
 * Arguments    : est_emxArray_int32_T **pEmxArray
 * Return Type  : void
 */
void est_emxInit_int32_T(est_emxArray_int32_T **pEmxArray)
{
  est_emxArray_int32_T *emxArray;
  *pEmxArray = (est_emxArray_int32_T *)malloc(sizeof(est_emxArray_int32_T));
  emxArray = *pEmxArray;
  emxArray->data = (int *)NULL;
  emxArray->numDimensions = 1;
  emxArray->size = (int *)malloc(sizeof(int));
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  emxArray->size[0] = 0;
}

/*
 * Arguments    : est_emxArray_real_T **pEmxArray
 *                int numDimensions
 * Return Type  : void
 */
void est_emxInit_real_T(est_emxArray_real_T **pEmxArray, int numDimensions)
{
  est_emxArray_real_T *emxArray;
  int i;
  *pEmxArray = (est_emxArray_real_T *)malloc(sizeof(est_emxArray_real_T));
  emxArray = *pEmxArray;
  emxArray->data = (double *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int *)malloc(sizeof(int) * (unsigned int)numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

/*
 * File trailer for estereoGMP_emxutil.c
 *
 * [EOF]
 */
