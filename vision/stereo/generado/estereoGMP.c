/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: estereoGMP.c
 *
 * MATLAB Coder version            : 26.2
 * C/C++ source code generated on  : 30-Nov-2026 14:00:43
 */

/* Include Files */
#include "estereoGMP.h"
#include "estereoGMP_emxutil.h"
#include "estereoGMP_types.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Declarations */
static double est_ajustarElipse(const double w_data[], int w_size,
                                const double xl_data[], const double xr_data[],
                                double r0, double r1, double Wp, double *a,
                                double *xc, double *yc, bool *ok);

static double est_brilloAnillo(const double suave[1920000],
                               const double caja[4]);

static int est_combineVectorElements(const est_emxArray_boolean_T *x);

static void est_conv2(const double a[1920000], const double b[9],
                      double c[1920000]);

static void est_conv2b_(const double a[1920000], double c[1920000]);

static double est_detectarPiezas(const double mag[1920000],
                                 const double suave[1920000], double cajas[64],
                                 double diag[7]);

static void est_filtroBordes(const double gris[1920000], double mag[1920000],
                             double suave[1920000]);

static void est_findHelper(const bool x[1920000], est_emxArray_int32_T *i);

static double est_maximum(const double x[1920000]);

static double est_median(const double x_data[], int x_size);

static void est_medirPieza(const double suave[1920000], const double caja[4],
                           double med[14], double rIzq[25], double rDer[25]);

static void est_merge(int idx_data[], double x_data[], int offset, int np,
                      int nq, int iwork_data[], double xwork_data[]);

static void est_merge_block(int idx_data[], double x_data[], int offset, int n,
                            int preSortLevel, int iwork_data[],
                            double xwork_data[]);

static void est_merge_blockb_(est_emxArray_int32_T *idx, est_emxArray_real_T *x,
                              int offset, int n, int preSortLevel,
                              est_emxArray_int32_T *iwork,
                              est_emxArray_real_T *xwork);

static void est_merge_pow2_block(est_emxArray_int32_T *idx,
                                 est_emxArray_real_T *x, int offset);

static void est_mergeb_(est_emxArray_int32_T *idx, est_emxArray_real_T *x,
                        int offset, int np, int nq, est_emxArray_int32_T *iwork,
                        est_emxArray_real_T *xwork);

static void est_mldivide(const double A[9], const double B[3], double Y[3]);

static double est_procesarPiezasEstereo(
    const unsigned char imgIzq[1920000], const unsigned char imgDer[1920000],
    char tipos[16], double medIzq[224], double medDer[224], double resumen[80],
    double perfilIzq[400], double perfilDer[400], double cajasI[64],
    double cajasD[64], double diag[14]);

static double est_quickselect(double v_data[], int n, int vlen, int *nfirst,
                              int *nlast);

static double est_rt_roundd_snf(double u);

static int est_sort(double x_data[], const int *x_size, int idx_data[]);

static void est_sortIdx(est_emxArray_real_T *x, est_emxArray_int32_T *idx);

static void est_sortb_(est_emxArray_real_T *x);

static double est_sum(const est_emxArray_real_T *x);

static int est_thirdOfFive(const double v_data[], int ia, int ib);

static double est_tramoPrincipal(const bool v_data[], int v_size, double *e);

/* Function Definitions */
/*
 * AJUSTARELIPSE  Ajusta media elipse a la silueta empezando en la punta r0
 *    y avanzando hacia r1. Devuelve el semieje vertical (beta), el
 *    horizontal (a) y el centro de la elipse (xc, yc) en la ROI.
 *
 * Arguments    : const double w_data[]
 *                int w_size
 *                const double xl_data[]
 *                const double xr_data[]
 *                double r0
 *                double r1
 *                double Wp
 *                double *a
 *                double *xc
 *                double *yc
 *                bool *ok
 * Return Type  : double
 */
static double est_ajustarElipse(const double w_data[], int w_size,
                                const double xl_data[], const double xr_data[],
                                double r0, double r1, double Wp, double *a,
                                double *xc, double *yc, bool *ok)
{
  double cs_data[1200];
  double M[9];
  double f[3];
  double beta;
  double limite;
  double n;
  double r;
  double tc;
  int i;
  int pasada;
  int paso;
  beta = 0.0;
  *a = 0.0;
  *xc = 0.0;
  *yc = r0;
  *ok = false;
  paso = 1;
  if (r1 < r0) {
    paso = -1;
  }
  tc = 0.0;
  limite = rtInf;
  pasada = 0;
  while (pasada < 2) {
    double v[3];
    double tcN;
    double wm2;
    memset(&M[0], 0, 9U * sizeof(double));
    v[0] = 0.0;
    v[1] = 0.0;
    v[2] = 0.0;
    n = 0.0;
    r = r0;
    while ((r - r1) * (double)paso <= 0.0) {
      double y;
      y = fabs(r - r0);
      if (y + 0.5 > limite) {
        break;
      } else {
        tcN = w_data[(int)r - 1];
        wm2 = tcN / Wp;
        if ((pasada == 0) && (wm2 > 0.9)) {
          break;
        } else {
          if (wm2 >= 0.2) {
            f[0] = 1.0;
            f[1] = y + 0.5;
            f[2] = (y + 0.5) * (y + 0.5);
            tcN *= tcN;
            for (i = 0; i < 3; i++) {
              int M_tmp;
              wm2 = f[i];
              M[3 * i] += wm2;
              M_tmp = 3 * i + 1;
              M[M_tmp] += (y + 0.5) * wm2;
              M_tmp = 3 * i + 2;
              M[M_tmp] += f[2] * f[i];
              v[i] += f[i] * tcN;
            }
            n++;
          }
          r += (double)paso;
        }
      }
    }
    if (n < 6.0) {
      break;
    } else {
      est_mldivide(M, v, f);
      if (!rtIsInf(f[1]) && !rtIsNaN(f[1]) &&
          (!rtIsInf(f[2]) && !rtIsNaN(f[2])) &&
          (!rtIsInf(f[0]) && !rtIsNaN(f[0])) && !(f[2] >= 0.0)) {
        tcN = -f[1] / (2.0 * f[2]);
        wm2 = f[0] - f[1] * f[1] / (4.0 * f[2]);
        if ((wm2 <= 0.0) || (tcN <= 0.0)) {
          break;
        } else {
          tc = tcN;
          beta = sqrt(wm2 / -f[2]);
          *a = sqrt(wm2) / 2.0;
          *ok = true;
          limite = tcN - 0.3 * beta;
          /*  2a pasada: el arco hasta 70 % de beta */
          pasada++;
        }
      } else {
        break;
      }
    }
  }
  if (*ok) {
    *yc = r0 + (double)paso * (tc - 0.5);
    /*  Centro horizontal: mediana de los centros de las cuerdas del arco */
    if (w_size - 1 >= 0) {
      memset(&cs_data[0], 0, (unsigned int)w_size * sizeof(double));
    }
    n = 0.0;
    r = r0;
    while (((r - r1) * (double)paso <= 0.0) && (fabs(r - r0) + 0.5 <= limite)) {
      if (w_data[(int)r - 1] >= 0.2 * Wp) {
        n++;
        cs_data[(int)n - 1] = 0.5 * (xl_data[(int)r - 1] + xr_data[(int)r - 1]);
      }
      r += (double)paso;
    }
    if (n > 0.0) {
      *xc = est_median(cs_data, (int)n);
    } else {
      *ok = false;
    }
  }
  return beta;
}

/*
 * Brillo medio de una franja de 8 px alrededor de la caja (separada 4 px).
 *
 * Arguments    : const double suave[1920000]
 *                const double caja[4]
 * Return Type  : double
 */
static double est_brilloAnillo(const double suave[1920000],
                               const double caja[4])
{
  est_emxArray_real_T suaved_;
  est_emxArray_real_T suavee_;
  est_emxArray_real_T *suaveb_;
  est_emxArray_real_T *suavec_;
  double ix0;
  double ix1;
  double iy0;
  double iy1;
  double ox1;
  double oy0;
  double oy1;
  double v;
  double *suave_data;
  int i;
  int i1;
  int i2;
  int i3;
  int i4;
  int i5;
  int i6;
  int nAnillo;
  int nAnillo_tmp;
  int nAnillo_tmpb_;
  int nAnillo_tmpc_;
  int nAnillo_tmpd_;
  int nAnillo_tmpe_;
  int nAnillo_tmpf_;
  int nAnillo_tmpg_;
  int nAnillo_tmph_;
  v = fmax(1.0, caja[0] - 12.0);
  ox1 = fmin(1600.0, caja[2] + 12.0);
  oy0 = fmax(1.0, caja[1] - 12.0);
  oy1 = fmin(1200.0, caja[3] + 12.0);
  ix0 = fmax(1.0, caja[0] - 4.0);
  ix1 = fmin(1600.0, caja[2] + 4.0);
  iy0 = fmax(1.0, caja[1] - 4.0);
  iy1 = fmin(1200.0, caja[3] + 4.0);
  if (oy0 > oy1) {
    i = 0;
    i1 = 0;
  } else {
    i = (int)oy0 - 1;
    i1 = (int)oy1;
  }
  if (v > ox1) {
    i2 = 0;
    nAnillo_tmp = 0;
  } else {
    i2 = (int)v - 1;
    nAnillo_tmp = (int)ox1;
  }
  if (iy0 > iy1) {
    i3 = 0;
    nAnillo_tmpb_ = 0;
  } else {
    i3 = (int)iy0 - 1;
    nAnillo_tmpb_ = (int)iy1;
  }
  if (ix0 > ix1) {
    i4 = 0;
    nAnillo_tmpc_ = 0;
  } else {
    i4 = (int)ix0 - 1;
    nAnillo_tmpc_ = (int)ix1;
  }
  nAnillo_tmpd_ = i1 - i;
  nAnillo_tmp -= i2;
  nAnillo_tmpe_ = nAnillo_tmpb_ - i3;
  nAnillo_tmpb_ = nAnillo_tmpc_ - i4;
  nAnillo_tmpc_ = nAnillo_tmpd_ * nAnillo_tmp;
  nAnillo_tmpf_ = nAnillo_tmpe_ * nAnillo_tmpb_;
  nAnillo = nAnillo_tmpc_ - nAnillo_tmpf_;
  if (nAnillo <= 0) {
    v = 0.0;
  } else {
    est_emxInit_real_T(&suaveb_, 2);
    i1 = suaveb_->size[0] * suaveb_->size[1];
    suaveb_->size[0] = nAnillo_tmpd_;
    suaveb_->size[1] = nAnillo_tmp;
    est_emxEnsureCapacity_real_T(suaveb_, i1);
    suave_data = suaveb_->data;
    for (i5 = 0; i5 < nAnillo_tmp; i5++) {
      for (i6 = 0; i6 < nAnillo_tmpd_; i6++) {
        suave_data[i6 + suaveb_->size[0] * i5] =
            suave[(i + i6) + 1200 * (i2 + i5)];
      }
    }
    est_emxInit_real_T(&suavec_, 2);
    i1 = suavec_->size[0] * suavec_->size[1];
    suavec_->size[0] = nAnillo_tmpe_;
    suavec_->size[1] = nAnillo_tmpb_;
    est_emxEnsureCapacity_real_T(suavec_, i1);
    suave_data = suavec_->data;
    for (i5 = 0; i5 < nAnillo_tmpb_; i5++) {
      for (i6 = 0; i6 < nAnillo_tmpe_; i6++) {
        suave_data[i6 + suavec_->size[0] * i5] =
            suave[(i3 + i6) + 1200 * (i4 + i5)];
      }
    }
    suaved_ = *suaveb_;
    nAnillo_tmpg_ = nAnillo_tmpc_;
    suaved_.size = &nAnillo_tmpg_;
    suaved_.numDimensions = 1;
    suavee_ = *suavec_;
    nAnillo_tmph_ = nAnillo_tmpf_;
    suavee_.size = &nAnillo_tmph_;
    suavee_.numDimensions = 1;
    v = (est_sum(&suaved_) - est_sum(&suavee_)) / (double)nAnillo;
    est_emxFree_real_T(&suavec_);
    est_emxFree_real_T(&suaveb_);
  }
  return v;
}

/*
 * Arguments    : const est_emxArray_boolean_T *x
 * Return Type  : int
 */
static int est_combineVectorElements(const est_emxArray_boolean_T *x)
{
  int k;
  int vlen;
  int y;
  const bool *x_data;
  x_data = x->data;
  vlen = x->size[0];
  if (x->size[0] == 0) {
    y = 0;
  } else {
    y = x_data[0];
    for (k = 2; k <= vlen; k++) {
      y += x_data[k - 1];
    }
  }
  return y;
}

/*
 * Arguments    : const double a[1920000]
 *                const double b[9]
 *                double c[1920000]
 * Return Type  : void
 */
static void est_conv2(const double a[1920000], const double b[9],
                      double c[1920000])
{
  int i;
  int ib;
  int j;
  int jb;
  memset(&c[0], 0, 1920000U * sizeof(double));
  for (j = 0; j < 1600; j++) {
    int aColOffset;
    int jbmax;
    int jbmin;
    jbmin = (j <= 0);
    if (j + 1 < 1599) {
      jbmax = 2;
    } else {
      jbmax = 1600 - j;
    }
    aColOffset = j * 1200 - 1;
    for (jb = jbmin; jb <= jbmax; jb++) {
      int bColOffset;
      bColOffset = 8 - jb * 3;
      for (ib = 0; ib < 3; ib++) {
        double bij;
        int ia;
        int ic;
        int imax;
        int imin;
        bij = b[bColOffset - ib];
        if (ib < 1) {
          imin = 2;
          imax = 1200;
        } else {
          imin = 1;
          imax = 1201 - ib;
        }
        ic = aColOffset + imin;
        ia = (ic + (jb - 1) * 1200) + ib;
        imin = imax - imin;
        for (i = 0; i <= imin; i++) {
          imax = ic + i;
          c[imax] += bij * a[(ia + i) - 1];
        }
      }
    }
  }
}

