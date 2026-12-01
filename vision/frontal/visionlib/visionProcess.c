/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: visionProcess.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "visionProcess.h"
#include "all.h"
#include "allOrAny.h"
#include "atan2.h"
#include "findHelper.h"
#include "fitgeotform2d.h"
#include "hypot.h"
#include "imfindcircles.h"
#include "inpolygon.h"
#include "mean.h"
#include "minOrMax.h"
#include "permute.h"
#include "rt_nonfinite.h"
#include "visionlib_emxutil.h"
#include "visionlib_types.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
/*
 * VISIONPROCESS C entry point: bases, seated flags and white token for one
 * frame.
 *
 *  INPUTS
 *    buf     uint8  [3 x 1920 x 1080]  row-major interleaved RGB image in C
 *    ids     double [64 x 1]           marker IDs (only the first `count` used)
 *    corners double [4 x 2 x 64]       corners of each marker, [x y] per row,
 *                                      order TL,TR,BR,BL, 1-BASED pixel coords
 *    count   double scalar             number of valid markers (0..64)
 *
 *  OUTPUTS (column-major in C)
 *    baseXY     3x2 double   holder centers, pixels, origin bottom-left
 *    headingDeg 3x1 double   degrees CCW (y up)
 *    baseValid  3x1 logical
 *    tokenXY    1x2 double   [NaN NaN] when no token is found
 *    seated     3x1 logical
 *
 * Arguments    : const unsigned char buf[6220800]
 *                const double ids[64]
 *                const double corners[512]
 *                double count
 *                double baseXY[6]
 *                double headingDeg[3]
 *                bool baseValid[3]
 *                double tokenXY[2]
 *                bool seated[3]
 * Return Type  : void
 */
