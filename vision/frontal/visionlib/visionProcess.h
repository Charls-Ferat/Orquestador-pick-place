/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: visionProcess.h
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

#ifndef VISIONPROCESS_H
#define VISIONPROCESS_H

/* Include Files */
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
extern void visionProcess(const unsigned char buf[6220800],
                          const double ids[64], const double corners[512],
                          double count, double baseXY[6], double headingDeg[3],
                          bool baseValid[3], double tokenXY[2], bool seated[3]);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for visionProcess.h
 *
 * [EOF]
 */