/*
 * Arguments    : const double a[1920000]
 *                double c[1920000]
 * Return Type  : void
 */
static void est_conv2b_(const double a[1920000], double c[1920000])
{
  static const double dv[25] = {
      0.00390625, 0.015625, 0.0234375, 0.015625, 0.00390625,
      0.015625,   0.0625,   0.09375,   0.0625,   0.015625,
      0.0234375,  0.09375,  0.140625,  0.09375,  0.0234375,
      0.015625,   0.0625,   0.09375,   0.0625,   0.015625,
      0.00390625, 0.015625, 0.0234375, 0.015625, 0.00390625};
  int i;
  int ib;
  int j;
  int jb;
  memset(&c[0], 0, 1920000U * sizeof(double));
  for (j = 0; j < 1600; j++) {
    int aColOffset;
    int jbmax;
    int jbmin;
    if (j + 1 > 2) {
      jbmin = 0;
    } else {
      jbmin = 2 - j;
    }
    if (j + 1 < 1598) {
      jbmax = 4;
    } else {
      jbmax = 1601 - j;
    }
    aColOffset = j * 1200 - 1;
    for (jb = jbmin; jb <= jbmax; jb++) {
      int bColOffset;
      bColOffset = 24 - jb * 5;
      for (ib = 0; ib < 5; ib++) {
        double bij;
        int ia;
        int ic;
        int imax;
        int imin;
        bij = dv[bColOffset - ib];
        if (ib < 2) {
          imin = 3 - ib;
          imax = 1200;
        } else {
          imin = 1;
          imax = 1202 - ib;
        }
        ic = aColOffset + imin;
        ia = (ic + (jb - 2) * 1200) + ib;
        imin = imax - imin;
        for (i = 0; i <= imin; i++) {
          imax = ic + i;
          c[imax] += bij * a[(ia + i) - 2];
        }
      }
    }
  }
}

/*
 * DETECTARPIEZAS  Encuentra las piezas en el mapa de bordes y las ordena.
 *    [cajas, nPiezas] = detectarPiezas(mag, suave, p, maxPiezas)
 *      mag, suave : salidas de filtroBordes
 *      p          : parametrosPiezas()
 *      cajas(k,:) = [x0 y0 x1 y1] del contorno de la pieza k (px, base 1)
 *
 *    Orden de recorrido: se barre la imagen desde abajo (lo más cercano a
 *    las cámaras) hacia arriba; si dos piezas tienen la base casi a la misma
 *    altura (p.tolFila), primero la de la derecha.
 *
 * Arguments    : const double mag[1920000]
 *                const double suave[1920000]
 *                double cajas[64]
 *                double diag[7]
 * Return Type  : double
 */
static double est_detectarPiezas(const double mag[1920000],
                                 const double suave[1920000], double cajas[64],
                                 double diag[7])
{
  static double comp[20480];
  static double cand[16384];
  static bool bordes[1920000];
  static bool visto[1920000];
  est_emxArray_boolean_T *suavec_;
  est_emxArray_int32_T *cola;
  est_emxArray_int32_T *idxB;
  est_emxArray_real_T suaved_;
  est_emxArray_real_T *c;
  est_emxArray_real_T *r;
  est_emxArray_real_T *suaveb_;
  double y_data[4096];
  double maxMag;
  double nPiezas;
  double *c_data;
  double *r1;
  int iidx_data[4096];
  int dx;
  int dy;
  int i;
  int n;
  int nx;
  int y;
  int *cola_data;
  int *idxB_data;
  bool *suave_data;
  /*  =========================================================================
   */
  memset(&cajas[0], 0, 64U * sizeof(double));
  nPiezas = 0.0;
  for (dx = 0; dx < 7; dx++) {
    diag[dx] = 0.0;
  }
  /*  [detectadas contornos tamaño interior fondo ignorados relleno] */
  maxMag = est_maximum(mag);
  est_emxInit_int32_T(&idxB);
  est_emxInit_int32_T(&cola);
  est_emxInit_real_T(&c, 2);
  est_emxInit_real_T(&r, 2);
  est_emxInit_real_T(&suaveb_, 2);
  est_emxInit_boolean_T(&suavec_, 1);
  if (!(maxMag <= 0.0)) {
    double cnt;
    double ny;
    double qy;
    double sy;
    double uy0;
    double uy1_tmp;
    double y1b_;
    int ini;
    int j;
    int nC;
    int nK;
    int q;
    int x0;
    int x1;
    bool hubo;
    maxMag *= 0.2;
    for (dx = 0; dx < 1920000; dx++) {
      bordes[dx] = (mag[dx] > maxMag);
    }
    /*  1) Componentes conexas (8 vecinos) del mapa de bordes ------------------
     */
    /*  antes 256: con la tela real podía llenarse antes de llegar a las piezas
     */
    memset(&comp[0], 0, 20480U * sizeof(double));
    /*  [x0 y0 x1 y1 pixeles] */
    nC = 0;
    memset(&visto[0], 0, 1920000U * sizeof(bool));
    est_findHelper(bordes, idxB);
    idxB_data = idxB->data;
    j = idxB->size[0];
    q = cola->size[0];
    cola->size[0] = idxB->size[0];
    est_emxEnsureCapacity_int32_T(cola, q);
    cola_data = cola->data;
    for (dx = 0; dx < j; dx++) {
      cola_data[dx] = 0;
    }
    for (n = 0; n < j; n++) {
      if (!visto[idxB_data[n] - 1]) {
        visto[idxB_data[n] - 1] = true;
        cola_data[0] = idxB_data[n];
        ini = 1;
        maxMag = 1.0;
        q = idxB_data[n];
        nx = (int)floor(((double)q - 1.0) / 1200.0);
        sy = (double)q - (((double)nx + 1.0) - 1.0) * 1200.0;
        x0 = nx + 1;
        x1 = nx + 1;
        y1b_ = sy;
        cnt = 0.0;
        while (ini <= maxMag) {
          q = cola_data[ini - 1];
          ini++;
          y = (int)floor(((double)q - 1.0) / 1200.0) + 1;
          qy = (double)q - ((((double)y - 1.0) + 1.0) - 1.0) * 1200.0;
          cnt++;
          if (y < x0) {
            x0 = y;
          }
          if (y > x1) {
            x1 = y;
          }
          if (qy < sy) {
            sy = qy;
          }
          if (qy > y1b_) {
            y1b_ = qy;
          }
          for (dx = 0; dx < 3; dx++) {
            nx = (y + dx) - 1;
            if ((nx >= 1) && (nx <= 1600)) {
              for (dy = 0; dy < 3; dy++) {
                ny = qy + ((double)dy - 1.0);
                if (!(ny < 1.0) && !(ny > 1200.0)) {
                  q = ((nx - 1) * 1200 + (int)ny) - 1;
                  if (bordes[q] && !visto[q]) {
                    visto[q] = true;
                    maxMag++;
                    cola_data[(int)maxMag - 1] = q + 1;
                  }
                }
              }
            }
          }
        }
        /*  Lo que toca el marco de la imagen (mesa, laptop, orilla de la tela)
         */
        /*  no puede ser una pieza completa. */
        if ((x0 <= 6) || (sy <= 6.0) || (x1 >= 1595) || (y1b_ >= 1195.0)) {
          hubo = true;
        } else {
          hubo = false;
        }
        if ((cnt >= 37.5) && !hubo) {
          if (nC < 4096) {
            nC++;
            comp[nC - 1] = x0;
            comp[nC + 4095] = sy;
            comp[nC + 8191] = x1;
            comp[nC + 12287] = y1b_;
            comp[nC + 16383] = cnt;
          } else {
            diag[5]++;
          }
        }
      }
    }
    /*  2) Unir contornos que se enciman (bordes internos, contorno partido) ---
     */
    /*     Sólo si lo unido sigue teniendo tamaño de ficha: así una ficha junto
     * a */
    /*     una base (palos, placa, ArUco) no se une con ella y se pierde. */
    hubo = true;
    while (hubo) {
      hubo = false;
      for (dx = 0; dx < nC; dx++) {
        if (!(comp[dx + 16384] == 0.0)) {
          q = nC - dx;
          for (dy = 0; dy <= q - 2; dy++) {
            j = (dx + dy) + 1;
            if (!(comp[j + 16384] == 0.0)) {
              double uy1;
              double uy1_tmpb_;
              maxMag = fmin(comp[dx], comp[j]);
              sy = comp[j + 8192];
              y1b_ = comp[dx + 8192];
              cnt = fmax(y1b_, sy);
              qy = comp[dx + 4096];
              ny = comp[j + 4096];
              uy0 = fmin(qy, ny);
              uy1_tmp = comp[j + 12288];
              uy1_tmpb_ = comp[dx + 12288];
              uy1 = fmax(uy1_tmpb_, uy1_tmp);
              if (((cnt - maxMag) + 1.0 <= 280.0) &&
                  ((uy1 - uy0) + 1.0 <= 280.0) && (comp[dx] - 2.0 <= sy) &&
                  (comp[j] - 2.0 <= y1b_) && (qy - 2.0 <= uy1_tmp) &&
                  (ny - 2.0 <= uy1_tmpb_)) {
                /*  -------------------------------------------------------------------------
                 */
                comp[dx] = maxMag;
                comp[dx + 4096] = uy0;
                comp[dx + 8192] = cnt;
                comp[dx + 12288] = uy1;
                comp[dx + 16384] += comp[j + 16384];
                comp[j + 16384] = 0.0;
                hubo = true;
              }
            }
          }
        }
      }
    }
    /*  3) Filtros: tamaño, pieza clara por dentro, fondo oscuro alrededor ----
     */
    memset(&cand[0], 0, 16384U * sizeof(double));
    nK = 0;
    for (n = 0; n < nC; n++) {
      maxMag = comp[n + 16384];
      if (!(maxMag == 0.0)) {
        diag[1]++;
        ny = comp[n + 8192];
        y1b_ = comp[n];
        sy = ny - y1b_;
        uy0 = comp[n + 4096];
        uy1_tmp = comp[n + 12288];
        cnt = uy1_tmp - uy0;
        if ((maxMag < 150.0) || (sy + 1.0 < 40.0) || (sy + 1.0 > 280.0) ||
            (cnt + 1.0 < 30.0) || (cnt + 1.0 > 280.0)) {
          diag[2]++;
        } else {
          /*  Brillo medio de la mitad central de la caja. */
          maxMag = sy / 4.0;
          qy = y1b_ + maxMag;
          if (fabs(qy) < 4.503599627370496E+15) {
            if (qy >= 0.5) {
              qy = floor(qy + 0.5);
            } else if (qy > -0.5) {
              qy *= 0.0;
            } else {
              qy = ceil(qy - 0.5);
            }
          }
          y1b_ = ny - maxMag;
          if (fabs(y1b_) < 4.503599627370496E+15) {
            if (y1b_ >= 0.5) {
              y1b_ = floor(y1b_ + 0.5);
            } else if (y1b_ > -0.5) {
              y1b_ *= 0.0;
            } else {
              y1b_ = ceil(y1b_ - 0.5);
            }
          }
          maxMag = cnt / 4.0;
          sy = uy0 + maxMag;
          if (fabs(sy) < 4.503599627370496E+15) {
            if (sy >= 0.5) {
              sy = floor(sy + 0.5);
            } else if (sy > -0.5) {
              sy *= 0.0;
            } else {
              sy = ceil(sy - 0.5);
            }
          }
          maxMag = uy1_tmp - maxMag;
          if (fabs(maxMag) < 4.503599627370496E+15) {
            if (maxMag >= 0.5) {
              maxMag = floor(maxMag + 0.5);
            } else if (maxMag > -0.5) {
              maxMag *= 0.0;
            } else {
              maxMag = ceil(maxMag - 0.5);
            }
          }
          if (y1b_ < qy) {
            y1b_ = qy;
          }
          if (maxMag < sy) {
            maxMag = sy;
          }
          if (sy > maxMag) {
            y = 0;
            q = 0;
          } else {
            y = (int)sy - 1;
            q = (int)maxMag;
          }
          if (qy > y1b_) {
            x0 = 0;
            nx = 0;
          } else {
            x0 = (int)qy - 1;
            nx = (int)y1b_;
          }
          x1 = q - y;
          q = suaveb_->size[0] * suaveb_->size[1];
          suaveb_->size[0] = x1;
          nx -= x0;
          suaveb_->size[1] = nx;
          est_emxEnsureCapacity_real_T(suaveb_, q);
          c_data = suaveb_->data;
          for (dx = 0; dx < nx; dx++) {
            for (dy = 0; dy < x1; dy++) {
              c_data[dy + suaveb_->size[0] * dx] =
                  suave[(y + dy) + 1200 * (x0 + dx)];
            }
          }
          q = x1 * nx;
          suaved_ = *suaveb_;
          i = q;
          suaved_.size = &i;
          suaved_.numDimensions = 1;
          if (est_sum(&suaved_) / (double)q < 0.6) {
            diag[3]++;
          } else {
            double compb_[4];
            maxMag = comp[n];
            compb_[0] = maxMag;
            compb_[1] = uy0;
            compb_[2] = ny;
            compb_[3] = uy1_tmp;
            if (est_brilloAnillo(suave, compb_) > 0.35) {
              diag[4]++;
            } else {
              /*  Fracción de la caja con brillo > umbral (una ficha la llena
               * casi toda). */
              if (uy0 > uy1_tmp) {
                x1 = 0;
                q = 0;
              } else {
                x1 = (int)uy0 - 1;
                q = (int)uy1_tmp;
              }
              if (maxMag > ny) {
                x0 = 0;
                nx = 0;
              } else {
                x0 = (int)maxMag - 1;
                nx = (int)ny;
              }
              y = q - x1;
              q = suaveb_->size[0] * suaveb_->size[1];
              suaveb_->size[0] = y;
              nx -= x0;
              suaveb_->size[1] = nx;
              est_emxEnsureCapacity_real_T(suaveb_, q);
              c_data = suaveb_->data;
              for (dx = 0; dx < nx; dx++) {
                for (dy = 0; dy < y; dy++) {
                  c_data[dy + suaveb_->size[0] * dx] =
                      suave[(x1 + dy) + 1200 * (x0 + dx)];
                }
              }
              nx *= y;
              q = suavec_->size[0];
              suavec_->size[0] = nx;
              est_emxEnsureCapacity_boolean_T(suavec_, q);
              suave_data = suavec_->data;
              for (dx = 0; dx < nx; dx++) {
                suave_data[dx] = (c_data[dx] > 0.55);
              }
              if ((double)est_combineVectorElements(suavec_) / (double)nx <
                  0.6) {
                diag[6]++;
              } else {
                nK++;
                cand[nK - 1] = comp[n];
                cand[nK + 4095] = uy0;
                cand[nK + 8191] = ny;
                cand[nK + 12287] = uy1_tmp;
              }
            }
          }
        }
      }
    }
    if (nK != 0) {
      /*  4) Orden: base más abajo primero; misma fila -> de derecha a izquierda
       * -- */
      nx = nK;
      if (nK - 1 >= 0) {
        memcpy(&y_data[0], &cand[12288], (unsigned int)nK * sizeof(double));
      }
      x0 = est_sort(y_data, &nx, iidx_data);
      q = c->size[0] * c->size[1];
      c->size[0] = x0;
      c->size[1] = 4;
      est_emxEnsureCapacity_real_T(c, q);
      c_data = c->data;
      for (dx = 0; dx < 4; dx++) {
        for (dy = 0; dy < x0; dy++) {
          c_data[dy + c->size[0] * dx] = cand[(iidx_data[dy] + (dx << 12)) - 1];
        }
      }
      for (y = 1; y <= nK; y = j + 1) {
        j = y;
        while ((j < nK) &&
               (c_data[(y + c->size[0] * 3) - 1] - c_data[j + c->size[0] * 3] <=
                15.0)) {
          j++;
        }
        if (j > y) {
          if (y > j) {
            ini = 0;
            q = -1;
          } else {
            ini = y - 1;
            q = j - 1;
          }
          q -= ini;
          nx = q + 1;
          for (dx = 0; dx <= q; dx++) {
            x1 = ini + dx;
            y_data[dx] = (c_data[x1] + c_data[x1 + c->size[0] * 2]) / 2.0;
          }
          x0 = est_sort(y_data, &nx, iidx_data);
          if (y > j) {
            x1 = 0;
            nx = 0;
          } else {
            x1 = y - 1;
            nx = j;
          }
          q = r->size[0] * r->size[1];
          r->size[0] = x0;
          r->size[1] = 4;
          est_emxEnsureCapacity_real_T(r, q);
          r1 = r->data;
          for (dx = 0; dx < 4; dx++) {
            for (dy = 0; dy < x0; dy++) {
              r1[dy + r->size[0] * dx] =
                  c_data[((ini + iidx_data[dy]) + c->size[0] * dx) - 1];
            }
          }
          q = nx - x1;
          for (dx = 0; dx < 4; dx++) {
            for (dy = 0; dy < q; dy++) {
              c_data[(x1 + dy) + c->size[0] * dx] = r1[dy + r->size[0] * dx];
            }
          }
        }
      }
      nPiezas = fmin(nK, 16.0);
      q = (int)nPiezas;
      for (dx = 0; dx < 4; dx++) {
        for (dy = 0; dy < q; dy++) {
          cajas[dy + (dx << 4)] = c_data[dy + c->size[0] * dx];
        }
      }
      diag[0] = nPiezas;
    }
  }
  est_emxFree_boolean_T(&suavec_);
  est_emxFree_real_T(&suaveb_);
  est_emxFree_real_T(&r);
  est_emxFree_real_T(&c);
  est_emxFree_int32_T(&cola);
  est_emxFree_int32_T(&idxB);
  return nPiezas;
}

