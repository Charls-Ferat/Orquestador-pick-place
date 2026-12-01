/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: inpolygon.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "inpolygon.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Declarations */
static signed char contrib(double x1, double b_y1, double x2, double y2,
                           signed char quad1, signed char quad2, double scale,
                           bool *onj);

/* Function Definitions */
/*
 * Arguments    : double x1
 *                double b_y1
 *                double x2
 *                double y2
 *                signed char quad1
 *                signed char quad2
 *                double scale
 *                bool *onj
 * Return Type  : signed char
 */
static signed char contrib(double x1, double b_y1, double x2, double y2,
                           signed char quad1, signed char quad2, double scale,
                           bool *onj)
{
  double cp;
  signed char diffQuad;
  *onj = false;
  diffQuad = (signed char)(quad2 - quad1);
  cp = x1 * y2 - x2 * b_y1;
  if (fabs(cp) < scale) {
    *onj = (x1 * x2 + b_y1 * y2 <= 0.0);
    if ((diffQuad == 2) || (diffQuad == -2)) {
      diffQuad = 0;
    } else if (diffQuad == -3) {
      diffQuad = 1;
    } else if (diffQuad == 3) {
      diffQuad = -1;
    }
  } else if (cp < 0.0) {
    if (diffQuad == 2) {
      diffQuad = -2;
    } else if (diffQuad == -3) {
      diffQuad = 1;
    } else if (diffQuad == 3) {
      diffQuad = -1;
    }
  } else if (diffQuad == -2) {
    diffQuad = 2;
  } else if (diffQuad == -3) {
    diffQuad = 1;
  } else if (diffQuad == 3) {
    diffQuad = -1;
  }
  return diffQuad;
}

/*
 * Arguments    : double x
 *                double y
 *                const double xv[4]
 *                const double yv[4]
 * Return Type  : bool
 */
