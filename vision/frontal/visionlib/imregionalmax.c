/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: imregionalmax.c
 *
 * MATLAB Coder version            : 26.1
 * C/C++ source code generated on  : 30-Nov-2026 17:28:44
 */

/* Include Files */
#include "imregionalmax.h"
#include "NeighborhoodProcessor.h"
#include "isequal.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : const double varargin_1[2073600]
 *                bool BW[2073600]
 * Return Type  : void
 */
void imregionalmax(const double varargin_1[2073600], bool BW[2073600])
{
  static bool bwpre[2073600];
  int np_NeighborSubscriptOffsets[18];
  int imnhInds_data[9];
  int np_ImageNeighborLinearOffsets[9];
  int np_NeighborLinearIndices[9];
  int b_pixelSub[2];
  int c_pixelSub[2];
  int pixelSub[2];
  int firstInd;
  int i;
  int secondInd;
  bool out_[1080];
  bool continuePropagation;
  for (i = 0; i < 9; i++) {
    np_ImageNeighborLinearOffsets[i] = 0;
    np_NeighborLinearIndices[i] = 0;
  }
  memset(&np_NeighborSubscriptOffsets[0], 0, 18U * sizeof(int));
  for (i = 0; i < 2073600; i++) {
    BW[i] = true;
  }
  pixelSub[1] = 1;
  b_pixelSub[1] = 1920;
  continuePropagation = true;
  while (continuePropagation) {
    double d;
    double fparamsAugmented_pixel;
    int imnhSubs[18];
    int imnhInds[9];
    int b_pind;
    int imnhSubs_tmp;
    int pind;
    int trueCount;
    int x;
    bool isInside[9];
    bool exitg1;
    memcpy(&bwpre[0], &BW[0], 2073600U * sizeof(bool));
    for (i = 0; i < 9; i++) {
      imnhInds[i] = np_NeighborLinearIndices[i];
    }
    int iv[2];
    int iv1[2];
    c_NeighborhoodProcessor_compute(np_ImageNeighborLinearOffsets, imnhInds,
                                    np_NeighborSubscriptOffsets, iv, iv1);
    for (i = 0; i < 9; i++) {
      np_NeighborLinearIndices[i] = imnhInds[i];
    }
    for (secondInd = 2; secondInd < 1920; secondInd++) {
      for (firstInd = 2; firstInd < 1080; firstInd++) {
        /*  Process pixels with full neighborhood */
        pind = ((secondInd - 1) * 1080 + firstInd) - 1;
        for (i = 0; i < 9; i++) {
          imnhInds[i] = (np_ImageNeighborLinearOffsets[i] + pind) + 1;
        }
        fparamsAugmented_pixel = varargin_1[pind];
        continuePropagation = bwpre[pind];
        out_[firstInd - 1] = continuePropagation;
        if (continuePropagation) {
          /*  Pixel has not already been set as non-max */
          pind = 0;
          exitg1 = false;
          while (!exitg1 && (pind < 9)) {
            d = varargin_1[imnhInds[pind] - 1];
            if (d > fparamsAugmented_pixel) {
              /*  Set pixel to zero if any neighbor is greater */
              out_[firstInd - 1] = false;
              exitg1 = true;
            } else if ((d == fparamsAugmented_pixel) &&
                       !bwpre[imnhInds[pind] - 1]) {
              /*  Set pixel to zero if any equal neighbor is already set to zero
               */
              out_[firstInd - 1] = false;
              exitg1 = true;
            } else {
              pind++;
            }
          }
        }
      }
      memcpy(&BW[secondInd * 1080 + -1080], &out_[0], 1080U * sizeof(bool));
    }
    for (firstInd = 0; firstInd < 1080; firstInd++) {
      /*  Process pixels with partial neighborhood */
      for (i = 0; i < 9; i++) {
        imnhInds[i] = (np_ImageNeighborLinearOffsets[i] + firstInd) + 1;
      }
      pixelSub[0] = firstInd + 1;
      for (i = 0; i < 2; i++) {
        pind = pixelSub[i];
        for (secondInd = 0; secondInd < 9; secondInd++) {
          imnhSubs_tmp = secondInd + 9 * i;
          imnhSubs[imnhSubs_tmp] =
              np_NeighborSubscriptOffsets[imnhSubs_tmp] + pind;
        }
      }
      trueCount = 0;
      pind = 0;
      for (i = 0; i < 9; i++) {
        isInside[i] = true;
        imnhSubs_tmp = 0;
        exitg1 = false;
        while (!exitg1 && (imnhSubs_tmp < 2)) {
          x = imnhSubs[i + 9 * imnhSubs_tmp];
          if ((x < 1) || (x > 840 * imnhSubs_tmp + 1080)) {
            isInside[i] = false;
            exitg1 = true;
          } else {
            imnhSubs_tmp++;
          }
        }
        if (isInside[i]) {
          trueCount++;
          imnhInds_data[pind] = imnhInds[i];
          pind++;
        }
      }
      fparamsAugmented_pixel = varargin_1[firstInd];
      continuePropagation = bwpre[firstInd];
      BW[firstInd] = continuePropagation;
      if (continuePropagation) {
        /*  Pixel has not already been set as non-max */
        pind = 0;
        exitg1 = false;
        while (!exitg1 && (pind <= trueCount - 1)) {
          d = varargin_1[imnhInds_data[pind] - 1];
          if (d > fparamsAugmented_pixel) {
            /*  Set pixel to zero if any neighbor is greater */
            BW[firstInd] = false;
            exitg1 = true;
          } else if ((d == fparamsAugmented_pixel) &&
                     !bwpre[imnhInds_data[pind] - 1]) {
            /*  Set pixel to zero if any equal neighbor is already set to zero
             */
            BW[firstInd] = false;
            exitg1 = true;
          } else {
            pind++;
          }
        }
      }
    }
    for (firstInd = 0; firstInd < 1080; firstInd++) {
      /*  Process pixels with partial neighborhood */
      for (i = 0; i < 9; i++) {
        imnhInds[i] = (np_ImageNeighborLinearOffsets[i] + firstInd) + 2072521;
      }
      b_pixelSub[0] = firstInd + 1;
      for (i = 0; i < 2; i++) {
        pind = b_pixelSub[i];
        for (secondInd = 0; secondInd < 9; secondInd++) {
          imnhSubs_tmp = secondInd + 9 * i;
          imnhSubs[imnhSubs_tmp] =
              np_NeighborSubscriptOffsets[imnhSubs_tmp] + pind;
        }
      }
      trueCount = 0;
      pind = 0;
      for (i = 0; i < 9; i++) {
        isInside[i] = true;
        imnhSubs_tmp = 0;
        exitg1 = false;
        while (!exitg1 && (imnhSubs_tmp < 2)) {
          x = imnhSubs[i + 9 * imnhSubs_tmp];
          if ((x < 1) || (x > 840 * imnhSubs_tmp + 1080)) {
            isInside[i] = false;
            exitg1 = true;
          } else {
            imnhSubs_tmp++;
          }
        }
        if (isInside[i]) {
          trueCount++;
          imnhInds_data[pind] = imnhInds[i];
          pind++;
        }
      }
      fparamsAugmented_pixel = varargin_1[firstInd + 2072520];
      continuePropagation = bwpre[firstInd + 2072520];
      BW[firstInd + 2072520] = continuePropagation;
      if (continuePropagation) {
        /*  Pixel has not already been set as non-max */
        pind = 0;
        exitg1 = false;
        while (!exitg1 && (pind <= trueCount - 1)) {
          d = varargin_1[imnhInds_data[pind] - 1];
          if (d > fparamsAugmented_pixel) {
            /*  Set pixel to zero if any neighbor is greater */
            BW[firstInd + 2072520] = false;
            exitg1 = true;
          } else if ((d == fparamsAugmented_pixel) &&
                     !bwpre[imnhInds_data[pind] - 1]) {
            /*  Set pixel to zero if any equal neighbor is already set to zero
             */
            BW[firstInd + 2072520] = false;
            exitg1 = true;
          } else {
            pind++;
          }
        }
      }
    }
    for (firstInd = 0; firstInd < 1920; firstInd++) {
      /*  Process pixels with partial neighborhood */
      b_pind = firstInd * 1080;
      for (i = 0; i < 9; i++) {
        imnhInds[i] = (np_ImageNeighborLinearOffsets[i] + b_pind) + 1;
      }
      pind = b_pind - 1080 * (b_pind / 1080);
      imnhSubs_tmp = b_pind - pind;
      if (imnhSubs_tmp >= 0) {
        x = imnhSubs_tmp;
      } else {
        x = -imnhSubs_tmp;
      }
      trueCount = (int)((unsigned int)x / 1080U);
      x -= trueCount * 1080;
      if (x >= 540) {
        trueCount++;
      }
      if (imnhSubs_tmp < 0) {
        trueCount = -trueCount;
      }
      c_pixelSub[1] = trueCount + 1;
      c_pixelSub[0] = pind + 1;
      for (i = 0; i < 2; i++) {
        pind = c_pixelSub[i];
        for (secondInd = 0; secondInd < 9; secondInd++) {
          imnhSubs_tmp = secondInd + 9 * i;
          imnhSubs[imnhSubs_tmp] =
              np_NeighborSubscriptOffsets[imnhSubs_tmp] + pind;
        }
      }
      trueCount = 0;
      pind = 0;
      for (i = 0; i < 9; i++) {
        isInside[i] = true;
        imnhSubs_tmp = 0;
        exitg1 = false;
        while (!exitg1 && (imnhSubs_tmp < 2)) {
          x = imnhSubs[i + 9 * imnhSubs_tmp];
          if ((x < 1) || (x > 840 * imnhSubs_tmp + 1080)) {
            isInside[i] = false;
            exitg1 = true;
          } else {
            imnhSubs_tmp++;
          }
        }
        if (isInside[i]) {
          trueCount++;
          imnhInds_data[pind] = imnhInds[i];
          pind++;
        }
      }
      fparamsAugmented_pixel = varargin_1[b_pind];
      continuePropagation = bwpre[b_pind];
      BW[b_pind] = continuePropagation;
      if (continuePropagation) {
        /*  Pixel has not already been set as non-max */
        pind = 0;
        exitg1 = false;
        while (!exitg1 && (pind <= trueCount - 1)) {
          d = varargin_1[imnhInds_data[pind] - 1];
          if (d > fparamsAugmented_pixel) {
            /*  Set pixel to zero if any neighbor is greater */
            BW[b_pind] = false;
            exitg1 = true;
          } else if ((d == fparamsAugmented_pixel) &&
                     !bwpre[imnhInds_data[pind] - 1]) {
            /*  Set pixel to zero if any equal neighbor is already set to zero
             */
            BW[b_pind] = false;
            exitg1 = true;
          } else {
            pind++;
          }
        }
      }
    }
    for (firstInd = 0; firstInd < 1920; firstInd++) {
      /*  Process pixels with partial neighborhood */
      b_pind = firstInd * 1080 + 1079;
      for (i = 0; i < 9; i++) {
        imnhInds[i] = (np_ImageNeighborLinearOffsets[i] + b_pind) + 1;
      }
      pind = b_pind - 1080 * (int)((unsigned int)b_pind / 1080U);
      imnhSubs_tmp = b_pind - pind;
      if (imnhSubs_tmp >= 0) {
        x = imnhSubs_tmp;
      } else {
        x = -imnhSubs_tmp;
      }
      trueCount = (int)((unsigned int)x / 1080U);
      x -= trueCount * 1080;
      if (x >= 540) {
        trueCount++;
      }
      if (imnhSubs_tmp < 0) {
        trueCount = -trueCount;
      }
      c_pixelSub[1] = trueCount + 1;
      c_pixelSub[0] = pind + 1;
      for (i = 0; i < 2; i++) {
        pind = c_pixelSub[i];
        for (secondInd = 0; secondInd < 9; secondInd++) {
          imnhSubs_tmp = secondInd + 9 * i;
          imnhSubs[imnhSubs_tmp] =
              np_NeighborSubscriptOffsets[imnhSubs_tmp] + pind;
        }
      }
      trueCount = 0;
      pind = 0;
      for (i = 0; i < 9; i++) {
        isInside[i] = true;
        imnhSubs_tmp = 0;
        exitg1 = false;
        while (!exitg1 && (imnhSubs_tmp < 2)) {
          x = imnhSubs[i + 9 * imnhSubs_tmp];
          if ((x < 1) || (x > 840 * imnhSubs_tmp + 1080)) {
            isInside[i] = false;
            exitg1 = true;
          } else {
            imnhSubs_tmp++;
          }
        }
        if (isInside[i]) {
          trueCount++;
          imnhInds_data[pind] = imnhInds[i];
          pind++;
        }
      }
      fparamsAugmented_pixel = varargin_1[b_pind];
      continuePropagation = bwpre[b_pind];
      BW[b_pind] = continuePropagation;
      if (continuePropagation) {
        /*  Pixel has not already been set as non-max */
        pind = 0;
        exitg1 = false;
        while (!exitg1 && (pind <= trueCount - 1)) {
          d = varargin_1[imnhInds_data[pind] - 1];
          if (d > fparamsAugmented_pixel) {
            /*  Set pixel to zero if any neighbor is greater */
            BW[b_pind] = false;
            exitg1 = true;
          } else if ((d == fparamsAugmented_pixel) &&
                     !bwpre[imnhInds_data[pind] - 1]) {
            /*  Set pixel to zero if any equal neighbor is already set to zero
             */
            BW[b_pind] = false;
            exitg1 = true;
          } else {
            pind++;
          }
        }
      }
    }
    continuePropagation = !isequal(bwpre, BW);
  }
}

/*
 * File trailer for imregionalmax.c
 *
 * [EOF]
 */