/*
 * FILTROBORDES  Resalta los bordes de las piezas con kernels de convolución.
 *    [mag, suave] = filtroBordes(gris)
 *      gris  : imagen en escala de grises, double en [0, 1]
 *      mag   : magnitud del gradiente (Sobel); grande donde hay borde
 *      suave : imagen suavizada (quita el ruido de la tela antes del Sobel)
 *
 *    1) Kernel gaussiano 5x5 (binomial) para quitar polvo y textura.
 *    2) Kernels de Sobel en x y en y.
 *    3) Magnitud = sqrt(gx^2 + gy^2).
 *
 * Arguments    : const double gris[1920000]
 *                double mag[1920000]
 *                double suave[1920000]
 * Return Type  : void
 */
static void est_filtroBordes(const double gris[1920000], double mag[1920000],
                             double suave[1920000])
{
  static const double dv[9] = {-0.125, -0.25, -0.125, 0.0,  0.0,
                               0.0,    0.125, 0.25,   0.125};
  static const double dv1[9] = {-0.125, 0.0,    0.125, -0.25, 0.0,
                                0.25,   -0.125, 0.0,   0.125};
  static double gx[1920000];
  static double gy[1920000];
  int k;
  /*  =========================================================================
   */
  /*  5x5, suma 1 */
  est_conv2b_(gris, suave);
  /*  Sobel horizontal */
  /*  Sobel vertical */
  est_conv2(suave, dv, gx);
  est_conv2(suave, dv1, gy);
  for (k = 0; k < 1920000; k++) {
    double d;
    double d1;
    d = gx[k];
    d1 = gy[k];
    d1 *= d1;
    gx[k] = d1;
    mag[k] = sqrt(d * d + d1);
  }
  /*  conv2 rellena con ceros fuera de la imagen: eso crea bordes falsos en el
   */
  /*  marco. Se borran 4 px del marco. */
  for (k = 0; k < 1600; k++) {
    mag[1200 * k] = 0.0;
    mag[1200 * k + 1196] = 0.0;
    mag[1200 * k + 1] = 0.0;
    mag[1200 * k + 1197] = 0.0;
    mag[1200 * k + 2] = 0.0;
    mag[1200 * k + 1198] = 0.0;
    mag[1200 * k + 3] = 0.0;
    mag[1200 * k + 1199] = 0.0;
  }
  for (k = 0; k < 1200; k++) {
    mag[k] = 0.0;
    mag[k + 1915200] = 0.0;
    mag[k + 1200] = 0.0;
    mag[k + 1916400] = 0.0;
    mag[k + 2400] = 0.0;
    mag[k + 1917600] = 0.0;
    mag[k + 3600] = 0.0;
    mag[k + 1918800] = 0.0;
  }
}

/*
 * Arguments    : const bool x[1920000]
 *                est_emxArray_int32_T *i
 * Return Type  : void
 */
static void est_findHelper(const bool x[1920000], est_emxArray_int32_T *i)
{
  int idx;
  int ii;
  int *i_data;
  idx = 0;
  ii = i->size[0];
  i->size[0] = 1920000;
  est_emxEnsureCapacity_int32_T(i, ii);
  i_data = i->data;
  ii = 0;
  while (ii < 1920000) {
    if (x[ii]) {
      idx++;
      i_data[idx - 1] = ii + 1;
      if (idx >= 1920000) {
        break;
      } else {
        ii++;
      }
    } else {
      ii++;
    }
  }
  ii = i->size[0];
  if (idx < 1) {
    i->size[0] = 0;
  } else {
    i->size[0] = idx;
  }
  est_emxEnsureCapacity_int32_T(i, ii);
}

/*
 * Arguments    : const double x[1920000]
 * Return Type  : double
 */
static double est_maximum(const double x[1920000])
{
  double ex;
  int idx;
  int kb_;
  if (!rtIsNaN(x[0])) {
    idx = 1;
  } else {
    int k;
    idx = 0;
    k = 2;
    while (k < 1920001) {
      if (!rtIsNaN(x[k - 1])) {
        idx = k;
        break;
      } else {
        k++;
      }
    }
  }
  if (idx == 0) {
    ex = x[0];
  } else {
    ex = x[idx - 1];
    for (kb_ = idx + 1; kb_ < 1920001; kb_++) {
      double d;
      d = x[kb_ - 1];
      if (ex < d) {
        ex = d;
      }
    }
  }
  return ex;
}

/*
 * Arguments    : const double x_data[]
 *                int x_size
 * Return Type  : double
 */
static double est_median(const double x_data[], int x_size)
{
  double a__4_data[5600];
  double y;
  int j2;
  int j2b_;
  int j3;
  if (x_size == 0) {
    y = rtNaN;
  } else if (x_size <= 4) {
    if (x_size == 1) {
      y = x_data[0];
    } else if (x_size == 2) {
      if (rtIsInf(x_data[0])) {
        y = (x_data[0] + x_data[1]) / 2.0;
      } else {
        y = x_data[0] + (x_data[1] - x_data[0]) / 2.0;
      }
    } else if (x_size == 3) {
      if (x_data[0] < x_data[1]) {
        if (x_data[1] < x_data[2]) {
          j2 = 1;
        } else if (x_data[0] < x_data[2]) {
          j2 = 2;
        } else {
          j2 = 0;
        }
      } else if (x_data[0] < x_data[2]) {
        j2 = 0;
      } else if (x_data[1] < x_data[2]) {
        j2 = 2;
      } else {
        j2 = 1;
      }
      y = x_data[j2];
    } else {
      if (x_data[0] < x_data[1]) {
        if (x_data[1] < x_data[2]) {
          j2 = 0;
          j2b_ = 1;
          j3 = 2;
        } else if (x_data[0] < x_data[2]) {
          j2 = 0;
          j2b_ = 2;
          j3 = 1;
        } else {
          j2 = 2;
          j2b_ = 0;
          j3 = 1;
        }
      } else if (x_data[0] < x_data[2]) {
        j2 = 1;
        j2b_ = 0;
        j3 = 2;
      } else if (x_data[1] < x_data[2]) {
        j2 = 1;
        j2b_ = 2;
        j3 = 0;
      } else {
        j2 = 2;
        j2b_ = 1;
        j3 = 0;
      }
      if (x_data[j2] < x_data[3]) {
        if (x_data[3] < x_data[j3]) {
          if (rtIsInf(x_data[j2b_])) {
            y = (x_data[j2b_] + x_data[3]) / 2.0;
          } else {
            y = x_data[j2b_] + (x_data[3] - x_data[j2b_]) / 2.0;
          }
        } else if (rtIsInf(x_data[j2b_])) {
          y = (x_data[j2b_] + x_data[j3]) / 2.0;
        } else {
          y = x_data[j2b_] + (x_data[j3] - x_data[j2b_]) / 2.0;
        }
      } else if (rtIsInf(x_data[j2])) {
        y = (x_data[j2] + x_data[j2b_]) / 2.0;
      } else {
        y = x_data[j2] + (x_data[j2b_] - x_data[j2]) / 2.0;
      }
    }
  } else {
    int midm1;
    midm1 = x_size >> 1;
    if (((unsigned int)x_size & 1U) == 0U) {
      memcpy(&a__4_data[0], &x_data[0], (unsigned int)x_size * sizeof(double));
      y = est_quickselect(a__4_data, midm1 + 1, x_size, &j2, &j3);
      if (midm1 < j2) {
        double b;
        b = est_quickselect(a__4_data, midm1, j3 - 1, &j2, &j2b_);
        if (rtIsInf(y)) {
          y = (y + b) / 2.0;
        } else {
          y += (b - y) / 2.0;
        }
      }
    } else {
      memcpy(&a__4_data[0], &x_data[0], (unsigned int)x_size * sizeof(double));
      y = est_quickselect(a__4_data, midm1 + 1, x_size, &j2, &j2b_);
    }
  }
  return y;
}

/*
 * MEDIRPIEZA  Recorta la ROI de una pieza y mide su silueta.
 *    [med, rIzq, rDer] = medirPieza(suave, caja, p, nZ)
 *      suave : imagen suavizada (salida de filtroBordes)
 *      caja  : [x0 y0 x1 y1] de detectarPiezas
 *      nZ    : número de alturas a muestrear para la reconstrucción
 *
 *    med = [x0 y0 x1 y1 cx cy ancho alto b HD xa ya xb yb]  (coordenadas de la
 * imagen) x0..y1 : bordes de la pieza (izquierdo, superior, derecho, inferior)
 *      cx, cy : centro = (borde1 + borde2) / 2
 *      ancho  : píxeles de borde izquierdo a borde derecho
 *      alto   : píxeles contados en la columna central, del borde de abajo
 *               al borde de arriba
 *      b      : eje menor de la elipse de la cara (por la inclinación)
 *      HD     : altura real estimada / diámetro
 *      xa, ya : centro de la elipse de la cara de arriba
 *      xb, yb : centro de la elipse de la cara de abajo (apoyada en la mesa)
 *
 *    rIzq, rDer : radio (en unidades del diámetro) de la mitad izquierda y
 *                 de la mitad derecha, a nZ alturas de la pared lateral,
 *                 de abajo (z = 0) hacia arriba (z = HD).
 *
 * Arguments    : const double suave[1920000]
 *                const double caja[4]
 *                double med[14]
 *                double rIzq[25]
 *                double rDer[25]
 * Return Type  : void
 */
