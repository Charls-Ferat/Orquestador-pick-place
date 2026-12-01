/* estereo.h - visión estereoscópica para el C++: devuelve SOLO los tipos G/M/P.
 *
 * estereo_gmp():
 *   1) lanza python/pedir_imagenes.py, que pide las dos fotos al servidor de las cámaras
 *      (iniciar.py -> servidor.py, http://10.42.0.1:8080), a las ESP32-CAM o a archivos
 *   2) recibe las dos fotos RGB888 por un pipe
 *   3) las procesa con estereoGMP() (librerias/estereo/estereoGMP.c, generado por
 *      MATLAB Coder desde matlab/estereo/estereoGMP.m)
 *   4) devuelve los tipos, ya en el orden de emparejamiento: primero la pieza más
 *      cercana a las cámaras, misma fila de derecha a izquierda.
 *   5) si las fotos vinieron del servidor de cámaras, le publica el resultado (cajas,
 *      tipos, tamaños y forma 3D) para que su página lo muestre. Si no se puede, sólo
 *      avisa por stderr: el resultado que se devuelve no cambia.
 *
 * Se puede llamar desde C o C++ (extern "C").
 */
#ifndef ESTEREO_H
#define ESTEREO_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ESTEREO_MAX_PIEZAS 16
#define ESTEREO_NZ 25          /* alturas del perfil 3D de cada pieza */

typedef struct {
    const char *python;    /* intérprete con Pillow; NULL = "python3"                   */
    const char *script;    /* ruta de pedir_imagenes.py; NULL = la del paquete           */
    const char *servidor;  /* servidor de iniciar.py; NULL = http://10.42.0.1:8080        */
    int invertir;          /* 1 = la cámara 2 del servidor es la izquierda               */
    const char *foto_izq;  /* PRUEBAS: fotos en archivo; NULL = pedirlas al servidor     */
    const char *foto_der;
    const char *ip_izq;    /* directo a las ESP32-CAM (sólo SIN servidor.py); NULL = no  */
    const char *ip_der;
    const char *guardar;   /* carpeta donde Python guarda las fotos recibidas; NULL = no */
    int timeout_s;         /* tiempo máximo para recibir las fotos; <= 0 = 60 s          */
    int no_publicar;       /* 1 = no mandar el resultado a la página del servidor        */
} EstereoConfig;

/* Lo que vio cada cámara (para la terminal y la página del servidor de cámaras). */
typedef struct {
    int n;                                /* piezas vistas por las dos cámaras        */
    char tipos[ESTEREO_MAX_PIEZAS + 1];   /* "MGGP": tipos[k] es la pieza orden[k]     */
    int orden[ESTEREO_MAX_PIEZAS];        /* índice (0..) en caja_izq / caja_der       */
    double hd[ESTEREO_MAX_PIEZAS];        /* altura/diámetro medido (decide G/M/P)     */
    double rel[ESTEREO_MAX_PIEZAS];       /* alto/ancho en la foto                     */
    int n_izq, n_der;                     /* detectadas en cada cámara                 */
    double caja_izq[ESTEREO_MAX_PIEZAS][4];   /* [x0 y0 x1 y1] px, origen arriba-izq,  */
    double caja_der[ESTEREO_MAX_PIEZAS][4];   /* base 1, en orden de detección         */
    /* por cámara (0 izq, 1 der): contornos revisados y descartados por cada motivo */
    int contornos[2], por_tamano[2], por_interior[2], por_fondo[2], ignorados[2];
    int por_relleno[2];                   /* no llenan su caja de blanco (ArUco, placa) */
    /* forma 3D, en el orden de tipos: radio (unidades del diámetro, ~0.5) a ESTEREO_NZ
     * alturas de la base (z = 0) a la tapa (z = hd); mitad izquierda / mitad derecha */
    double perfil_izq[ESTEREO_MAX_PIEZAS][ESTEREO_NZ];
    double perfil_der[ESTEREO_MAX_PIEZAS][ESTEREO_NZ];
} EstereoDetalle;

/* Tamaño con el que se generó librerias/estereo (el de las dos fotos). */
int estereo_ancho(void);
int estereo_alto(void);

/* Devuelve el número de piezas (0..16) y deja en `tipos` una cadena terminada en '\0'
 * con una letra por pieza: 'G', 'M' o 'P' (p. ej. "MGGP").
 * Devuelve -1 si falla; el motivo queda en `error` (si no es NULL). */
int estereo_gmp(const EstereoConfig *cfg, char tipos[ESTEREO_MAX_PIEZAS + 1],
                char *error, size_t errlen);

/* Igual, pero además llena `det` con lo que vio cada cámara. */
int estereo_gmp_detalle(const EstereoConfig *cfg, EstereoDetalle *det,
                        char *error, size_t errlen);

/* El resultado en JSON (el mismo que recibe la página). Devuelve un texto con malloc
 * que hay que liberar con free(), o NULL si no hay memoria. */
char *estereo_json(const EstereoDetalle *det);

#ifdef __cplusplus
}
#endif

#endif /* ESTEREO_H */