void visionProcess(const unsigned char buf[6220800], const double ids[64],
                   const double corners[512], double count, double baseXY[6],
                   double headingDeg[3], bool baseValid[3], double tokenXY[2],
                   bool seated[3])
{
  static const double square[8] = {-35.55555555555555, 35.55555555555555,
                                   35.55555555555555,  -35.55555555555555,
                                   -35.55555555555555, -35.55555555555555,
                                   35.55555555555555,  35.55555555555555};
  static const double holderXY[6] = {-2.15835654321,  -2.05861560456,
                                     -2.08875955347,  -0.00551141637667,
                                     0.0731341909738, -0.0466434249133};
  static const short baseIDs[3] = {376, 503, 562};
  static unsigned char rgb[6220800];
  emxArray_real_T *centers;
  emxArray_real_T *radii;
  emxArray_uint32_T *accepted;
  double markerPolygons_data[536];
  double corners_data[512];
  double X[9];
  double projected[6];
  double direction[2];
  double bottomRow;
  double inner;
  double innerSquared;
  double turnTolerance;
  double turns_idx_0;
  double turns_idx_1;
  double turns_idx_2;
  double turns_idx_3;
  double y;
  double *centers_data;
  double *radii_data;
  int matches_data[64];
  int b_high;
  int b_k;
  int col;
  int corners_data_tmp;
  int high;
  int k;
  int markerPolygons_size_idx_2;
  int n;
  unsigned int nAccepted;
  int nExclusions;
  int row;
  unsigned int *accepted_data;
  n = (int)fmin(fmax(floor(count), 0.0), 64.0);
  /*  [3 W H] -> [H W 3] */
  permute(buf, rgb);
  for (k = 0; k < n; k++) {
    for (row = 0; row < 2; row++) {
      high = (row << 2) + (k << 3);
      corners_data_tmp = 4 * row + 8 * k;
      corners_data[corners_data_tmp] = corners[high];
      corners_data[corners_data_tmp + 1] = corners[high + 1];
      corners_data[corners_data_tmp + 2] = corners[high + 2];
      corners_data[corners_data_tmp + 3] = corners[high + 3];
    }
  }
  /*  CHANGED: ids/corners now come from the caller (OpenCV in C++, or */
  /*  readArucoMarker on the MATLAB desktop) instead of being detected here. */
  /*    ids     : n-by-1 double */
  /*    corners : 4-by-2-by-n double, 1-based pixel coords, corner order
   * TL,TR,BR,BL */
  /* DETECTBASES Locate blue holder centers from their attached ArUco tags. */
  /*  holderXY contains one [x y] offset per base ID, in tag-width units. */
  /*  outputs: pixels measured from the bottom-left of the image. */
  for (k = 0; k < 6; k++) {
    baseXY[k] = rtNaN;
  }
  /*  use the same reference square when measuring holderXY. */
  for (b_k = 0; b_k < 3; b_k++) {
    bool ids_data[64];
    headingDeg[b_k] = rtNaN;
    baseValid[b_k] = false;
    for (k = 0; k < n; k++) {
      ids_data[k] = (ids[k] == baseIDs[b_k]);
    }
    high = findHelper(ids_data, n, matches_data);
    if (high == 1) {
      double nextEdges[8];
      bool tmp_data[8];
      high = matches_data[0];
      for (k = 0; k < 2; k++) {
        corners_data_tmp = k << 2;
        b_high = corners_data_tmp + ((high - 1) << 3);
        nextEdges[corners_data_tmp] = corners[b_high];
        nextEdges[corners_data_tmp + 1] = corners[b_high + 1];
        nextEdges[corners_data_tmp + 2] = corners[b_high + 2];
        nextEdges[corners_data_tmp + 3] = corners[b_high + 3];
      }
      for (k = 0; k < 8; k++) {
        turnTolerance = nextEdges[k];
        tmp_data[k] = (rtIsInf(turnTolerance) || rtIsNaN(turnTolerance));
      }
      if (!vectorAny(tmp_data, 8)) {
        double edges[8];
        bool turns[4];
        bool guard1;
        /*  four corners forming un cuadrilatero convexo */
        for (k = 0; k < 2; k++) {
          corners_data_tmp = k << 2;
          b_high = corners_data_tmp + ((high - 1) << 3);
          turns_idx_0 = corners[b_high + 1];
          turnTolerance = corners[b_high];
          y = turns_idx_0 - turnTolerance;
          edges[corners_data_tmp] = y;
          turns_idx_1 = corners[b_high + 2];
          turns_idx_3 = turns_idx_1 - turns_idx_0;
          edges[corners_data_tmp + 1] = turns_idx_3;
          turns_idx_0 = corners[b_high + 3];
          turns_idx_2 = turns_idx_0 - turns_idx_1;
          edges[corners_data_tmp + 2] = turns_idx_2;
          turnTolerance -= turns_idx_0;
          edges[corners_data_tmp + 3] = turnTolerance;
          nextEdges[corners_data_tmp] = turns_idx_3;
          nextEdges[corners_data_tmp + 1] = turns_idx_2;
          nextEdges[corners_data_tmp + 2] = turnTolerance;
          nextEdges[corners_data_tmp + 3] = y;
        }
        turns_idx_0 = edges[0] * nextEdges[4] - nextEdges[0] * edges[4];
        turns_idx_1 = edges[1] * nextEdges[5] - nextEdges[1] * edges[5];
        turns_idx_2 = edges[2] * nextEdges[6] - nextEdges[2] * edges[6];
        turns_idx_3 = edges[3] * nextEdges[7] - nextEdges[3] * edges[7];
        for (k = 0; k < 8; k++) {
          nextEdges[k] = fabs(edges[k]);
        }
        turnTolerance = maximum(nextEdges);
        turnTolerance = 1.0E-10 * (turnTolerance * turnTolerance);
        turns[0] = (turns_idx_0 > turnTolerance);
        turns[1] = (turns_idx_1 > turnTolerance);
        turns[2] = (turns_idx_2 > turnTolerance);
        turns[3] = (turns_idx_3 > turnTolerance);
        guard1 = false;
        if (all(turns)) {
          guard1 = true;
        } else {
          turns[0] = (turns_idx_0 < -turnTolerance);
          turns[1] = (turns_idx_1 < -turnTolerance);
          turns[2] = (turns_idx_2 < -turnTolerance);
          turns[3] = (turns_idx_3 < -turnTolerance);
          if (all(turns)) {
            guard1 = true;
          }
        }
        if (guard1) {
          double tagToImage_A_[9];
          double varargin_1[6];
          bool b_tagToImage_A_[2];
          bool guard2;
          fitgeotform2d(&corners_data[8 * (matches_data[0] - 1)],
                        tagToImage_A_);
          varargin_1[0] = holderXY[b_k];
          varargin_1[1] = 0.0;
          varargin_1[2] = 0.25;
          varargin_1[3] = holderXY[b_k + 3];
          varargin_1[4] = 0.0;
          varargin_1[5] = 0.0;
          guard2 = false;
          if (tagToImage_A_[8] == 1.0) {
            b_tagToImage_A_[0] = (tagToImage_A_[2] == 0.0);
            b_tagToImage_A_[1] = (tagToImage_A_[5] == 0.0);
            if (b_all(b_tagToImage_A_)) {
              memset(&projected[0], 0, 6U * sizeof(double));
              for (row = 0; row < 2; row++) {
                turns_idx_0 = projected[3 * row];
                high = 3 * row + 1;
                corners_data_tmp = 3 * row + 2;
                for (k = 0; k < 2; k++) {
                  turnTolerance = tagToImage_A_[row + 3 * k];
                  turns_idx_0 += varargin_1[3 * k] * turnTolerance;
                  projected[high] += varargin_1[3 * k + 1] * turnTolerance;
                  projected[corners_data_tmp] +=
                      varargin_1[3 * k + 2] * turnTolerance;
                }
                turnTolerance = tagToImage_A_[row + 6];
                projected[3 * row] = turns_idx_0 + turnTolerance;
                high = 3 * row + 1;
                projected[high] += turnTolerance;
                high = 3 * row + 2;
                projected[high] += turnTolerance;
              }
            } else {
              guard2 = true;
            }
          } else {
            guard2 = true;
          }
          if (guard2) {
            double b_varargin_1[9];
            for (k = 0; k < 2; k++) {
              b_varargin_1[3 * k] = varargin_1[3 * k];
              high = 3 * k + 1;
              b_varargin_1[high] = varargin_1[high];
              high = 3 * k + 2;
              b_varargin_1[high] = varargin_1[high];
            }
            b_varargin_1[6] = 1.0;
            b_varargin_1[7] = 1.0;
            b_varargin_1[8] = 1.0;
            memset(&X[0], 0, 9U * sizeof(double));
            for (k = 0; k < 3; k++) {
              turnTolerance = X[3 * k];
              high = 3 * k + 1;
              corners_data_tmp = 3 * k + 2;
              for (row = 0; row < 3; row++) {
                turns_idx_0 = tagToImage_A_[k + 3 * row];
                turnTolerance += b_varargin_1[3 * row] * turns_idx_0;
                X[high] += b_varargin_1[3 * row + 1] * turns_idx_0;
                X[corners_data_tmp] += b_varargin_1[3 * row + 2] * turns_idx_0;
              }
              X[3 * k] = turnTolerance;
            }
            turnTolerance = X[6];
            turns_idx_0 = X[7];
            turns_idx_1 = X[8];
            for (k = 0; k < 2; k++) {
              turns_idx_2 = X[3 * k] / turnTolerance;
              X[3 * k] = turns_idx_2;
              projected[3 * k] = turns_idx_2;
              high = 3 * k + 1;
              turns_idx_2 = X[high] / turns_idx_0;
              X[high] = turns_idx_2;
              projected[high] = turns_idx_2;
              high = 3 * k + 2;
              turns_idx_2 = X[high] / turns_idx_1;
              X[high] = turns_idx_2;
              projected[high] = turns_idx_2;
            }
          }
          for (k = 0; k < 6; k++) {
            turnTolerance = projected[k];
            tmp_data[k] = (rtIsInf(turnTolerance) || rtIsNaN(turnTolerance));
          }
          if (!vectorAny(tmp_data, 6) && !(projected[0] < 1.0) &&
              !(projected[0] > 1920.0) && !(projected[3] < 1.0) &&
              !(projected[3] > 1080.0)) {
            /*  Heading: tag's local +x direction as seen in the image. */
            turnTolerance = projected[2] - projected[1];
            direction[0] = turnTolerance;
            b_tagToImage_A_[0] = (turnTolerance == 0.0);
            turnTolerance = projected[5] - projected[4];
            b_tagToImage_A_[1] = (turnTolerance == 0.0);
            if (!b_all(b_tagToImage_A_)) {
              baseXY[b_k] = projected[0] - 1.0;
              baseXY[b_k + 3] = 1080.0 - projected[3];
              headingDeg[b_k] =
                  57.29577951308232 * b_atan2(-turnTolerance, direction[0]);
              baseValid[b_k] = true;
            }
          }
        }
      }
    }
    seated[b_k] = false;
  }
  /*  keep the real tag outlines y reservar espacio para excluir hjolders */
  high = (n + 3) << 3;
  memset(&markerPolygons_data[0], 0, (unsigned int)high * sizeof(double));
  for (k = 0; k < n; k++) {
    for (row = 0; row < 2; row++) {
      high = (row << 2) + (k << 3);
      b_high = 4 * row + 8 * k;
      markerPolygons_data[b_high] = corners[high];
      markerPolygons_data[b_high + 1] = corners[high + 1];
      markerPolygons_data[b_high + 2] = corners[high + 2];
      markerPolygons_data[b_high + 3] = corners[high + 3];
    }
  }
  nExclusions = n - 1;
  /*  detectTokens expands each square by 1.35 internally. */
  /*  resulting exclusion: 48 px del centro del holder */
  for (b_k = 0; b_k < 3; b_k++) {
    if (baseValid[b_k]) {
      inner = baseXY[b_k + 3];
      nExclusions++;
      innerSquared = baseXY[b_k] + 1.0;
      direction[0] = innerSquared;
      direction[1] = 1080.0 - inner;
      for (k = 0; k < 2; k++) {
        high = k << 2;
        turnTolerance = direction[k];
        corners_data_tmp = 4 * k + 8 * nExclusions;
        markerPolygons_data[corners_data_tmp] = turnTolerance + square[high];
        markerPolygons_data[corners_data_tmp + 1] =
            turnTolerance + square[high + 1];
        markerPolygons_data[corners_data_tmp + 2] =
            turnTolerance + square[high + 2];
        markerPolygons_data[corners_data_tmp + 3] =
            turnTolerance + square[high + 3];
      }
      /*  light token face near the predicted holder center. */
      turnTolerance = 0.0;
      turns_idx_0 = 0.0;
      high = (int)fmax(1.0, ceil(innerSquared - 30.0));
      n = ((int)fmin(1920.0, floor(innerSquared + 30.0)) - high) + 1;
      for (k = 0; k < n; k++) {
        col = high + k;
        turns_idx_1 = fmax(1.0, ceil((1080.0 - inner) - 30.0));
        markerPolygons_size_idx_2 =
            (int)(fmin(1080.0, floor((1080.0 - inner) + 30.0)) +
                  (1.0 - turns_idx_1));
        for (row = 0; row < markerPolygons_size_idx_2; row++) {
          turns_idx_2 = turns_idx_1 + (double)row;
          turns_idx_3 = (double)col - innerSquared;
          y = turns_idx_2 - (1080.0 - inner);
          if (!(turns_idx_3 * turns_idx_3 + y * y > 900.0)) {
            int b_high_tmp;
            int high_tmp;
            corners_data_tmp = (int)turns_idx_2 + 1080 * (col - 1);
            high_tmp = rgb[corners_data_tmp - 1];
            b_high_tmp = rgb[corners_data_tmp + 2073599];
            corners_data_tmp = rgb[corners_data_tmp + 4147199];
            b_high = (int)fmax(high_tmp, fmax(b_high_tmp, corners_data_tmp));
            turnTolerance++;
            if ((b_high >= 110) &&
                ((double)b_high -
                     fmin(high_tmp, fmin(b_high_tmp, corners_data_tmp)) <=
                 0.3 * (double)b_high)) {
              turns_idx_0++;
            }
          }
        }
      }
      if ((turnTolerance > 0.0) && (turns_idx_0 >= 0.55 * turnTolerance)) {
        seated[b_k] = true;
      } else {
        seated[b_k] = false;
      }
    }
  }
  if (nExclusions + 1 < 1) {
    nExclusions = -1;
  }
  markerPolygons_size_idx_2 = nExclusions + 1;
  /* DETECTTOKENS Return one white token center in bottom-left image pixels. */
  /*  rgb is a uint8 RGB image. No detection is returned as [NaN NaN]. */
  tokenXY[0] = rtNaN;
  tokenXY[1] = rtNaN;
  /*  imfindcircles returns stronger fits first. */
  emxInit_real_T(&centers, 2);
  emxInit_real_T(&radii, 2);
  imfindcircles(&rgb[4147200], centers, radii);
  radii_data = radii->data;
  centers_data = centers->data;
  /*  Expand each tag once before checking circle centers. */
  for (k = 0; k < markerPolygons_size_idx_2; k++) {
    mean(&markerPolygons_data[8 * k], direction);
    for (row = 0; row < 2; row++) {
      turnTolerance = direction[row];
      high = 4 * row + 8 * k;
      markerPolygons_data[high] =
          turnTolerance + 1.35 * (markerPolygons_data[high] - turnTolerance);
      markerPolygons_data[high + 1] =
          turnTolerance +
          1.35 * (markerPolygons_data[high + 1] - turnTolerance);
      markerPolygons_data[high + 2] =
          turnTolerance +
          1.35 * (markerPolygons_data[high + 2] - turnTolerance);
      markerPolygons_data[high + 3] =
          turnTolerance +
          1.35 * (markerPolygons_data[high + 3] - turnTolerance);
    }
  }
  emxInit_uint32_T(&accepted);
  col = centers->size[0];
  high = accepted->size[0];
  accepted->size[0] = centers->size[0];
  emxEnsureCapacity_uint32_T(accepted, high);
  accepted_data = accepted->data;
  for (k = 0; k < col; k++) {
    accepted_data[k] = 0U;
  }
  nAccepted = 0U;
  bottomRow = rtMinusInf;
  for (b_k = 0; b_k < col; b_k++) {
    turns_idx_3 = centers_data[b_k];
    y = centers_data[b_k + centers->size[0]];
    if (!(turns_idx_3 - radii_data[b_k] < 1.0) &&
        !(turns_idx_3 + radii_data[b_k] > 1920.0) &&
        !(y - radii_data[b_k] < 1.0) && !(y + radii_data[b_k] > 1080.0)) {
      bool exitg1;
      bool onMarker;
      onMarker = false;
      high = 0;
      exitg1 = false;
      while (!exitg1 && (high <= markerPolygons_size_idx_2 - 1)) {
        if (inpolygon(turns_idx_3, y, &markerPolygons_data[8 * high],
                      &markerPolygons_data[8 * high + 4])) {
          onMarker = true;
          exitg1 = true;
        } else {
          high++;
        }
      }
      if (!onMarker) {
        /*  stronger fit cuando haya dos circulos pal mismo token */
        onMarker = false;
        high = 0;
        exitg1 = false;
        while (!exitg1 && (high <= (int)nAccepted - 1)) {
          corners_data_tmp = (int)accepted_data[high] - 1;
          if (b_hypot(centers_data[corners_data_tmp] - turns_idx_3,
                      centers_data[corners_data_tmp + centers->size[0]] - y) <
              0.55 * fmin(radii_data[corners_data_tmp], radii_data[b_k])) {
            onMarker = true;
            exitg1 = true;
          } else {
            high++;
          }
        }
        if (!onMarker) {
          double d;
          double totalPixels;
          double whitePixels;
          inner = 0.72 * radii_data[b_k];
          innerSquared = inner * inner;
          totalPixels = 0.0;
          whitePixels = 0.0;
          d = ceil(turns_idx_3 - inner);
          corners_data_tmp = (int)(floor(turns_idx_3 + inner) + (1.0 - d));
          for (k = 0; k < corners_data_tmp; k++) {
            double b_col;
            b_col = d + (double)k;
            turnTolerance = b_col - turns_idx_3;
            turnTolerance *= turnTolerance;
            turns_idx_0 = ceil(y - inner);
            b_high = (int)(floor(y + inner) + (1.0 - turns_idx_0));
            for (row = 0; row < b_high; row++) {
              turns_idx_1 = turns_idx_0 + (double)row;
              turns_idx_2 = turns_idx_1 - y;
              if (!(turnTolerance + turns_idx_2 * turns_idx_2 > innerSquared)) {
                unsigned char b_high_tmp_tmp;
                unsigned char high_tmp_tmp;
                high = (int)turns_idx_1 + 1080 * ((int)b_col - 1);
                high_tmp_tmp = rgb[high - 1];
                n = rgb[high + 2073599];
                b_high_tmp_tmp = rgb[high + 4147199];
                high = (int)fmax(high_tmp_tmp, fmax(n, b_high_tmp_tmp));
                totalPixels++;
                if ((high >= 110) &&
                    ((double)high -
                         fmin(high_tmp_tmp, fmin(n, b_high_tmp_tmp)) <=
                     0.46 * (double)high) &&
                    (b_high_tmp_tmp >= high_tmp_tmp - 18)) {
                  /*  <-------------- change brightness and hue AQUIIIIIIIIII
                   * ---------------------- */
                  whitePixels++;
                }
              }
            }
          }
          if ((totalPixels > 0.0) && (whitePixels >= 0.65 * totalPixels)) {
            nAccepted++;
            accepted_data[(int)nAccepted - 1] = (unsigned int)(b_k + 1);
            bottomRow = fmax(bottomRow, y);
          }
        }
      }
    }
  }
  emxFree_real_T(&radii);
  /*  image rows increase downward. rightmost primero!! */
  /*  within rowTolerancePx of the bottommost accepted center. */
  high = 0;
  turnTolerance = rtMinusInf;
  corners_data_tmp = (int)nAccepted;
  for (k = 0; k < corners_data_tmp; k++) {
    b_high = (int)accepted_data[k] - 1;
    if (centers_data[b_high + centers->size[0]] >= bottomRow - 12.0) {
      turns_idx_0 = centers_data[b_high];
      if (turns_idx_0 > turnTolerance) {
        high = (int)accepted_data[k];
        turnTolerance = turns_idx_0;
      }
    }
  }
  emxFree_uint32_T(&accepted);
  if (high != 0) {
    tokenXY[0] = centers_data[high - 1] - 1.0;
    tokenXY[1] = 1080.0 - centers_data[(high + centers->size[0]) - 1];
  }
  emxFree_real_T(&centers);
}

/*
 * File trailer for visionProcess.c
 *
 * [EOF]
 */