static void est_medirPieza(const double suave[1920000], const double caja[4],
                           double med[14], double rIzq[25], double rDer[25])
{
  est_emxArray_boolean_T *M;
  est_emxArray_real_T *suaveb_;
  est_emxArray_real_T *v;
  double w_data[1200];
  double xl_data[1200];
  double xr_data[1200];
  double aB;
  double aT;
  double bC;
  double rx0;
  double rx1;
  double ry0;
  double ry1;
  double xcB;
  double xcT;
  double ycB;
  double ycT;
  double *suave_data;
  double *v_data;
  int i;
  int ini;
  int loop_ub;
  int mejor;
  int nPl;
  int r;
  int s;
  short bufL_data[1200];
  short bufR_data[1200];
  bool okB;
  bool okT;
  bool *M_data;
  /*  =========================================================================
   */
  memset(&med[0], 0, 14U * sizeof(double));
  memset(&rIzq[0], 0, 25U * sizeof(double));
  memset(&rDer[0], 0, 25U * sizeof(double));
  /*  ---- ROI: la caja del contorno + un margen
   * -------------------------------- */
  ry1 = caja[0] - 12.0;
  if (fabs(caja[0] - 12.0) < 4.503599627370496E+15) {
    if (caja[0] - 12.0 >= 0.5) {
      ry1 = floor((caja[0] - 12.0) + 0.5);
    } else if (caja[0] - 12.0 > -0.5) {
      ry1 = (caja[0] - 12.0) * 0.0;
    } else {
      ry1 = ceil((caja[0] - 12.0) - 0.5);
    }
  }
  rx0 = fmax(1.0, ry1);
  ry1 = caja[2] + 12.0;
  if (fabs(caja[2] + 12.0) < 4.503599627370496E+15) {
    if (caja[2] + 12.0 >= 0.5) {
      ry1 = floor((caja[2] + 12.0) + 0.5);
    } else if (caja[2] + 12.0 > -0.5) {
      ry1 = (caja[2] + 12.0) * 0.0;
    } else {
      ry1 = ceil((caja[2] + 12.0) - 0.5);
    }
  }
  rx1 = fmin(1600.0, ry1);
  ry1 = caja[1] - 12.0;
  if (fabs(caja[1] - 12.0) < 4.503599627370496E+15) {
    if (caja[1] - 12.0 >= 0.5) {
      ry1 = floor((caja[1] - 12.0) + 0.5);
    } else if (caja[1] - 12.0 > -0.5) {
      ry1 = (caja[1] - 12.0) * 0.0;
    } else {
      ry1 = ceil((caja[1] - 12.0) - 0.5);
    }
  }
  ry0 = fmax(1.0, ry1);
  ry1 = caja[3] + 12.0;
  if (fabs(caja[3] + 12.0) < 4.503599627370496E+15) {
    if (caja[3] + 12.0 >= 0.5) {
      ry1 = floor((caja[3] + 12.0) + 0.5);
    } else if (caja[3] + 12.0 > -0.5) {
      ry1 = (caja[3] + 12.0) * 0.0;
    } else {
      ry1 = ceil((caja[3] + 12.0) - 0.5);
    }
  }
  ry1 = fmin(1200.0, ry1);
  if (ry0 > ry1) {
    nPl = 0;
    mejor = 0;
  } else {
    nPl = (int)ry0 - 1;
    mejor = (int)ry1;
  }
  if (rx0 > rx1) {
    s = 0;
    ini = 0;
  } else {
    s = (int)rx0 - 1;
    ini = (int)rx1;
  }
  loop_ub = mejor - nPl;
  est_emxInit_real_T(&v, 1);
  est_emxInit_boolean_T(&M, 2);
  est_emxInit_real_T(&suaveb_, 2);
  if (loop_ub >= 3) {
    int loop_ubb_;
    loop_ubb_ = ini - s;
    if (loop_ubb_ >= 3) {
      double marco_data[5600];
      bool w_datab_[1200];
      /*  ---- Silueta: umbral a la mitad entre el fondo y la pieza
       * ---------------- */
      for (r = 0; r < loop_ubb_; r++) {
        mejor = 1200 * (s + r);
        marco_data[r] = suave[nPl + mejor];
        marco_data[r + loop_ubb_] = suave[((nPl + loop_ub) + mejor) - 1];
      }
      for (r = 0; r < loop_ub; r++) {
        marco_data[(r + loop_ubb_) + loop_ubb_] = suave[(nPl + r) + 1200 * s];
      }
      for (r = 0; r < loop_ub; r++) {
        marco_data[((r + loop_ubb_) + loop_ubb_) + loop_ub] =
            suave[(nPl + r) + 1200 * ((s + loop_ubb_) - 1)];
      }
      mejor = suaveb_->size[0] * suaveb_->size[1];
      suaveb_->size[0] = loop_ub;
      suaveb_->size[1] = loop_ubb_;
      est_emxEnsureCapacity_real_T(suaveb_, mejor);
      suave_data = suaveb_->data;
      for (r = 0; r < loop_ubb_; r++) {
        for (i = 0; i < loop_ub; i++) {
          suave_data[i + suaveb_->size[0] * r] =
              suave[(nPl + i) + 1200 * (s + r)];
        }
      }
      mejor = loop_ub * loop_ubb_;
      ini = v->size[0];
      v->size[0] = mejor;
      est_emxEnsureCapacity_real_T(v, ini);
      v_data = v->data;
      for (r = 0; r < mejor; r++) {
        v_data[r] = suave_data[r];
      }
      est_sortb_(v);
      v_data = v->data;
      ry1 = 0.9 * (double)v->size[0];
      if (ry1 >= 0.5) {
        ry1 = floor(ry1 + 0.5);
      } else if (ry1 > -0.5) {
        ry1 *= 0.0;
      } else {
        ry1 = ceil(ry1 - 0.5);
      }
      ry1 = 0.5 * (est_median(marco_data,
                              ((loop_ubb_ + loop_ubb_) + loop_ub) + loop_ub) +
                   v_data[(int)fmax(1.0, ry1) - 1]);
      mejor = M->size[0] * M->size[1];
      M->size[0] = loop_ub;
      M->size[1] = loop_ubb_;
      est_emxEnsureCapacity_boolean_T(M, mejor);
      M_data = M->data;
      for (r = 0; r < loop_ubb_; r++) {
        for (i = 0; i < loop_ub; i++) {
          M_data[i + M->size[0] * r] =
              (suave[(nPl + i) + 1200 * (s + r)] > ry1);
        }
      }
      /*  ---- Bordes izquierdo y derecho en cada renglón
       * --------------------------- */
      memset(&xl_data[0], 0, (unsigned int)loop_ub * sizeof(double));
      memset(&xr_data[0], 0, (unsigned int)loop_ub * sizeof(double));
      memset(&w_data[0], 0, (unsigned int)loop_ub * sizeof(double));
      for (r = 0; r < loop_ub; r++) {
        int e;
        /* TRAMOPRINCIPAL  Tramo más largo de valores verdaderos en el vector v,
         */
        /*    extendido sobre huecos de hasta 'hueco' elementos (sombras
         * pequeñas, */
        /*    el perno de la pieza). Devuelve s = 0 si no hay ninguno. */
        /*  -------------------------------------------------------------------------
         */
        s = 0;
        e = 0;
        mejor = 0;
        ini = 0;
        for (i = 0; i < loop_ubb_; i++) {
          if (M_data[r + M->size[0] * i]) {
            if (ini == 0) {
              ini = i + 1;
            }
            nPl = (i - ini) + 2;
            if (nPl > mejor) {
              mejor = nPl;
              s = ini;
              e = i + 1;
            }
          } else {
            ini = 0;
          }
        }
        if (mejor != 0) {
          mejor = s - 1;
          ini = 0;
          while ((mejor >= 1) && (ini <= 6)) {
            if (M_data[r + M->size[0] * (mejor - 1)]) {
              s = mejor;
              ini = 0;
            } else {
              ini++;
            }
            mejor--;
          }
          mejor = e + 1;
          ini = 0;
          while ((mejor <= M->size[1]) && (ini <= 6)) {
            if (M_data[r + M->size[0] * (mejor - 1)]) {
              e = mejor;
              ini = 0;
            } else {
              ini++;
            }
            mejor++;
          }
        }
        if (s > 0) {
          xl_data[r] = s;
          xr_data[r] = e;
          w_data[r] = (double)(e - s) + 1.0;
        }
      }
      for (r = 0; r < loop_ub; r++) {
        w_datab_[r] = (w_data[r] >= 2.0);
      }
      aT = est_tramoPrincipal(w_datab_, loop_ub, &rx1);
      /*  renglones de la pieza */
      if (!(aT == 0.0)) {
        double Wp;
        /*  Ancho de la pared: percentil 90 de los anchos (así una fibra o una
         * mota */
        /*  de polvo pegada a la pieza en pocos renglones no lo infla). */
        if (aT > rx1) {
          nPl = 0;
          mejor = 0;
        } else {
          nPl = (int)aT - 1;
          mejor = (int)rx1;
        }
        ini = mejor - nPl;
        mejor = v->size[0];
        v->size[0] = ini;
        est_emxEnsureCapacity_real_T(v, mejor);
        v_data = v->data;
        for (r = 0; r < ini; r++) {
          v_data[r] = w_data[nPl + r];
        }
        est_sortb_(v);
        v_data = v->data;
        ry1 = 0.9 * (double)v->size[0];
        if (ry1 >= 0.5) {
          ry1 = floor(ry1 + 0.5);
        } else if (ry1 > -0.5) {
          ry1 *= 0.0;
        } else {
          ry1 = ceil(ry1 - 0.5);
        }
        Wp = v_data[(int)fmax(1.0, ry1) - 1];
        /*  Bordes izquierdo y derecho: mediana sobre los renglones de ancho
         * completo */
        memset(&bufL_data[0], 0, (unsigned int)loop_ub * sizeof(short));
        memset(&bufR_data[0], 0, (unsigned int)loop_ub * sizeof(short));
        nPl = -1;
        mejor = (int)(rx1 + (1.0 - aT));
        for (r = 0; r < mejor; r++) {
          ini = (int)(aT + (double)r) - 1;
          ry1 = w_data[ini];
          if ((ry1 >= 0.95 * Wp) && (ry1 <= 1.05 * Wp)) {
            nPl++;
            bufL_data[nPl] = (short)xl_data[ini];
            bufR_data[nPl] = (short)xr_data[ini];
          }
        }
        if (nPl + 1 != 0) {
          double bufL_datab_[1200];
          double ancho;
          double xL;
          double xR;
          for (r = 0; r <= nPl; r++) {
            bufL_datab_[r] = bufL_data[r];
          }
          xL = est_median(bufL_datab_, nPl + 1);
          for (r = 0; r <= nPl; r++) {
            bufL_datab_[r] = bufR_data[r];
          }
          xR = est_median(bufL_datab_, nPl + 1);
          ancho = (xR - xL) + 1.0;
          if (!(ancho < 3.0)) {
            double L;
            double alto;
            double b;
            double cosInc;
            double cxR;
            double sen;
            double tC;
            /*  ---- Centro (división entre dos) y alto en la columna central
             * ----------- */
            cxR = (xL + xR) / 2.0;
            ry1 = cxR;
            if (fabs(cxR) < 4.503599627370496E+15) {
              if (cxR >= 0.5) {
                ry1 = floor(cxR + 0.5);
              } else if (cxR > -0.5) {
                ry1 = cxR * 0.0;
              } else {
                ry1 = ceil(cxR - 0.5);
              }
            }
            mejor = (int)fmin(fmax(ry1, 1.0), ((double)loop_ubb_ - 1.0) + 1.0);
            for (r = 0; r < loop_ub; r++) {
              w_datab_[r] = M_data[r + M->size[0] * (mejor - 1)];
            }
            tC = est_tramoPrincipal(w_datab_, loop_ub, &bC);
            if (tC == 0.0) {
              tC = aT;
              bC = rx1;
            }
            alto = (bC - tC) + 1.0;
            /*  ---- Elipses de la cara de arriba y de la cara de abajo
             * ------------------ */
            /*  Arriba y abajo la silueta es media elipse. Con t = renglones
             * desde la */
            /*  punta, el ancho cumple  w(t)^2 = C + A*t + B*t^2  (una
             * parábola): */
            /*      centro de la elipse  tc   = -A / (2B) */
            /*      ancho máximo^2       wm2  = C - A^2 / (4B)      (= (2a)^2)
             */
            /*      semieje vertical     beta = sqrt(wm2 / -B) */
            /*  Se ajusta cada cara por separado con mínimos cuadrados; así no
             * le afecta */
            /*  el perno de arriba ni que la pieza se vea inclinada por la
             * perspectiva. */
            rx1 = est_ajustarElipse(w_data, loop_ub, xl_data, xr_data, tC, bC,
                                    Wp, &aT, &xcT, &ycT, &okT);
            ry1 = est_ajustarElipse(w_data, loop_ub, xl_data, xr_data, bC, tC,
                                    Wp, &aB, &xcB, &ycB, &okB);
            if (okT && !okB) {
              ry1 = rx1;
              aB = aT;
              xcB = cxR;
              ycB = bC - rx1;
            } else if (okB && !okT) {
              rx1 = ry1;
              aT = aB;
              xcT = cxR;
              ycT = tC + ry1;
            } else if (!okT && !okB) {
              rx1 = 0.0;
              ry1 = 0.0;
              aT = ancho / 2.0;
              aB = aT;
              xcT = cxR;
              xcB = cxR;
              ycT = tC;
              ycB = bC;
            }
            b = fmin(rx1 + ry1, alto);
            /*  eje menor de la elipse (px) */
            aT += aB;
            /*  diámetro de la pieza en la imagen (px) */
            if (aT < 1.0) {
              aT = ancho;
            }
            /*  ---- Altura real / diámetro
             * ---------------------------------------------- */
            /*  sin(theta) = b / diam  (theta = ángulo de la cámara sobre la
             * mesa) */
            /*  el eje de la pieza (de centro de elipse a centro de elipse) se
             * ve */
            /*  acortado por cos(theta) */
            /*  centro de la elipse de arriba */
            /*  centro de la elipse de abajo */
            aB = fmax(ycB - ycT, 0.0);
            Wp = xcT - xcB;
            L = sqrt(Wp * Wp + aB * aB);
            /*  largo del eje en la imagen */
            sen = fmin(b / aT, 0.99);
            cosInc = 1.0;
            /*  inclinación del eje en la foto */
            if (L > 0.0) {
              cosInc = aB / L;
            }
            /*  ---- Perfil de cada mitad sobre la pared lateral
             * ------------------------- */
            /*  La pieza se divide por su eje: la mitad izquierda va de la
             * orilla */
            /*  izquierda al eje y la derecha del eje a la orilla derecha. */
            for (r = 0; r < 25; r++) {
              ry1 = ycB - (((double)r + 1.0) - 1.0) / 24.0 * aB;
              if (fabs(ry1) < 4.503599627370496E+15) {
                if (ry1 >= 0.5) {
                  ry1 = floor(ry1 + 0.5);
                } else if (ry1 > -0.5) {
                  ry1 *= 0.0;
                } else {
                  ry1 = ceil(ry1 - 0.5);
                }
              }
              ry1 = fmin(fmax(ry1, tC), bC);
              if (w_data[(int)ry1 - 1] > 0.0) {
                if (aB > 0.0) {
                  rx1 = xcB + (ycB - ry1) / aB * Wp;
                  /*  eje en ese renglón */
                } else {
                  rx1 = xcB;
                }
                rIzq[r] = ((rx1 - xl_data[(int)ry1 - 1]) + 0.5) * cosInc / aT;
                rDer[r] = ((xr_data[(int)ry1 - 1] - rx1) + 0.5) * cosInc / aT;
              }
            }
            /*  ---- A coordenadas de la imagen completa
             * --------------------------------- */
            med[0] = (rx0 - 1.0) + xL;
            med[1] = (ry0 - 1.0) + tC;
            med[2] = (rx0 - 1.0) + xR;
            med[3] = (ry0 - 1.0) + bC;
            med[4] = (rx0 - 1.0) + cxR;
            med[5] = (ry0 - 1.0) + (tC + bC) / 2.0;
            med[6] = ancho;
            med[7] = alto;
            med[8] = b;
            med[9] = L / (aT * sqrt(1.0 - sen * sen));
            med[10] = (rx0 - 1.0) + xcT;
            med[11] = (ry0 - 1.0) + ycT;
            med[12] = (rx0 - 1.0) + xcB;
            med[13] = (ry0 - 1.0) + ycB;
          }
        }
      }
    }
  }
  est_emxFree_real_T(&suaveb_);
  est_emxFree_boolean_T(&M);
  est_emxFree_real_T(&v);
}

