/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: NeighborhoodProcessor.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "NeighborhoodProcessor.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : int loffsets[9]
 *                int linds[9]
 *                int soffsets[18]
 *                int interiorStart[2]
 *                int interiorEnd[2]
 * Return Type  : void
 */
void c_NeighborhoodProcessor_compute(int loffsets[9], int linds[9],
                                     int soffsets[18], int interiorStart[2],
                                     int interiorEnd[2])
{
  int a[18];
  int indx;
  int pind;
  interiorStart[0] = 2;
  interiorEnd[0] = 1079;
  interiorStart[1] = 2;
  interiorEnd[1] = 1919;
  indx = 0;
  for (pind = 0; pind < 9; pind++) {
    int b_subs_idx_1_tmp;
    int subs_idx_1_tmp;
    subs_idx_1_tmp = (int)fmod(((double)pind + 1.0) - 1.0, 3.0);
    b_subs_idx_1_tmp =
        (int)(((double)((pind - subs_idx_1_tmp) - 1) + 1.0) / 3.0);
    soffsets[indx] = subs_idx_1_tmp + 1;
    soffsets[indx + 9] = b_subs_idx_1_tmp + 1;
    linds[indx] = (subs_idx_1_tmp + b_subs_idx_1_tmp * 3) + 1;
    loffsets[indx] = (subs_idx_1_tmp + b_subs_idx_1_tmp * 1080) + 1;
    indx++;
  }
  for (pind = 0; pind < 9; pind++) {
    loffsets[pind] -= 1082;
  }
  memcpy(&a[0], &soffsets[0], 18U * sizeof(int));
  for (pind = 0; pind < 9; pind++) {
    soffsets[pind] = a[pind] - 2;
    soffsets[pind + 9] = a[pind + 9] - 2;
  }
}

/*
 * File trailer for NeighborhoodProcessor.c
 *
 * [EOF]
 */
