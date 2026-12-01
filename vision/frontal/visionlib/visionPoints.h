/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: visionPoints.h
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

#ifndef VISIONPOINTS_H
#define VISIONPOINTS_H

/* Include Files */
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
extern void visionPoints(const double ids[64], const double corners[512],
                         double count, double pointsXY[12],
                         bool pointsValid[6]);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for visionPoints.h
 *
 * [EOF]
 */