/*
 * Arguments    : int idx_data[]
 *                double x_data[]
 *                int offset
 *                int np
 *                int nq
 *                int iwork_data[]
 *                double xwork_data[]
 * Return Type  : void
 */
static void est_merge(int idx_data[], double x_data[], int offset, int np,
                      int nq, int iwork_data[], double xwork_data[])
{
  int j;
  if (nq != 0) {
    int iout;
    int n;
    int p;
    int q;
    n = np + nq;
    for (j = 0; j < n; j++) {
      q = offset + j;
      iwork_data[j] = idx_data[q];
      xwork_data[j] = x_data[q];
    }
    p = 0;
    q = np;
    iout = offset - 1;
    int exitg1;
    do {
      exitg1 = 0;
      iout++;
      if (xwork_data[p] >= xwork_data[q]) {
        idx_data[iout] = iwork_data[p];
        x_data[iout] = xwork_data[p];
        if (p + 1 < np) {
          p++;
        } else {
          exitg1 = 1;
        }
      } else {
        idx_data[iout] = iwork_data[q];
        x_data[iout] = xwork_data[q];
        if (q + 1 < n) {
          q++;
        } else {
          q = iout - p;
          for (j = p + 1; j <= np; j++) {
            iout = q + j;
            idx_data[iout] = iwork_data[j - 1];
            x_data[iout] = xwork_data[j - 1];
          }
          exitg1 = 1;
        }
      }
    } while (exitg1 == 0);
  }
}

/*
 * Arguments    : int idx_data[]
 *                double x_data[]
 *                int offset
 *                int n
 *                int preSortLevel
 *                int iwork_data[]
 *                double xwork_data[]
 * Return Type  : void
 */
static void est_merge_block(int idx_data[], double x_data[], int offset, int n,
                            int preSortLevel, int iwork_data[],
                            double xwork_data[])
{
  int bLen;
  int k;
  int nPairs;
  nPairs = n >> preSortLevel;
  bLen = 1 << preSortLevel;
  while (nPairs > 1) {
    int tailOffset;
    if (((unsigned int)nPairs & 1U) != 0U) {
      int nTail;
      nPairs--;
      tailOffset = bLen * nPairs;
      nTail = n - tailOffset;
      if (nTail > bLen) {
        est_merge(idx_data, x_data, offset + tailOffset, bLen, nTail - bLen,
                  iwork_data, xwork_data);
      }
    }
    tailOffset = bLen << 1;
    nPairs >>= 1;
    for (k = 0; k < nPairs; k++) {
      est_merge(idx_data, x_data, offset + k * tailOffset, bLen, bLen,
                iwork_data, xwork_data);
    }
    bLen = tailOffset;
  }
  if (n > bLen) {
    est_merge(idx_data, x_data, offset, bLen, n - bLen, iwork_data, xwork_data);
  }
}

/*
 * Arguments    : est_emxArray_int32_T *idx
 *                est_emxArray_real_T *x
 *                int offset
 *                int n
 *                int preSortLevel
 *                est_emxArray_int32_T *iwork
 *                est_emxArray_real_T *xwork
 * Return Type  : void
 */
static void est_merge_blockb_(est_emxArray_int32_T *idx, est_emxArray_real_T *x,
                              int offset, int n, int preSortLevel,
                              est_emxArray_int32_T *iwork,
                              est_emxArray_real_T *xwork)
{
  int bLen;
  int k;
  int nPairs;
  nPairs = n >> preSortLevel;
  bLen = 1 << preSortLevel;
  while (nPairs > 1) {
    int tailOffset;
    if (((unsigned int)nPairs & 1U) != 0U) {
      int nTail;
      nPairs--;
      tailOffset = bLen * nPairs;
      nTail = n - tailOffset;
      if (nTail > bLen) {
        est_mergeb_(idx, x, offset + tailOffset, bLen, nTail - bLen, iwork,
                    xwork);
      }
    }
    tailOffset = bLen << 1;
    nPairs >>= 1;
    for (k = 0; k < nPairs; k++) {
      est_mergeb_(idx, x, offset + k * tailOffset, bLen, bLen, iwork, xwork);
    }
    bLen = tailOffset;
  }
  if (n > bLen) {
    est_mergeb_(idx, x, offset, bLen, n - bLen, iwork, xwork);
  }
}

/*
 * Arguments    : est_emxArray_int32_T *idx
 *                est_emxArray_real_T *x
 *                int offset
 * Return Type  : void
 */
static void est_merge_pow2_block(est_emxArray_int32_T *idx,
                                 est_emxArray_real_T *x, int offset)
{
  double xwork[256];
  double *x_data;
  int iwork[256];
  int b;
  int j;
  int k;
  int *idx_data;
  x_data = x->data;
  idx_data = idx->data;
  for (b = 0; b < 6; b++) {
    int bLen;
    int bLen2;
    int nPairs;
    bLen = 1 << (b + 2);
    bLen2 = bLen << 1;
    nPairs = 256 >> (b + 3);
    for (k = 0; k < nPairs; k++) {
      int blockOffset;
      int iout;
      int p;
      int q;
      blockOffset = offset + k * bLen2;
      for (j = 0; j < bLen2; j++) {
        iout = blockOffset + j;
        iwork[j] = idx_data[iout];
        xwork[j] = x_data[iout];
      }
      p = 0;
      q = bLen;
      iout = blockOffset - 1;
      int exitg1;
      do {
        exitg1 = 0;
        iout++;
        if (xwork[p] <= xwork[q]) {
          idx_data[iout] = iwork[p];
          x_data[iout] = xwork[p];
          if (p + 1 < bLen) {
            p++;
          } else {
            exitg1 = 1;
          }
        } else {
          idx_data[iout] = iwork[q];
          x_data[iout] = xwork[q];
          if (q + 1 < bLen2) {
            q++;
          } else {
            iout -= p;
            for (j = p + 1; j <= bLen; j++) {
              q = iout + j;
              idx_data[q] = iwork[j - 1];
              x_data[q] = xwork[j - 1];
            }
            exitg1 = 1;
          }
        }
      } while (exitg1 == 0);
    }
  }
}

/*
 * Arguments    : est_emxArray_int32_T *idx
 *                est_emxArray_real_T *x
 *                int offset
 *                int np
 *                int nq
 *                est_emxArray_int32_T *iwork
 *                est_emxArray_real_T *xwork
 * Return Type  : void
 */
static void est_mergeb_(est_emxArray_int32_T *idx, est_emxArray_real_T *x,
                        int offset, int np, int nq, est_emxArray_int32_T *iwork,
                        est_emxArray_real_T *xwork)
{
  double *x_data;
  double *xwork_data;
  int j;
  int *idx_data;
  int *iwork_data;
  xwork_data = xwork->data;
  iwork_data = iwork->data;
  x_data = x->data;
  idx_data = idx->data;
  if (nq != 0) {
    int iout;
    int n;
    int p;
    int q;
    n = np + nq;
    for (j = 0; j < n; j++) {
      q = offset + j;
      iwork_data[j] = idx_data[q];
      xwork_data[j] = x_data[q];
    }
    p = 0;
    q = np;
    iout = offset - 1;
    int exitg1;
    do {
      exitg1 = 0;
      iout++;
      if (xwork_data[p] <= xwork_data[q]) {
        idx_data[iout] = iwork_data[p];
        x_data[iout] = xwork_data[p];
        if (p + 1 < np) {
          p++;
        } else {
          exitg1 = 1;
        }
      } else {
        idx_data[iout] = iwork_data[q];
        x_data[iout] = xwork_data[q];
        if (q + 1 < n) {
          q++;
        } else {
          q = iout - p;
          for (j = p + 1; j <= np; j++) {
            iout = q + j;
            idx_data[iout] = iwork_data[j - 1];
            x_data[iout] = xwork_data[j - 1];
          }
          exitg1 = 1;
        }
      }
    } while (exitg1 == 0);
  }
}

/*
 * Arguments    : const double A[9]
 *                const double B[3]
 *                double Y[3]
 * Return Type  : void
 */
static void est_mldivide(const double A[9], const double B[3], double Y[3])
{
  double Ab_[9];
  double maxval;
  int r1;
  int r2;
  int r3;
  memcpy(&Ab_[0], &A[0], 9U * sizeof(double));
  r1 = 0;
  r2 = 1;
  r3 = 2;
  maxval = A[0];
  if (A[1] > A[0]) {
    maxval = A[1];
    r1 = 1;
    r2 = 0;
  }
  if (A[2] > maxval) {
    r1 = 2;
    r2 = 1;
    r3 = 0;
  }
  Ab_[r2] = A[r2] / A[r1];
  Ab_[r3] /= Ab_[r1];
  Ab_[r2 + 3] -= Ab_[r2] * Ab_[r1 + 3];
  Ab_[r3 + 3] -= Ab_[r3] * Ab_[r1 + 3];
  Ab_[r2 + 6] -= Ab_[r2] * Ab_[r1 + 6];
  Ab_[r3 + 6] -= Ab_[r3] * Ab_[r1 + 6];
  if (fabs(Ab_[r3 + 3]) > fabs(Ab_[r2 + 3])) {
    int rtemp;
    rtemp = r2;
    r2 = r3;
    r3 = rtemp;
  }
  Ab_[r3 + 3] /= Ab_[r2 + 3];
  Ab_[r3 + 6] -= Ab_[r3 + 3] * Ab_[r2 + 6];
  Y[1] = B[r2] - B[r1] * Ab_[r2];
  Y[2] = (B[r3] - B[r1] * Ab_[r3]) - Y[1] * Ab_[r3 + 3];
  Y[2] /= Ab_[r3 + 6];
  Y[0] = B[r1] - Y[2] * Ab_[r1 + 6];
  Y[1] -= Y[2] * Ab_[r2 + 6];
  Y[1] /= Ab_[r2 + 3];
  Y[0] -= Y[1] * Ab_[r1 + 3];
  Y[0] /= Ab_[r1];
}

