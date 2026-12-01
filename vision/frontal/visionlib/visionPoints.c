/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: visionPoints.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "visionPoints.h"
#include "all.h"
#include "findHelper.h"
#include "hypot.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
/*
 * VISIONPOINTS C entry point: centers of the fixed workspace ArUco tags.
 *
 *  INPUTS  (same marker format as visionProcess; no image needed)
 *    ids     double [64 x 1]
 *    corners double [4 x 2 x 64]   1-based pixel coords, TL,TR,BR,BL
 *    count   double scalar
 *
 *  OUTPUTS
 *    pointsXY    6x2 double   centers, pixels, origin bottom-left
 *    pointsValid 6x1 logical
 *  Rows follow pointIDs = [85 86 87 89 90 91]; frame assumed 1920x1080.
 *
 * Arguments    : const double ids[64]
 *                const double corners[512]
 *                double count
 *                double pointsXY[12]
 *                bool pointsValid[6]
 * Return Type  : void
 */
void visionPoints(const double ids[64], const double corners[512], double count,
                  double pointsXY[12], bool pointsValid[6])
{
  static const signed char pointIDs[6] = {85, 86, 87, 89, 90, 91};
  int matches_data[64];
  int i;
  int k;
  int n;
  n = (int)fmin(fmax(floor(count), 0.0), 64.0);
  /*  Localiza los centros de los ArUco fijos del área de trabajo. */
  /*  Cada fila corresponde al mismo ID en pointIDs. */
  /*  Los centros salen en pixeles con origen abajo a la izquierda. */
  for (i = 0; i < 12; i++) {
    pointsXY[i] = rtNaN;
  }
  for (k = 0; k < 6; k++) {
    int matches_size;
    bool ids_data[64];
    pointsValid[k] = false;
    /*  id define la fila, aunque MATLAB encuentre los tags en otro orden */
    for (i = 0; i < n; i++) {
      ids_data[i] = (ids[i] == pointIDs[k]);
    }
    matches_size = findHelper(ids_data, n, matches_data);
    if (matches_size == 1) {
      double denominator;
      double first_idx_0;
      double first_idx_0_tmp;
      double first_idx_1;
      double first_idx_1_tmp;
      double scale;
      double second_idx_0;
      double second_idx_0_tmp;
      double second_idx_1;
      double second_idx_1_tmp;
      /*  El centro del tag es donde se cruzan sus dos diagonales */
      /*  Esto funciona aunque el cuadrado se vea inclinado por perspectiva */
      matches_size = (matches_data[0] - 1) << 3;
      first_idx_0_tmp = corners[matches_size];
      first_idx_0 = corners[matches_size + 2] - first_idx_0_tmp;
      second_idx_0_tmp = corners[matches_size + 1];
      second_idx_0 = corners[matches_size + 3] - second_idx_0_tmp;
      first_idx_1_tmp = corners[matches_size + 4];
      first_idx_1 = corners[matches_size + 6] - first_idx_1_tmp;
      second_idx_1_tmp = corners[matches_size + 5];
      second_idx_1 = corners[matches_size + 7] - second_idx_1_tmp;
      denominator = first_idx_0 * second_idx_1 - second_idx_0 * first_idx_1;
      scale = b_hypot(first_idx_0, first_idx_1) *
              b_hypot(second_idx_0, second_idx_1);
      /*  Evita dividir entre cero si las diagonales son casi paralelas. */
      if (!(scale == 0.0) && !(fabs(denominator) <= 1.0E-10 * scale)) {
        bool bv[2];
        /*  How far along the first diagonal is the intersection? */
        second_idx_0 = ((second_idx_0_tmp - first_idx_0_tmp) * second_idx_1 -
                        second_idx_0 * (second_idx_1_tmp - first_idx_1_tmp)) /
                       denominator;
        second_idx_0_tmp = first_idx_0_tmp + second_idx_0 * first_idx_0;
        first_idx_0 = second_idx_0_tmp;
        bv[0] = (!rtIsInf(second_idx_0_tmp) && !rtIsNaN(second_idx_0_tmp));
        second_idx_0_tmp = first_idx_1_tmp + second_idx_0 * first_idx_1;
        bv[1] = (!rtIsInf(second_idx_0_tmp) && !rtIsNaN(second_idx_0_tmp));
        if (b_all(bv) && !(first_idx_0 < 1.0) && !(first_idx_0 > 1920.0) &&
            !(second_idx_0_tmp < 1.0) && !(second_idx_0_tmp > 1080.0)) {
          pointsXY[k] = first_idx_0 - 1.0;
          pointsXY[k + 6] = 1080.0 - second_idx_0_tmp;
          pointsValid[k] = true;
        }
      }
    }
  }
}

/*
 * File trailer for visionPoints.c
 *
 * [EOF]
 */