bool inpolygon(double x, double y, const double xv[4], const double yv[4])
{
  int last[4];
  int b_i;
  int b_k;
  int k;
  int kfirst;
  int nloops;
  signed char first_tmp[4];
  bool in;
  in = false;
  nloops = 0;
  first_tmp[0] = 0;
  last[0] = 0;
  first_tmp[1] = 0;
  last[1] = 0;
  first_tmp[2] = 0;
  last[2] = 0;
  first_tmp[3] = 0;
  last[3] = 0;
  k = 0;
  while ((k + 1 <= 4) && rtIsNaN(xv[k])) {
    k++;
  }
  while (k + 1 <= 4) {
    bool exitg1;
    nloops++;
    kfirst = k;
    first_tmp[nloops - 1] = (signed char)(k + 1);
    exitg1 = false;
    while (!exitg1 && (k + 1 < 4)) {
      k++;
      if (rtIsNaN(xv[k]) || rtIsNaN(yv[k])) {
        k--;
        exitg1 = true;
      }
    }
    if ((xv[k] == xv[kfirst]) && (yv[k] == yv[kfirst]) &&
        (kfirst + 1 != k + 1)) {
      last[nloops - 1] = k;
    } else {
      last[nloops - 1] = k + 1;
    }
    k += 2;
    while ((k + 1 <= 4) && rtIsNaN(xv[k])) {
      k++;
    }
  }
  if (nloops != 0) {
    double scale[4];
    double maxxv;
    double maxyv;
    double minyv;
    double xv1;
    double xv2;
    double xvFirst;
    double yv1;
    double yv2;
    double yvFirst;
    int i;
    signed char quad1;
    yv1 = xv[first_tmp[0] - 1];
    maxxv = yv1;
    minyv = yv[first_tmp[0] - 1];
    maxyv = minyv;
    i = (unsigned char)nloops;
    for (b_k = 0; b_k < i; b_k++) {
      quad1 = first_tmp[b_k];
      k = quad1;
      kfirst = last[b_k];
      yv2 = xv[quad1 - 1];
      xv1 = yv2;
      for (b_i = k; b_i <= kfirst; b_i++) {
        xvFirst = xv[b_i - 1];
        if (yv2 > xvFirst) {
          yv2 = xvFirst;
        }
        if (xv1 < xvFirst) {
          xv1 = xvFirst;
        }
      }
      k = first_tmp[b_k];
      kfirst = last[b_k];
      xvFirst = yv[quad1 - 1];
      yvFirst = xvFirst;
      for (b_i = k; b_i <= kfirst; b_i++) {
        xv2 = yv[b_i - 1];
        if (xvFirst > xv2) {
          xvFirst = xv2;
        }
        if (yvFirst < xv2) {
          yvFirst = xv2;
        }
      }
      if (yv1 > yv2) {
        yv1 = yv2;
      }
      if (maxxv < xv1) {
        maxxv = xv1;
      }
      if (minyv > xvFirst) {
        minyv = xvFirst;
      }
      if (maxyv < yvFirst) {
        maxyv = yvFirst;
      }
    }
    scale[0] = 0.0;
    scale[1] = 0.0;
    scale[2] = 0.0;
    scale[3] = 0.0;
    i = (unsigned char)nloops;
    for (b_k = 0; b_k < i; b_k++) {
      k = first_tmp[b_k];
      kfirst = last[b_k];
      for (b_i = k; b_i < kfirst; b_i++) {
        xvFirst = fabs(0.5 * (xv[b_i - 1] + xv[b_i]));
        yvFirst = fabs(0.5 * (yv[b_i - 1] + yv[b_i]));
        if ((xvFirst > 1.0) && (yvFirst > 1.0)) {
          xvFirst *= yvFirst;
        } else if ((yvFirst > xvFirst) || rtIsNaN(xvFirst)) {
          xvFirst = yvFirst;
        }
        scale[b_i - 1] = xvFirst * 6.661338147750939E-16;
      }
      k = first_tmp[b_k] - 1;
      kfirst = last[b_k];
      xvFirst = fabs(0.5 * (xv[kfirst - 1] + xv[k]));
      yvFirst = fabs(0.5 * (yv[kfirst - 1] + yv[k]));
      if ((xvFirst > 1.0) && (yvFirst > 1.0)) {
        xvFirst *= yvFirst;
      } else if ((yvFirst > xvFirst) || rtIsNaN(xvFirst)) {
        xvFirst = yvFirst;
      }
      scale[kfirst - 1] = xvFirst * 6.661338147750939E-16;
    }
    if ((x >= yv1) && (x <= maxxv) && (y >= minyv) && (y <= maxyv)) {
      signed char sdq;
      sdq = 0;
      kfirst = 0;
      int exitg3;
      do {
        exitg3 = 0;
        if (kfirst <= (unsigned char)nloops - 1) {
          int exitg2;
          signed char quad2;
          signed char quadFirst;
          k = first_tmp[kfirst] - 1;
          xvFirst = xv[k] - x;
          yvFirst = yv[k] - y;
          if (xvFirst > 0.0) {
            if (yvFirst > 0.0) {
              quadFirst = 0;
            } else {
              quadFirst = 3;
            }
          } else if (yvFirst > 0.0) {
            quadFirst = 1;
          } else {
            quadFirst = 2;
          }
          xv2 = xvFirst;
          yv2 = yvFirst;
          quad2 = quadFirst;
          k = first_tmp[kfirst];
          do {
            exitg2 = 0;
            if (k <= last[kfirst] - 1) {
              xv1 = xv2;
              yv1 = yv2;
              xv2 = xv[k] - x;
              yv2 = yv[k] - y;
              quad1 = quad2;
              if (xv2 > 0.0) {
                if (yv2 > 0.0) {
                  quad2 = 0;
                } else {
                  quad2 = 3;
                }
              } else if (yv2 > 0.0) {
                quad2 = 1;
              } else {
                quad2 = 2;
              }
              quad1 =
                  contrib(xv1, yv1, xv2, yv2, quad1, quad2, scale[k - 1], &in);
              if (in) {
                in = true;
                exitg2 = 1;
              } else {
                sdq += quad1;
                k++;
              }
            } else {
              quad1 = contrib(xv2, yv2, xvFirst, yvFirst, quad2, quadFirst,
                              scale[last[kfirst] - 1], &in);
              exitg2 = 2;
            }
          } while (exitg2 == 0);
          if (exitg2 == 1) {
            exitg3 = 1;
          } else if (in) {
            in = true;
            exitg3 = 1;
          } else {
            sdq += quad1;
            kfirst++;
          }
        } else {
          in = (sdq != 0);
          exitg3 = 1;
        }
      } while (exitg3 == 0);
    }
  }
  return in;
}

/*
 * File trailer for inpolygon.c
 *
 * [EOF]
 */