/*
 * PROCESARPIEZASESTEREO  Función principal de la librería (compatible con C).
 *
 *    [nPiezas, tipos, medIzq, medDer, resumen, perfilIzq, perfilDer] = ...
 *        procesarPiezasEstereo(imgIzq, imgDer, p)
 *
 *    Entradas
 *      imgIzq, imgDer : imágenes uint8 en escala de grises (alto x ancho) de
 *                       la cámara izquierda y de la cámara derecha
 *      p              : parametrosPiezas()
 *
 *    Salidas (tamaño fijo; sólo las primeras nPiezas filas son válidas)
 *      nPiezas   : piezas encontradas en las dos cámaras
 *      tipos     : char 1x16, tipos(k) = 'G', 'M' o 'P'  (k = orden de
 * cercanía) medIzq    : 16x14, medidas en la cámara izquierda (ver medirPieza):
 *                  [x0 y0 x1 y1 cx cy ancho alto b HD xa ya xb yb]
 *      medDer    : 16x14, lo mismo en la cámara derecha
 *      resumen   : 16x5, [relacion HD altura disparidad profundidad]
 *                  relacion    = alto/ancho (promedio de las dos cámaras)
 *                  HD          = altura real / diámetro (promedio)
 *                  altura      = HD * p.diametro_mm (o HD si diametro_mm = 0)
 *                  disparidad  = cx izquierda - cx derecha (px)
 *                  profundidad = focal*baseline/disparidad (0 si no hay
 * calibración) perfilIzq : 16x25, radio de la MITAD IZQUIERDA (lo aporta la
 * cámara izquierda) a 25 alturas, de la base hacia arriba perfilDer : 16x25,
 * radio de la MITAD DERECHA (lo aporta la cámara derecha)
 *
 *    La pieza k de la cámara izquierda se empareja con la pieza k de la
 *    cámara derecha (mismo orden de recorrido en las dos fotos).
 *
 * Arguments    : const unsigned char imgIzq[1920000]
 *                const unsigned char imgDer[1920000]
 *                char tipos[16]
 *                double medIzq[224]
 *                double medDer[224]
 *                double resumen[80]
 *                double perfilIzq[400]
 *                double perfilDer[400]
 *                double cajasI[64]
 *                double cajasD[64]
 *                double diag[14]
 * Return Type  : double
 */
static double est_procesarPiezasEstereo(
    const unsigned char imgIzq[1920000], const unsigned char imgDer[1920000],
    char tipos[16], double medIzq[224], double medDer[224], double resumen[80],
    double perfilIzq[400], double perfilDer[400], double cajasI[64],
    double cajasD[64], double diag[14])
{
  static const double rangos[6] = {0.0, 0.26, 0.4, 0.26, 0.4, 5.0};
  static double imgIzqb_[1920000];
  static double magD[1920000];
  static double magI[1920000];
  static double suaveD[1920000];
  static double suaveI[1920000];
  static const char cv[3] = {'P', 'M', 'G'};
  double diagD[7];
  double diagI[7];
  double d;
  double nPiezas;
  int i;
  int ib_;
  int k;
  int mejor;
  /*  =========================================================================
   */
  for (i = 0; i < 16; i++) {
    tipos[i] = '-';
  }
  memset(&medIzq[0], 0, 224U * sizeof(double));
  memset(&medDer[0], 0, 224U * sizeof(double));
  memset(&resumen[0], 0, 80U * sizeof(double));
  memset(&perfilIzq[0], 0, 400U * sizeof(double));
  memset(&perfilDer[0], 0, 400U * sizeof(double));
  /*  1) Filtro de bordes (Gauss + Sobel) */
  for (i = 0; i < 1920000; i++) {
    imgIzqb_[i] = (double)imgIzq[i] / 255.0;
  }
  est_filtroBordes(imgIzqb_, magI, suaveI);
  for (i = 0; i < 1920000; i++) {
    imgIzqb_[i] = (double)imgDer[i] / 255.0;
  }
  est_filtroBordes(imgIzqb_, magD, suaveD);
  /*  2) Detección y orden (la más cercana primero) */
  d = est_detectarPiezas(magI, suaveI, cajasI, diagI);
  nPiezas = est_detectarPiezas(magD, suaveD, cajasD, diagD);
  for (i = 0; i < 7; i++) {
    mejor = i << 1;
    diag[mejor] = diagI[i];
    diag[mejor + 1] = diagD[i];
  }
  nPiezas = fmin(d, nPiezas);
  /*  3) Recorrer las piezas en orden: ROI, centro, alto, tipo y mitades */
  ib_ = (int)nPiezas;
  for (k = 0; k < ib_; k++) {
    double a__4[25];
    double rDer[25];
    double rIzq[25];
    double mD[14];
    double mI[14];
    double cajasIb_[4];
    double HD;
    double dMejor;
    double rel;
    cajasIb_[0] = cajasI[k];
    cajasIb_[1] = cajasI[k + 16];
    cajasIb_[2] = cajasI[k + 32];
    cajasIb_[3] = cajasI[k + 48];
    est_medirPieza(suaveI, cajasIb_, mI, rIzq, a__4);
    cajasIb_[0] = cajasD[k];
    cajasIb_[1] = cajasD[k + 16];
    cajasIb_[2] = cajasD[k + 32];
    cajasIb_[3] = cajasD[k + 48];
    est_medirPieza(suaveD, cajasIb_, mD, a__4, rDer);
    for (i = 0; i < 14; i++) {
      mejor = k + (i << 4);
      medIzq[mejor] = mI[i];
      medDer[mejor] = mD[i];
    }
    rel = 0.0;
    if ((mI[6] > 0.0) && (mD[6] > 0.0)) {
      rel = 0.5 * (mI[7] / mI[6] + mD[7] / mD[6]);
    }
    HD = 0.5 * (mI[9] + mD[9]);
    /* CLASIFICARPIEZA  Devuelve 'G', 'M' o 'P' según los rangos de p. */
    /*    tipo = clasificarPieza(valor, p) */
    /*    valor está en las unidades de p.criterio (ver parametrosPiezas). */
    /*    Si el valor cae fuera de todos los rangos se elige el rango más
     * cercano. */
    /*  =========================================================================
     */
    mejor = 0;
    dMejor = rtInf;
    for (i = 0; i < 3; i++) {
      d = rangos[i];
      if ((HD >= d) && (HD <= rangos[i + 3])) {
        d = 0.0;
      } else {
        d = fmin(fabs(HD - d), fabs(HD - rangos[i + 3]));
      }
      if (d < dMejor) {
        dMejor = d;
        mejor = i;
      }
    }
    tipos[k] = cv[mejor];
    resumen[k] = rel;
    resumen[k + 16] = HD;
    resumen[k + 32] = HD;
    resumen[k + 48] = mI[4] - mD[4];
    resumen[k + 64] = 0.0;
    /*  mitad izquierda <- cámara izquierda */
    for (i = 0; i < 25; i++) {
      mejor = k + (i << 4);
      perfilIzq[mejor] = rIzq[i];
      perfilDer[mejor] = rDer[i];
    }
    /*  mitad derecha   <- cámara derecha */
  }
  return nPiezas;
}

/*
 * Arguments    : double v_data[]
 *                int n
 *                int vlen
 *                int *nfirst
 *                int *nlast
 * Return Type  : double
 */
static double est_quickselect(double v_data[], int n, int vlen, int *nfirst,
                              int *nlast)
{
  double vn;
  int k;
  if (n > vlen) {
    vn = rtNaN;
    *nfirst = 0;
    *nlast = 0;
  } else {
    int ia;
    int ib;
    int ifirst;
    int ilast;
    int ipiv;
    int oldnv;
    bool checkspeed;
    bool isslow;
    ipiv = n;
    ia = 0;
    ib = vlen - 1;
    ifirst = 1;
    ilast = vlen - 1;
    oldnv = vlen;
    checkspeed = false;
    isslow = false;
    while (ia + 1 < ib + 1) {
      bool guard1;
      vn = v_data[ipiv - 1];
      v_data[ipiv - 1] = v_data[ib];
      v_data[ib] = vn;
      ilast = ia;
      ipiv = -1;
      for (k = ia + 1; k <= ib; k++) {
        double vk;
        vk = v_data[k - 1];
        if (vk == vn) {
          v_data[k - 1] = v_data[ilast];
          v_data[ilast] = vk;
          ipiv++;
          ilast++;
        } else if (vk < vn) {
          v_data[k - 1] = v_data[ilast];
          v_data[ilast] = vk;
          ilast++;
        }
      }
      v_data[ib] = v_data[ilast];
      v_data[ilast] = vn;
      guard1 = false;
      if (n <= ilast + 1) {
        ifirst = ilast - ipiv;
        if (n >= ifirst) {
          break;
        } else {
          ib = ilast - 1;
          guard1 = true;
        }
      } else {
        ia = ilast + 1;
        guard1 = true;
      }
      if (guard1) {
        ilast = (ib - ia) + 1;
        if (checkspeed) {
          isslow = (ilast > oldnv / 2);
          oldnv = ilast;
        }
        checkspeed = !checkspeed;
        if (isslow) {
          while (ilast > 1) {
            int ngroupsof5;
            int nlastb_;
            ngroupsof5 = (int)((unsigned int)ilast / 5U);
            nlastb_ = ilast - ngroupsof5 * 5;
            ilast = ngroupsof5;
            for (k = 0; k < ngroupsof5; k++) {
              ipiv = (ia + k * 5) + 1;
              ipiv = est_thirdOfFive(v_data, ipiv, ipiv + 4) - 1;
              ifirst = ia + k;
              vn = v_data[ifirst];
              v_data[ifirst] = v_data[ipiv];
              v_data[ipiv] = vn;
            }
            if (nlastb_ > 0) {
              ipiv = (ia + ngroupsof5 * 5) + 1;
              ipiv = est_thirdOfFive(v_data, ipiv, (ipiv + nlastb_) - 1) - 1;
              ifirst = ia + ngroupsof5;
              vn = v_data[ifirst];
              v_data[ifirst] = v_data[ipiv];
              v_data[ipiv] = vn;
              ilast = ngroupsof5 + 1;
            }
          }
        } else if (ilast >= 3) {
          ipiv = ia + (int)((unsigned int)(ilast - 1) >> 1);
          if (v_data[ia] < v_data[ipiv]) {
            if (!(v_data[ipiv] < v_data[ib])) {
              if (v_data[ia] < v_data[ib]) {
                ipiv = ib;
              } else {
                ipiv = ia;
              }
            }
          } else if (v_data[ia] < v_data[ib]) {
            ipiv = ia;
          } else if (v_data[ipiv] < v_data[ib]) {
            ipiv = ib;
          }
          if (ipiv + 1 > ia + 1) {
            vn = v_data[ia];
            v_data[ia] = v_data[ipiv];
            v_data[ipiv] = vn;
          }
        }
        ipiv = ia + 1;
        ifirst = ia + 1;
        ilast = ib;
      }
    }
    vn = v_data[ilast];
    *nfirst = ifirst;
    *nlast = ilast + 1;
  }
  return vn;
}

/*
 * Arguments    : double u
 * Return Type  : double
 */
static double est_rt_roundd_snf(double u)
{
  double y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }
  return y;
}

/*
 * Arguments    : double x_data[]
 *                const int *x_size
 *                int idx_data[]
 * Return Type  : int
 */
