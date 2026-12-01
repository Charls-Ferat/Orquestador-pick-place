/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: estereoGMP.h
 *
 * MATLAB Coder version            : 26.2
 * C/C++ source code generated on  : 30-Nov-2026 14:00:43
 */

#ifndef ESTEREOGMP_H
#define ESTEREOGMP_H

/* Include Files */
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
extern void estereoGMP(const unsigned char rgbIzq[5760000],
                       const unsigned char rgbDer[5760000], char tipos[16],
                       double *nPiezas, double cajasIzq[64],
                       double cajasDer[64], double orden[16], double diag[14],
                       double medidas[32], double perfIzq[400],
                       double perfDer[400]);

extern void estereoGMP_initialize(void);

extern void estereoGMP_terminate(void);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for estereoGMP.h
 *
 * [EOF]
 */
