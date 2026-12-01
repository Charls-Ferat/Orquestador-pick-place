/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: medfilt21.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "medfilt21.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : double vec[25]
 * Return Type  : double
 */
double median25(double vec[25])
{
  double out;
  if (vec[0] > vec[1]) {
    out = vec[0];
    vec[0] = vec[1];
    vec[1] = out;
  }
  if (vec[3] > vec[4]) {
    out = vec[3];
    vec[3] = vec[4];
    vec[4] = out;
  }
  if (vec[2] > vec[4]) {
    out = vec[2];
    vec[2] = vec[4];
    vec[4] = out;
  }
  if (vec[2] > vec[3]) {
    out = vec[2];
    vec[2] = vec[3];
    vec[3] = out;
  }
  if (vec[6] > vec[7]) {
    out = vec[6];
    vec[6] = vec[7];
    vec[7] = out;
  }
  if (vec[5] > vec[7]) {
    out = vec[5];
    vec[5] = vec[7];
    vec[7] = out;
  }
  if (vec[5] > vec[6]) {
    out = vec[5];
    vec[5] = vec[6];
    vec[6] = out;
  }
  if (vec[9] > vec[10]) {
    out = vec[9];
    vec[9] = vec[10];
    vec[10] = out;
  }
  if (vec[8] > vec[10]) {
    out = vec[8];
    vec[8] = vec[10];
    vec[10] = out;
  }
  if (vec[8] > vec[9]) {
    out = vec[8];
    vec[8] = vec[9];
    vec[9] = out;
  }
  if (vec[12] > vec[13]) {
    out = vec[12];
    vec[12] = vec[13];
    vec[13] = out;
  }
  if (vec[11] > vec[13]) {
    out = vec[11];
    vec[11] = vec[13];
    vec[13] = out;
  }
  if (vec[11] > vec[12]) {
    out = vec[11];
    vec[11] = vec[12];
    vec[12] = out;
  }
  if (vec[15] > vec[16]) {
    out = vec[15];
    vec[15] = vec[16];
    vec[16] = out;
  }
  if (vec[14] > vec[16]) {
    out = vec[14];
    vec[14] = vec[16];
    vec[16] = out;
  }
  if (vec[14] > vec[15]) {
    out = vec[14];
    vec[14] = vec[15];
    vec[15] = out;
  }
  if (vec[18] > vec[19]) {
    out = vec[18];
    vec[18] = vec[19];
    vec[19] = out;
  }
  if (vec[17] > vec[19]) {
    out = vec[17];
    vec[17] = vec[19];
    vec[19] = out;
  }
  if (vec[17] > vec[18]) {
    out = vec[17];
    vec[17] = vec[18];
    vec[18] = out;
  }
  if (vec[21] > vec[22]) {
    out = vec[21];
    vec[21] = vec[22];
    vec[22] = out;
  }
  if (vec[20] > vec[22]) {
    out = vec[20];
    vec[20] = vec[22];
    vec[22] = out;
  }
  if (vec[20] > vec[21]) {
    out = vec[20];
    vec[20] = vec[21];
    vec[21] = out;
  }
  if (vec[23] > vec[24]) {
    out = vec[23];
    vec[23] = vec[24];
    vec[24] = out;
  }
  if (vec[2] > vec[5]) {
    out = vec[2];
    vec[2] = vec[5];
    vec[5] = out;
  }
  if (vec[3] > vec[6]) {
    out = vec[3];
    vec[3] = vec[6];
    vec[6] = out;
  }
  if (vec[0] > vec[6]) {
    out = vec[0];
    vec[0] = vec[6];
    vec[6] = out;
  }
  if (vec[0] > vec[3]) {
    out = vec[0];
    vec[0] = vec[3];
    vec[3] = out;
  }
  if (vec[4] > vec[7]) {
    out = vec[4];
    vec[4] = vec[7];
    vec[7] = out;
  }
  if (vec[1] > vec[7]) {
    out = vec[1];
    vec[1] = vec[7];
    vec[7] = out;
  }
  if (vec[1] > vec[4]) {
    out = vec[1];
    vec[1] = vec[4];
    vec[4] = out;
  }
  if (vec[11] > vec[14]) {
    out = vec[11];
    vec[11] = vec[14];
    vec[14] = out;
  }
  if (vec[8] > vec[14]) {
    out = vec[8];
    vec[8] = vec[14];
    vec[14] = out;
  }
  if (vec[8] > vec[11]) {
    out = vec[8];
    vec[8] = vec[11];
    vec[11] = out;
  }
  if (vec[12] > vec[15]) {
    out = vec[12];
    vec[12] = vec[15];
    vec[15] = out;
  }
  if (vec[9] > vec[15]) {
    out = vec[9];
    vec[9] = vec[15];
    vec[15] = out;
  }
  if (vec[9] > vec[12]) {
    out = vec[9];
    vec[9] = vec[12];
    vec[12] = out;
  }
  if (vec[13] > vec[16]) {
    out = vec[13];
    vec[13] = vec[16];
    vec[16] = out;
  }
  if (vec[10] > vec[16]) {
    out = vec[10];
    vec[10] = vec[16];
    vec[16] = out;
  }
  if (vec[10] > vec[13]) {
    out = vec[10];
    vec[10] = vec[13];
    vec[13] = out;
  }
  if (vec[20] > vec[23]) {
    out = vec[20];
    vec[20] = vec[23];
    vec[23] = out;
  }
  if (vec[17] > vec[23]) {
    out = vec[17];
    vec[17] = vec[23];
    vec[23] = out;
  }
  if (vec[17] > vec[20]) {
    out = vec[17];
    vec[17] = vec[20];
    vec[20] = out;
  }
  if (vec[21] > vec[24]) {
    out = vec[21];
    vec[21] = vec[24];
    vec[24] = out;
  }
  if (vec[18] > vec[24]) {
    out = vec[18];
    vec[18] = vec[24];
    vec[24] = out;
  }
  if (vec[18] > vec[21]) {
    out = vec[18];
    vec[18] = vec[21];
    vec[21] = out;
  }
  if (vec[19] > vec[22]) {
    out = vec[19];
    vec[19] = vec[22];
    vec[22] = out;
  }
  if (vec[8] > vec[17]) {
    vec[17] = vec[8];
  }
  if (vec[9] > vec[18]) {
    out = vec[9];
    vec[9] = vec[18];
    vec[18] = out;
  }
  if (vec[0] > vec[18]) {
    out = vec[0];
    vec[0] = vec[18];
    vec[18] = out;
  }
  if (vec[0] > vec[9]) {
    vec[9] = vec[0];
  }
  if (vec[10] > vec[19]) {
    out = vec[10];
    vec[10] = vec[19];
    vec[19] = out;
  }
  if (vec[1] > vec[19]) {
    out = vec[1];
    vec[1] = vec[19];
    vec[19] = out;
  }
  if (vec[1] > vec[10]) {
    out = vec[1];
    vec[1] = vec[10];
    vec[10] = out;
  }
  if (vec[11] > vec[20]) {
    out = vec[11];
    vec[11] = vec[20];
    vec[20] = out;
  }
  if (vec[2] > vec[20]) {
    out = vec[2];
    vec[2] = vec[20];
    vec[20] = out;
  }
  if (vec[2] > vec[11]) {
    vec[11] = vec[2];
  }
  if (vec[12] > vec[21]) {
    out = vec[12];
    vec[12] = vec[21];
    vec[21] = out;
  }
  if (vec[3] > vec[21]) {
    out = vec[3];
    vec[3] = vec[21];
    vec[21] = out;
  }
  if (vec[3] > vec[12]) {
    out = vec[3];
    vec[3] = vec[12];
    vec[12] = out;
  }
  if (vec[13] > vec[22]) {
    out = vec[13];
    vec[13] = vec[22];
    vec[22] = out;
  }
  if (vec[4] > vec[22]) {
    vec[4] = vec[22];
  }
  if (vec[4] > vec[13]) {
    out = vec[4];
    vec[4] = vec[13];
    vec[13] = out;
  }
  if (vec[14] > vec[23]) {
    out = vec[14];
    vec[14] = vec[23];
    vec[23] = out;
  }
  if (vec[5] > vec[23]) {
    out = vec[5];
    vec[5] = vec[23];
    vec[23] = out;
  }
  if (vec[5] > vec[14]) {
    out = vec[5];
    vec[5] = vec[14];
    vec[14] = out;
  }
  if (vec[15] > vec[24]) {
    out = vec[15];
    vec[15] = vec[24];
    vec[24] = out;
  }
  if (vec[6] > vec[24]) {
    vec[6] = vec[24];
  }
  if (vec[6] > vec[15]) {
    out = vec[6];
    vec[6] = vec[15];
    vec[15] = out;
  }
  if (vec[7] > vec[16]) {
    vec[7] = vec[16];
  }
  if (vec[7] > vec[19]) {
    vec[7] = vec[19];
  }
  if (vec[13] > vec[21]) {
    vec[13] = vec[21];
  }
  if (vec[15] > vec[23]) {
    vec[15] = vec[23];
  }
  if (vec[7] > vec[13]) {
    vec[7] = vec[13];
  }
  if (vec[7] > vec[15]) {
    vec[7] = vec[15];
  }
  if (vec[1] > vec[9]) {
    vec[9] = vec[1];
  }
  if (vec[3] > vec[11]) {
    vec[11] = vec[3];
  }
  if (vec[5] > vec[17]) {
    vec[17] = vec[5];
  }
  if (vec[11] > vec[17]) {
    vec[17] = vec[11];
  }
  if (vec[9] > vec[17]) {
    vec[17] = vec[9];
  }
  if (vec[4] > vec[10]) {
    out = vec[4];
    vec[4] = vec[10];
    vec[10] = out;
  }
  if (vec[6] > vec[12]) {
    out = vec[6];
    vec[6] = vec[12];
    vec[12] = out;
  }
  if (vec[7] > vec[14]) {
    out = vec[7];
    vec[7] = vec[14];
    vec[14] = out;
  }
  if (vec[4] > vec[6]) {
    out = vec[4];
    vec[4] = vec[6];
    vec[6] = out;
  }
  if (vec[4] > vec[7]) {
    vec[7] = vec[4];
  }
  if (vec[12] > vec[14]) {
    out = vec[12];
    vec[12] = vec[14];
    vec[14] = out;
  }
  if (vec[10] > vec[14]) {
    vec[10] = vec[14];
  }
  if (vec[6] > vec[7]) {
    out = vec[6];
    vec[6] = vec[7];
    vec[7] = out;
  }
  if (vec[10] > vec[12]) {
    out = vec[10];
    vec[10] = vec[12];
    vec[12] = out;
  }
  if (vec[6] > vec[10]) {
    out = vec[6];
    vec[6] = vec[10];
    vec[10] = out;
  }
  if (vec[6] > vec[17]) {
    vec[17] = vec[6];
  }
  if (vec[12] > vec[17]) {
    out = vec[12];
    vec[12] = vec[17];
    vec[17] = out;
  }
  if (vec[7] > vec[17]) {
    vec[7] = vec[17];
  }
  if (vec[7] > vec[10]) {
    out = vec[7];
    vec[7] = vec[10];
    vec[10] = out;
  }
  if (vec[12] > vec[18]) {
    out = vec[12];
    vec[12] = vec[18];
    vec[18] = out;
  }
  if (vec[7] > vec[12]) {
    vec[12] = vec[7];
  }
  if (vec[10] > vec[18]) {
    vec[10] = vec[18];
  }
  if (vec[12] > vec[20]) {
    out = vec[12];
    vec[12] = vec[20];
    vec[20] = out;
  }
  if (vec[10] > vec[20]) {
    vec[10] = vec[20];
  }
  if (vec[10] > vec[12]) {
    vec[12] = vec[10];
  }
  return vec[12];
}

/*
 * File trailer for medfilt21.c
 *
 * [EOF]
 */