static int est_sort(double x_data[], const int *x_size, int idx_data[])
{
  double vwork_data[4096];
  double xwork_data[4096];
  int iidx_data[4096];
  int iwork_data[4096];
  int b;
  int bb_;
  int dim;
  int idx_size;
  int j;
  int k;
  int kb_;
  int vstride;
  int vwork_size;
  dim = 2;
  if (*x_size != 1) {
    dim = 1;
  }
  if (dim <= 1) {
    vwork_size = *x_size;
  } else {
    vwork_size = 1;
  }
  idx_size = *x_size;
  vstride = 1;
  dim -= 2;
  for (k = 0; k <= dim; k++) {
    vstride *= *x_size;
  }
  for (j = 0; j < vstride; j++) {
    for (k = 0; k < vwork_size; k++) {
      vwork_data[k] = x_data[j + k * vstride];
      iidx_data[k] = 0;
    }
    if (vwork_size != 0) {
      double x4[4];
      int bLen;
      int bLen2;
      int i1;
      int i2;
      int i4;
      int ib;
      int nNaNs;
      int wOffset_tmp;
      short idx4[4];
      x4[0] = 0.0;
      idx4[0] = 0;
      x4[1] = 0.0;
      idx4[1] = 0;
      x4[2] = 0.0;
      idx4[2] = 0;
      x4[3] = 0.0;
      idx4[3] = 0;
      nNaNs = 0;
      ib = -1;
      for (k = 0; k < vwork_size; k++) {
        iwork_data[k] = 0;
        if (rtIsNaN(vwork_data[k])) {
          dim = (vwork_size - nNaNs) - 1;
          iidx_data[dim] = k + 1;
          xwork_data[dim] = vwork_data[k];
          nNaNs++;
        } else {
          ib++;
          idx4[ib] = (short)(k + 1);
          x4[ib] = vwork_data[k];
          if (ib + 1 == 4) {
            double d;
            double d1;
            dim = k - nNaNs;
            if (x4[0] >= x4[1]) {
              i1 = 1;
              i2 = 2;
            } else {
              i1 = 2;
              i2 = 1;
            }
            if (x4[2] >= x4[3]) {
              ib = 3;
              i4 = 4;
            } else {
              ib = 4;
              i4 = 3;
            }
            d = x4[i1 - 1];
            d1 = x4[ib - 1];
            if (d >= d1) {
              if (x4[i2 - 1] >= d1) {
                bLen = i1;
                bLen2 = i2;
                i1 = ib;
                i2 = i4;
              } else if (x4[i2 - 1] >= x4[i4 - 1]) {
                bLen = i1;
                bLen2 = ib;
                i1 = i2;
                i2 = i4;
              } else {
                bLen = i1;
                bLen2 = ib;
                i1 = i4;
              }
            } else if (d >= x4[i4 - 1]) {
              if (x4[i2 - 1] >= x4[i4 - 1]) {
                bLen = ib;
                bLen2 = i1;
                i1 = i2;
                i2 = i4;
              } else {
                bLen = ib;
                bLen2 = i1;
                i1 = i4;
              }
            } else {
              bLen = ib;
              bLen2 = i4;
            }
            iidx_data[dim - 3] = idx4[bLen - 1];
            iidx_data[dim - 2] = idx4[bLen2 - 1];
            iidx_data[dim - 1] = idx4[i1 - 1];
            iidx_data[dim] = idx4[i2 - 1];
            vwork_data[dim - 3] = x4[bLen - 1];
            vwork_data[dim - 2] = x4[bLen2 - 1];
            vwork_data[dim - 1] = x4[i1 - 1];
            vwork_data[dim] = x4[i2 - 1];
            ib = -1;
          }
        }
      }
      wOffset_tmp = vwork_size - nNaNs;
      if (ib + 1 > 0) {
        signed char perm[4];
        perm[1] = 0;
        perm[2] = 0;
        perm[3] = 0;
        if (ib + 1 == 1) {
          perm[0] = 1;
        } else if (ib + 1 == 2) {
          if (x4[0] >= x4[1]) {
            perm[0] = 1;
            perm[1] = 2;
          } else {
            perm[0] = 2;
            perm[1] = 1;
          }
        } else if (x4[0] >= x4[1]) {
          if (x4[1] >= x4[2]) {
            perm[0] = 1;
            perm[1] = 2;
            perm[2] = 3;
          } else if (x4[0] >= x4[2]) {
            perm[0] = 1;
            perm[1] = 3;
            perm[2] = 2;
          } else {
            perm[0] = 3;
            perm[1] = 1;
            perm[2] = 2;
          }
        } else if (x4[0] >= x4[2]) {
          perm[0] = 2;
          perm[1] = 1;
          perm[2] = 3;
        } else if (x4[1] >= x4[2]) {
          perm[0] = 2;
          perm[1] = 3;
          perm[2] = 1;
        } else {
          perm[0] = 3;
          perm[1] = 2;
          perm[2] = 1;
        }
        for (k = 0; k <= ib; k++) {
          dim = ((wOffset_tmp - ib) + k) - 1;
          i1 = perm[k];
          iidx_data[dim] = idx4[i1 - 1];
          vwork_data[dim] = x4[i1 - 1];
        }
      }
      dim = (nNaNs >> 1) + 1;
      for (k = 0; k <= dim - 2; k++) {
        i1 = wOffset_tmp + k;
        ib = iidx_data[i1];
        i2 = (vwork_size - k) - 1;
        iidx_data[i1] = iidx_data[i2];
        iidx_data[i2] = ib;
        vwork_data[i1] = xwork_data[i2];
        vwork_data[i2] = xwork_data[i1];
      }
      if (((unsigned int)nNaNs & 1U) != 0U) {
        dim = (wOffset_tmp + dim) - 1;
        vwork_data[dim] = xwork_data[dim];
      }
      dim = 2;
      if (wOffset_tmp > 1) {
        if (vwork_size >= 256) {
          int nBlocks;
          nBlocks = wOffset_tmp >> 8;
          if (nBlocks > 0) {
            for (b = 0; b < nBlocks; b++) {
              double xwork[256];
              short iwork[256];
              i4 = (b << 8) - 1;
              for (bb_ = 0; bb_ < 6; bb_++) {
                int nPairs;
                bLen = 1 << (bb_ + 2);
                bLen2 = bLen << 1;
                nPairs = 256 >> (bb_ + 3);
                for (kb_ = 0; kb_ < nPairs; kb_++) {
                  i1 = (i4 + kb_ * bLen2) + 1;
                  for (k = 0; k < bLen2; k++) {
                    dim = i1 + k;
                    iwork[k] = (short)iidx_data[dim];
                    xwork[k] = vwork_data[dim];
                  }
                  i2 = 0;
                  ib = bLen;
                  dim = i1 - 1;
                  int exitg1;
                  do {
                    exitg1 = 0;
                    dim++;
                    if (xwork[i2] >= xwork[ib]) {
                      iidx_data[dim] = iwork[i2];
                      vwork_data[dim] = xwork[i2];
                      if (i2 + 1 < bLen) {
                        i2++;
                      } else {
                        exitg1 = 1;
                      }
                    } else {
                      iidx_data[dim] = iwork[ib];
                      vwork_data[dim] = xwork[ib];
                      if (ib + 1 < bLen2) {
                        ib++;
                      } else {
                        dim -= i2;
                        for (k = i2 + 1; k <= bLen; k++) {
                          ib = dim + k;
                          iidx_data[ib] = iwork[k - 1];
                          vwork_data[ib] = xwork[k - 1];
                        }
                        exitg1 = 1;
                      }
                    }
                  } while (exitg1 == 0);
                }
              }
            }
            dim = nBlocks << 8;
            i1 = wOffset_tmp - dim;
            if (i1 > 0) {
              est_merge_block(iidx_data, vwork_data, dim, i1, 2, iwork_data,
                              xwork_data);
            }
            dim = 8;
          }
        }
        est_merge_block(iidx_data, vwork_data, 0, wOffset_tmp, dim, iwork_data,
                        xwork_data);
      }
      if ((nNaNs > 0) && (wOffset_tmp > 0)) {
        for (k = 0; k < nNaNs; k++) {
          dim = wOffset_tmp + k;
          xwork_data[k] = vwork_data[dim];
          iwork_data[k] = iidx_data[dim];
        }
        for (k = wOffset_tmp; k >= 1; k--) {
          dim = (nNaNs + k) - 1;
          vwork_data[dim] = vwork_data[k - 1];
          iidx_data[dim] = iidx_data[k - 1];
        }
        memcpy(&vwork_data[0], &xwork_data[0],
               (unsigned int)nNaNs * sizeof(double));
        memcpy(&iidx_data[0], &iwork_data[0],
               (unsigned int)nNaNs * sizeof(int));
      }
    }
    for (k = 0; k < vwork_size; k++) {
      dim = j + k * vstride;
      x_data[dim] = vwork_data[k];
      idx_data[dim] = iidx_data[k];
    }
  }
  return idx_size;
}

/*
 * Arguments    : est_emxArray_real_T *x
 *                est_emxArray_int32_T *idx
 * Return Type  : void
 */
static void est_sortIdx(est_emxArray_real_T *x, est_emxArray_int32_T *idx)
{
  est_emxArray_int32_T *iwork;
  est_emxArray_real_T *xwork;
  double *x_data;
  int i1;
  int k;
  int unnamed_idx_0;
  int *idx_data;
  int *iwork_data;
  x_data = x->data;
  unnamed_idx_0 = x->size[0];
  i1 = idx->size[0];
  idx->size[0] = unnamed_idx_0;
  est_emxEnsureCapacity_int32_T(idx, i1);
  idx_data = idx->data;
  for (k = 0; k < unnamed_idx_0; k++) {
    idx_data[k] = 0;
  }
  if (x->size[0] != 0) {
    double x4[4];
    int idx4[4];
    int i2;
    int ib;
    est_emxInit_int32_T(&iwork);
    i1 = iwork->size[0];
    iwork->size[0] = unnamed_idx_0;
    est_emxEnsureCapacity_int32_T(iwork, i1);
    iwork_data = iwork->data;
    for (k = 0; k < unnamed_idx_0; k++) {
      iwork_data[k] = 0;
    }
    est_emxInit_real_T(&xwork, 1);
    i1 = xwork->size[0];
    xwork->size[0] = unnamed_idx_0;
    est_emxEnsureCapacity_real_T(xwork, i1);
    x4[0] = 0.0;
    idx4[0] = 0;
    x4[1] = 0.0;
    idx4[1] = 0;
    x4[2] = 0.0;
    idx4[2] = 0;
    x4[3] = 0.0;
    idx4[3] = 0;
    ib = 0;
    for (k = 0; k < unnamed_idx_0; k++) {
      ib++;
      idx4[ib - 1] = k + 1;
      x4[ib - 1] = x_data[k];
      if (ib == 4) {
        double d;
        double d1;
        int i;
        int i1b_;
        int i4;
        if (x4[0] <= x4[1]) {
          i1 = 1;
          i2 = 2;
        } else {
          i1 = 2;
          i2 = 1;
        }
        if (x4[2] <= x4[3]) {
          ib = 3;
          i4 = 4;
        } else {
          ib = 4;
          i4 = 3;
        }
        d = x4[i1 - 1];
        d1 = x4[ib - 1];
        if (d <= d1) {
          if (x4[i2 - 1] <= d1) {
            i = i1;
            i1b_ = i2;
            i1 = ib;
            i2 = i4;
          } else if (x4[i2 - 1] <= x4[i4 - 1]) {
            i = i1;
            i1b_ = ib;
            i1 = i2;
            i2 = i4;
          } else {
            i = i1;
            i1b_ = ib;
            i1 = i4;
          }
        } else if (d <= x4[i4 - 1]) {
          if (x4[i2 - 1] <= x4[i4 - 1]) {
            i = ib;
            i1b_ = i1;
            i1 = i2;
            i2 = i4;
          } else {
            i = ib;
            i1b_ = i1;
            i1 = i4;
          }
        } else {
          i = ib;
          i1b_ = i4;
        }
        idx_data[k - 3] = idx4[i - 1];
        idx_data[k - 2] = idx4[i1b_ - 1];
        idx_data[k - 1] = idx4[i1 - 1];
        idx_data[k] = idx4[i2 - 1];
        x_data[k - 3] = x4[i - 1];
        x_data[k - 2] = x4[i1b_ - 1];
        x_data[k - 1] = x4[i1 - 1];
        x_data[k] = x4[i2 - 1];
        ib = 0;
      }
    }
    if (ib > 0) {
      signed char perm[4];
      perm[1] = 0;
      perm[2] = 0;
      perm[3] = 0;
      if (ib == 1) {
        perm[0] = 1;
      } else if (ib == 2) {
        if (x4[0] <= x4[1]) {
          perm[0] = 1;
          perm[1] = 2;
        } else {
          perm[0] = 2;
          perm[1] = 1;
        }
      } else if (x4[0] <= x4[1]) {
        if (x4[1] <= x4[2]) {
          perm[0] = 1;
          perm[1] = 2;
          perm[2] = 3;
        } else if (x4[0] <= x4[2]) {
          perm[0] = 1;
          perm[1] = 3;
          perm[2] = 2;
        } else {
          perm[0] = 3;
          perm[1] = 1;
          perm[2] = 2;
        }
      } else if (x4[0] <= x4[2]) {
        perm[0] = 2;
        perm[1] = 1;
        perm[2] = 3;
      } else if (x4[1] <= x4[2]) {
        perm[0] = 2;
        perm[1] = 3;
        perm[2] = 1;
      } else {
        perm[0] = 3;
        perm[1] = 2;
        perm[2] = 1;
      }
      for (k = 0; k < ib; k++) {
        i1 = (unnamed_idx_0 - ib) + k;
        i2 = perm[k];
        idx_data[i1] = idx4[i2 - 1];
        x_data[i1] = x4[i2 - 1];
      }
    }
    i1 = 2;
    if (x->size[0] > 1) {
      if (x->size[0] >= 256) {
        i2 = x->size[0] >> 8;
        if (i2 > 0) {
          for (k = 0; k < i2; k++) {
            est_merge_pow2_block(idx, x, k << 8);
          }
          i1 = i2 << 8;
          i2 = unnamed_idx_0 - i1;
          if (i2 > 0) {
            est_merge_blockb_(idx, x, i1, i2, 2, iwork, xwork);
          }
          i1 = 8;
        }
      }
      est_merge_blockb_(idx, x, 0, unnamed_idx_0, i1, iwork, xwork);
    }
    est_emxFree_real_T(&xwork);
    est_emxFree_int32_T(&iwork);
  }
}

/*
 * Arguments    : est_emxArray_real_T *x
 * Return Type  : void
 */
static void est_sortb_(est_emxArray_real_T *x)
{
  est_emxArray_int32_T *vworkb_;
  est_emxArray_real_T *vwork;
  double *vwork_data;
  double *x_data;
  int dim;
  int i;
  int j;
  int k;
  int upperDim;
  int vstride;
  x_data = x->data;
  dim = 2;
  if (x->size[0] != 1) {
    dim = 1;
  }
  if (dim <= 1) {
    i = x->size[0];
  } else {
    i = 1;
  }
  est_emxInit_real_T(&vwork, 1);
  upperDim = vwork->size[0];
  vwork->size[0] = i;
  est_emxEnsureCapacity_real_T(vwork, upperDim);
  vwork_data = vwork->data;
  vstride = 1;
  upperDim = dim - 2;
  for (k = 0; k <= upperDim; k++) {
    vstride *= x->size[0];
  }
  est_emxInit_int32_T(&vworkb_);
  for (j = 0; j < vstride; j++) {
    for (k = 0; k < i; k++) {
      vwork_data[k] = x_data[j + k * vstride];
    }
    est_sortIdx(vwork, vworkb_);
    vwork_data = vwork->data;
    for (k = 0; k < i; k++) {
      x_data[j + k * vstride] = vwork_data[k];
    }
  }
  est_emxFree_int32_T(&vworkb_);
  est_emxFree_real_T(&vwork);
}

/*
 * Arguments    : const est_emxArray_real_T *x
 * Return Type  : double
 */
static double est_sum(const est_emxArray_real_T *x)
{
  const double *x_data;
  double y;
  int k;
  int kb_;
  x_data = x->data;
  if (x->size[0] == 0) {
    y = 0.0;
  } else {
    int firstBlockLength;
    int lastBlockLength;
    int nblocks;
    if (x->size[0] <= 1024) {
      firstBlockLength = x->size[0];
      lastBlockLength = 0;
      nblocks = 1;
    } else {
      firstBlockLength = 1024;
      nblocks = (int)((unsigned int)x->size[0] >> 10);
      lastBlockLength = x->size[0] - (nblocks << 10);
      if (lastBlockLength > 0) {
        nblocks++;
      } else {
        lastBlockLength = 1024;
      }
    }
    y = x_data[0];
    for (k = 2; k <= firstBlockLength; k++) {
      y += x_data[k - 1];
    }
    for (k = 2; k <= nblocks; k++) {
      double bsum;
      int hi;
      firstBlockLength = (k - 1) << 10;
      bsum = x_data[firstBlockLength];
      if (k == nblocks) {
        hi = lastBlockLength;
      } else {
        hi = 1024;
      }
      for (kb_ = 2; kb_ <= hi; kb_++) {
        bsum += x_data[(firstBlockLength + kb_) - 1];
      }
      y += bsum;
    }
  }
  return y;
}

/*
 * Arguments    : const double v_data[]
 *                int ia
 *                int ib
 * Return Type  : int
 */
static int est_thirdOfFive(const double v_data[], int ia, int ib)
{
  int im;
  if ((ia == ib) || (ia + 1 == ib)) {
    im = ia;
  } else if ((ia + 2 == ib) || (ia + 3 == ib)) {
    double v4;
    v4 = v_data[ia - 1];
    if (v4 < v_data[ia]) {
      if (v_data[ia] < v_data[ia + 1]) {
        im = ia + 1;
      } else if (v4 < v_data[ia + 1]) {
        im = ia + 2;
      } else {
        im = ia;
      }
    } else if (v4 < v_data[ia + 1]) {
      im = ia;
    } else if (v_data[ia] < v_data[ia + 1]) {
      im = ia + 2;
    } else {
      im = ia + 1;
    }
  } else {
    double v4;
    double v5;
    int j2;
    int j3;
    int j4;
    int j5;
    v4 = v_data[ia - 1];
    if (v4 < v_data[ia]) {
      if (v_data[ia] < v_data[ia + 1]) {
        im = ia;
        j2 = ia;
        j3 = ia + 2;
      } else if (v4 < v_data[ia + 1]) {
        im = ia;
        j2 = ia + 1;
        j3 = ia + 1;
      } else {
        im = ia + 2;
        j2 = ia - 1;
        j3 = ia + 1;
      }
    } else if (v4 < v_data[ia + 1]) {
      im = ia + 1;
      j2 = ia - 1;
      j3 = ia + 2;
    } else if (v_data[ia] < v_data[ia + 1]) {
      im = ia + 1;
      j2 = ia + 1;
      j3 = ia;
    } else {
      im = ia + 2;
      j2 = ia;
      j3 = ia;
    }
    j4 = ia;
    j5 = ia + 1;
    v4 = v_data[ia + 2];
    v5 = v_data[ia + 3];
    if (v5 < v4) {
      j4 = ia + 1;
      j5 = ia;
      v5 = v4;
      v4 = v_data[ia + 3];
    }
    if (!(v5 < v_data[im - 1])) {
      if (v5 < v_data[j2]) {
        im = j5 + 3;
      } else if (v4 < v_data[j2]) {
        im = j2 + 1;
      } else if (v4 < v_data[j3 - 1]) {
        im = j4 + 3;
      } else {
        im = j3;
      }
    }
  }
  return im;
}

/*
 * TRAMOPRINCIPAL  Tramo más largo de valores verdaderos en el vector v,
 *    extendido sobre huecos de hasta 'hueco' elementos (sombras pequeñas,
 *    el perno de la pieza). Devuelve s = 0 si no hay ninguno.
 *
 * Arguments    : const bool v_data[]
 *                int v_size
 *                double *e
 * Return Type  : double
 */
static double est_tramoPrincipal(const bool v_data[], int v_size, double *e)
{
  double s;
  int i;
  int ini;
  int mejor;
  /*  -------------------------------------------------------------------------
   */
  s = 0.0;
  *e = 0.0;
  mejor = 0;
  ini = 0;
  for (i = 0; i < v_size; i++) {
    if (v_data[i]) {
      int ib_;
      if (ini == 0) {
        ini = i + 1;
      }
      ib_ = (i - ini) + 2;
      if (ib_ > mejor) {
        mejor = ib_;
        s = ini;
        *e = (double)i + 1.0;
      }
    } else {
      ini = 0;
    }
  }
  if (mejor != 0) {
    mejor = (int)s - 1;
    ini = 0;
    while ((mejor >= 1) && (ini <= 6)) {
      if (v_data[mejor - 1]) {
        s = mejor;
        ini = 0;
      } else {
        ini++;
      }
      mejor--;
    }
    mejor = (int)*e + 1;
    ini = 0;
    while ((mejor <= v_size) && (ini <= 6)) {
      if (v_data[mejor - 1]) {
        *e = mejor;
        ini = 0;
      } else {
        ini++;
      }
      mejor++;
    }
  }
  return s;
}

/*
 * ESTEREOGMP  TODA la visión estereoscópica en un solo archivo (para MATLAB
 * Coder).
 *
 *    [tipos, nPiezas, cajasIzq, cajasDer, orden, diag, medidas, perfIzq,
 * perfDer] = estereoGMP(rgbIzq, rgbDer)
 *
 *    Entradas (tamaño FIJO, el mismo en las dos; ver ../generar_librerias.m):
 *      rgbIzq, rgbDer  uint8 [H W 3], fotos de la cámara estéreo izquierda y
 * derecha Salidas: tipos    char 1x16: 'G', 'M' o 'P' por pieza, el resto '-'
 *      nPiezas  piezas vistas por las dos cámaras (<= 16)
 *    Para ver qué pasó (lo usan la terminal y la página del servidor de
 * cámaras): cajasIzq 16x4  [x0 y0 x1 y1] (px, base 1) de lo que detectó la
 * cámara izquierda, en orden de detección (la fila k va con la fila k de
 * cajasDer) cajasDer 16x4  lo mismo en la cámara derecha orden    1x16 tipos(k)
 * es la pieza orden(k) de cajasIzq/cajasDer diag     2x7   una fila por cámara
 * (izq, der): [detectadas, contornos, descartadas por tamaño/pocos bordes, por
 * no ser claras por dentro, por fondo claro alrededor, contornos ignorados por
 * pasar del máximo, por no llenar su caja de blanco (ArUco, placa de una base)]
 *      medidas  16x2  por pieza, en el orden de tipos: [alto/ancho, H/D]; H/D
 * es el valor que se compara con p.rangoP / rangoM / rangoG (criterio 3)
 *      perfIzq  16x25 forma 3D, en el orden de tipos: radio de la MITAD
 * IZQUIERDA (la mide la cámara izquierda) a 25 alturas, de la base (z = 0) a la
 * tapa (z = H/D); en unidades del diámetro (radio ~0.5) perfDer  16x25 lo mismo
 * para la MITAD DERECHA (cámara derecha)
 *
 *    ORDEN de tipos (el mismo que usa el C++ para emparejar con los tokens):
 *    primero la pieza más cercana a las cámaras (la más baja en la foto); las
 *    que tienen la base casi a la misma altura (p.tolFila px) forman una fila y
 *    van de DERECHA a IZQUIERDA (primero la de la derecha).
 *
 *    Pasos (todas las funciones están abajo, en este mismo archivo):
 *      aGris -> filtroBordes (Gauss 5x5 + Sobel) -> detectarPiezas (contornos,
 *      brillo, orden) -> medirPieza (silueta, elipses, H/D) -> clasificarPieza
 *      (rangos de parametrosPiezas) -> ordenarPorFilas
 *
 *    Se genera en UN solo archivo C (FilePartitionMethod = 'SingleFile') con
 *    generar_librerias('Cuales', {'estereo'}). Lo llama src/estereo/estereo.c.
 *
 * Arguments    : const unsigned char rgbIzq[5760000]
 *                const unsigned char rgbDer[5760000]
 *                char tipos[16]
 *                double *nPiezas
 *                double cajasIzq[64]
 *                double cajasDer[64]
 *                double orden[16]
 *                double diag[14]
 *                double medidas[32]
 *                double perfIzq[400]
 *                double perfDer[400]
 * Return Type  : void
 */
void estereoGMP(const unsigned char rgbIzq[5760000],
                const unsigned char rgbDer[5760000], char tipos[16],
                double *nPiezas, double cajasIzq[64], double cajasDer[64],
                double orden[16], double diag[14], double medidas[32],
                double perfIzq[400], double perfDer[400])
{
  static double y_data[4096];
  static unsigned char uv[1920000];
  static unsigned char uv1[1920000];
  double pD[400];
  double pI[400];
  double medIzq[224];
  double resumen[80];
  double i;
  double j;
  double n;
  int iidx_data[4096];
  int o_data[4096];
  int o[16];
  int i1;
  int ib_;
  int k;
  int loop_ubb_;
  int ob_;
  int perfIzq_tmp;
  char t[16];
  /*  La misma conversión a gris del flujo de MATLAB (ejecutarPiezas). */
  for (k = 0; k < 1920000; k++) {
    uv[k] = (unsigned char)est_rt_roundd_snf(
        (0.2989 * (double)rgbIzq[k] + 0.587 * (double)rgbIzq[k + 1920000]) +
        0.114 * (double)rgbIzq[k + 3840000]);
    uv1[k] = (unsigned char)est_rt_roundd_snf(
        (0.2989 * (double)rgbDer[k] + 0.587 * (double)rgbDer[k + 1920000]) +
        0.114 * (double)rgbDer[k + 3840000]);
  }
  double a__1[224];
  n = est_procesarPiezasEstereo(uv, uv1, t, medIzq, a__1, resumen, pI, pD,
                                cajasIzq, cajasDer, diag);
  *nPiezas = n;
  /*  Orden final: por filas (borde inferior, de abajo hacia arriba) y dentro de
   */
  /*  cada fila de derecha a izquierda (centro x en la cámara izquierda). */
  /*  Igual que orderByRows del C++: ordena por "abajo" de mayor a menor, agrupa
   */
  /*  en una fila lo que esté a <= tol px de la primera pieza de la fila y
   * ordena */
  /*  cada fila por cx de mayor a menor: primero la de la derecha (sort es
   * estable). */
  /*  =========================================================================
   */
  for (k = 0; k < 16; k++) {
    o[k] = k + 1;
  }
  if (!(n < 1.0)) {
    int loop_ub;
    loop_ub = (int)n;
    loop_ubb_ = (int)n;
    memcpy(&y_data[0], &medIzq[48], (unsigned int)loop_ub * sizeof(double));
    loop_ubb_ = est_sort(y_data, &loop_ubb_, iidx_data);
    if (loop_ubb_ - 1 >= 0) {
      memcpy(&o_data[0], &iidx_data[0], (unsigned int)loop_ubb_ * sizeof(int));
    }
    for (i = 1.0; i <= n; i = j + 1.0) {
      j = i;
      while ((j < n) && (fabs(medIzq[o_data[(int)(j + 1.0) - 1] + 47] -
                              medIzq[o_data[(int)i - 1] + 47]) <= 15.0)) {
        j++;
      }
      if (i > j) {
        perfIzq_tmp = 0;
        loop_ubb_ = 0;
      } else {
        perfIzq_tmp = (int)i - 1;
        loop_ubb_ = (int)j;
      }
      loop_ubb_ -= perfIzq_tmp;
      for (k = 0; k < loop_ubb_; k++) {
        y_data[k] = medIzq[o_data[perfIzq_tmp + k] + 63];
      }
      loop_ubb_ = est_sort(y_data, &loop_ubb_, iidx_data);
      if (i > j) {
        ob_ = 0;
        ib_ = 0;
      } else {
        ob_ = (int)i - 1;
        ib_ = (int)j;
      }
      for (k = 0; k < loop_ubb_; k++) {
        y_data[k] = o_data[(short)(perfIzq_tmp + (short)(iidx_data[k] - 1))];
      }
      loop_ubb_ = ib_ - ob_;
      for (k = 0; k < loop_ubb_; k++) {
        o_data[ob_ + k] = (int)y_data[k];
      }
    }
    memcpy(&o[0], &o_data[0], (unsigned int)loop_ub * sizeof(int));
  }
  for (k = 0; k < 16; k++) {
    orden[k] = o[k];
    tipos[k] = '-';
  }
  memset(&medidas[0], 0, 32U * sizeof(double));
  memset(&perfIzq[0], 0, 400U * sizeof(double));
  memset(&perfDer[0], 0, 400U * sizeof(double));
  ib_ = (int)n;
  for (k = 0; k < ib_; k++) {
    ob_ = o[k];
    tipos[k] = t[ob_ - 1];
    medidas[k] = resumen[ob_ - 1];
    medidas[k + 16] = resumen[ob_ + 15];
    for (i1 = 0; i1 < 25; i1++) {
      loop_ubb_ = i1 << 4;
      perfIzq_tmp = (ob_ + loop_ubb_) - 1;
      loop_ubb_ += k;
      perfIzq[loop_ubb_] = pI[perfIzq_tmp];
      perfDer[loop_ubb_] = pD[perfIzq_tmp];
    }
  }
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void estereoGMP_initialize(void)
{
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void estereoGMP_terminate(void)
{
}

/*
 * File trailer for estereoGMP.c
 *
 * [EOF]
 */
