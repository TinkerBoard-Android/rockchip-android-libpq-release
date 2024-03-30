//
/////////////////////////////////////////////////////////////////////////
// Copyright(c) 2022 by Rockchip Corp. All right reserved.
//
// This file is Rock-chip's property. It contains Rock-chip's trade secret,
// proprietary and confidential information.
// The information and code contained in this file is only for authorized
// Rock-chip employees to design, create, modify, or review.
// DO NOT DISTRIBUTE, DO NOT DUPLICATE OR TRANSMIT IN ANY FORM WITHOUT
// PROPER AUTHORIZATION.
// If you are not an intended recipient of this file, you must not copy,
// distribute, modify, or take any action in reliance on it.
// If you have received this file in error, please immediately notify
// Rock-chip and permanently delete the original and any copy of any file
// and any printout thereof.
//
//////////////////////////////////////////////////////////////////////////
//
// Last update on 2024-03-25

#pragma once
#ifndef __RKPQ_API_H_
#define __RKPQ_API_H_

#include <stdint.h>
#ifdef __linux__
    #include <cstddef>
#endif

#ifdef __cplusplus
extern "C"
{
#endif

/* flags definition for rkpq_init() */
#define RKPQ_FLAG_DEFAULT               0x00000000
#define RKPQ_FLAG_PERF_DETAIL           0x00000001  /* enable logging out performance info. reserved */
#define RKPQ_FLAG_HIGH_PERFORM          0x00000002  /* fuse some PQ modules to achive high performence */
#define RKPQ_FLAG_HIGH_PRECISION        0x00000004  /* enlarge bit width to achive high precision. reserved */
#define RKPQ_FLAG_CALC_MEAN_LUMA        0x00000008  /* calculate mean luma value (full-range) when processing */
#define RKPQ_FLAG_CVT_RANGE_ONLY        0x00000010  /* convert between full and limited range only, no PQ modules to run */
#define RKPQ_FLAG_ASYNC_MODE            0x00000020  /* flag for async processing */ /* reserved */

/* const numbers definition */
#define RKPQ_MIN_IMAGE_WIDTH            128
#define RKPQ_MIN_IMAGE_HEIGHT           128
#define RKPQ_MAX_IMAGE_WIDTH            16384
#define RKPQ_MAX_IMAGE_HEIGHT           16384

#define RKPQ_MAX_PLANE_NUM              3   // max number of planes supported.
#define RKPQ_MAX_PERFORM_NUM            32  // max number of proc performence count
#define RKPQ_MAX_IMG_FMT_NUM            32  // max number of supported image formats
#define RKPQ_MAX_CLR_SPC_NUM            32  // max number of supported color spaces
#define RKPQ_MAX_PQ_MODULE_NUM          32  // max number of supported PQ modules

#define RKPQ_DCI_LUT_SIZE               33  // valid DCI_Y LUT range [0:32]
#define RKPQ_ACM_LUT_LENGTH_Y           9   // valid ACM_Y LUT range [0:8]
#define RKPQ_ACM_LUT_LENGTH_H           65  // valid ACM_H LUT range [0:64]
#define RKPQ_ACM_LUT_LENGTH_S           13  // valid ACM_S LUT range [0:12]
#define RKPQ_SHP_PEAKING_BAND_NUM       4   // number of valid bands for Sharp module
#define RKPQ_ZME_COEF_LENGTH            8   // valid ZME coefs range [0:7]


/* forward declaration */
typedef void * rkpq_context;
struct _rkpq_csc_cfg;
struct _rkpq_dci_cfg;
struct _rkpq_acm_cfg;
struct _rkpq_sr_cfg;
struct _rkpq_zme_cfg;
struct _rkpq_shp_cfg;
struct _rkpq_sd_cfg;

/* the RKPQ modules, use rkpq_query() to check if supported */
typedef enum _rkpq_module
{
    RKPQ_MODULE_CSC,    /* Color Space Convert */
    RKPQ_MODULE_SHP,    /* Sharpen */
    RKPQ_MODULE_DCI,    /* Dynamic Contrast Improvement */
    RKPQ_MODULE_ACM,    /* Auto Color Management */
    RKPQ_MODULE_SR,     /* Super Resolution */
    RKPQ_MODULE_ZME,    /* Zoom Manage Engine */
    // RKPQ_MODULE_3DLUT,  /* 3D LUT | TODO */
    RKPQ_MODULE_SD,     /* reserved */
    RKPQ_MODULE_MAX,    /* the max PQ module value, please DO NOT use this item! */
} rkpq_module;

/* the query commands, see rkpq_query() for more detail infos */
typedef enum _rkpq_query_cmd
{
    RKPQ_QUERY_SDK_VERSION = 0,         /* get the SDK version info */
    RKPQ_QUERY_PERF_INFO,               /* get the performence info after rkpq_proc() */
    RKPQ_QUERY_IMG_FMT_INPUT_SUPPORT,   /* get the supported image formats for input */
    RKPQ_QUERY_IMG_FMT_OUTPUT_SUPPORT,  /* get the supported image formats for output */
    RKPQ_QUERY_IMG_FMT_CHANGE_SUPPORT,  /* get the flag if enable change image format when running */
    // RKPQ_QUERY_IMG_RES_INPUT_SUPPORT,   /* get the supported image resolutions for input */
    // RKPQ_QUERY_IMG_RES_OUTPUT_SUPPORT,  /* get the supported image resolutions for output */
    RKPQ_QUERY_IMG_RES_CHANGE_SUPPORT,  /* get the flag if enable change image resolution when running */
    RKPQ_QUERY_IMG_COLOR_SPACE_SUPPORT, /* get the supported image color space */
    RKPQ_QUERY_IMG_BUF_INFO,            /* get the image buffer infos with known image format & size */
    RKPQ_QUERY_IMG_ALIGNMENT_OCL,       /* get the OpenCL image alignment size in width, unit: pixel */
    RKPQ_QUERY_RKNN_SUPPORT,            /* get the RKNN supported flag for SR */
    RKPQ_QUERY_MEAN_LUMA,               /* get the mean luma value (full-range) of the output image after rkpq_proc() */
    RKPQ_QUERY_MODULES_SUPPORT,         /* get the supported PQ modules */
    // RKPQ_QUERY_3DLUT_AI_TABLE,          /* get the 3D-LUT table from RKNN result */
    RKPQ_QUERY_MAX,                     /* the max query command value, please DO NOT use this item! */
} rkpq_query_cmd;

/**
 * the image formats supported
 * @Detail:
 *  - bpp means 'bits per pixel',
 *  - bpc means 'bits per component'.
 */
typedef enum _rkpq_image_format
{
    // YUV
    RKPQ_IMG_FMT_YUV_MIN = 0,   /* the min YUV format value, please DO NOT use this item! */
    RKPQ_IMG_FMT_NV24    = 0,   /* YUV444SP, 2 plane YCbCr, 24bpp/8 bpc, non-subsampled Cr:Cb plane */
    RKPQ_IMG_FMT_NV16    = 1,   /* YUV422SP, 2 plane YCbCr, 16bpp/8 bpc, 2x1 subsampled Cr:Cb plane */
    RKPQ_IMG_FMT_NV12    = 2,   /* YUV420SP, 2 plane YCbCr, 12bpp/8 bpc, 2x2 subsampled Cr:Cb plane */
    RKPQ_IMG_FMT_NV15    = 3,   /* YUV420SP, 2 plane YCbCr, 15bpp/10bpc, 10bit packed data */
    RKPQ_IMG_FMT_NV20    = 4,   /* YUV422SP, 2 plane YCbCr, 20bpp/10bpc, 10bit packed data, output supported only */ /* reserved */
    RKPQ_IMG_FMT_NV30    = 5,   /* YUV444SP, 2 plane YCbCr, 30bpp/10bpc, 10bit packed data, output supported only */
    RKPQ_IMG_FMT_P010    = 6,   /* reserved */
    RKPQ_IMG_FMT_P210    = 7,   /* reserved */
    RKPQ_IMG_FMT_Q410    = 8,   /* reserved */
    RKPQ_IMG_FMT_YUV_MAX = 9,   /* the max YUV format value, please DO NOT use this item! */

    // RGB
    RKPQ_IMG_FMT_RGB_MIN = 1000,/* the min RGB format value, please DO NOT use this item! */
    RKPQ_IMG_FMT_RGBA    = 1000,/* DRM_FORMAT_ABGR8888, RGBA8888, 32bpp([31:0]=[A8:B8:G8:R8]) */
	RKPQ_IMG_FMT_RG24    = 1001,/* DRM_FORMAT_BGR888,   RGB888,   24bpp([23:0]=[B8:G8:R8]) */
    RKPQ_IMG_FMT_BG24    = 1002,/* DRM_FORMAT_RGB888,   BGR888,   24bpp([23:0]=[R8:G8:B8]) */
    RKPQ_IMG_FMT_AB30    = 1003,/* ABGR2101010, reserved */
    RKPQ_IMG_FMT_RGB565  = 1004,/* DRM_FORMAT_BGR565,   RGB565,   16bpp([25:0]=[B8:G8:R8]) */
    RKPQ_IMG_FMT_BGR565  = 1005,/* DRM_FORMAT_RGB565,   BGR565,   16bpp([25:0]=[R8:G8:B8]) */
    RKPQ_IMG_FMT_RGB_MAX = 1006,/* the max RGB format value, please DO NOT use this item! */
    RKPQ_IMG_FMT_RGB     = RKPQ_IMG_FMT_RG24,   /* RGB888, 24bpp */
    RKPQ_IMG_FMT_BGR     = RKPQ_IMG_FMT_BG24,   /* BGR888, 24bpp */
} rkpq_img_fmt;

/* the color space supported */
typedef enum _rkpq_color_space
{
    RKPQ_CLR_SPC_YUV_601_LIMITED,       /* ITU-R BT.601 (Limited-range) for SDTV (720P) */
    RKPQ_CLR_SPC_YUV_601_FULL,          /* ITU-R BT.601 Full-range      for SDTV (720P) */
    RKPQ_CLR_SPC_YUV_709_LIMITED,       /* ITU-R BT.709 (Limited-range) for HDTV (1080P) */
    RKPQ_CLR_SPC_YUV_709_FULL,          /* ITU-R BT.709 Full-range      for HDTV (1080P) */
    RKPQ_CLR_SPC_YUV_2020_LIMITED,      /* reserved. ITU-R BT.2020 (Limited-range) for UHDTV (4K/8K) */
    RKPQ_CLR_SPC_YUV_2020_FULL,         /* reserved. ITU-R BT.2020 Full-range      for UHDTV (4K/8K) */
    RKPQ_CLR_SPC_RGB_LIMITED,           /* RGB Limited-range */
    RKPQ_CLR_SPC_RGB_FULL,              /* RGB Full-range */
    RKPQ_CLR_SPC_MAX,                   /* the max color space value, please DO NOT use this item! */
} rkpq_clr_spc;

/* the information for RKPQ_QUERY_SDK_VERSION */
typedef struct _rkpq_version_info
{
    uint32_t    nVerMajor;      /* the major number */
    uint32_t    nVerMinor;      /* the minor number */
    uint32_t    nVerRvson;      /* the revision number */
    char        sVerInfo[64];   /* the full version info string */
} rkpq_version_info;

/* the information for RKPQ_QUERY_MODULES_SUPPORT */
typedef struct _rkpq_module_info
{
    int32_t     aValidMods[RKPQ_MAX_PQ_MODULE_NUM]; /* see rkpq_module */
    uint32_t    nValidModNum;                       /* number of valid PQ modules, <= RKPQ_MAX_PQ_MODULE_NUM */
} rkpq_module_info;

/* the information for RKPQ_QUERY_PERF_INFO */
typedef struct _rkpq_perf_info
{
    float   fTimeCostInit;      /* cost time of rkpq_init() interface */
    float   fTimeCostDeinit;    /* invalid */
    float   fTimeCostProcs[RKPQ_MAX_PERFORM_NUM];
} rkpq_perf_info;

/* the information for RKPQ_QUERY_IMG_FMT_INPUT_SUPPORT & RKPQ_QUERY_IMG_FMT_OUTPUT_SUPPORT */
typedef struct _rkpq_imgfmt_info
{
    int32_t     aValidFmts[RKPQ_MAX_IMG_FMT_NUM];   /* see rkpq_img_fmt */
    uint32_t    nValidFmtNum;                       /* number of valid formats, <= RKPQ_MAX_IMG_FMT_NUM */
} rkpq_imgfmt_info;

/* the information for RKPQ_QUERY_IMG_COLOR_SPACE_SUPPORT */
typedef struct _rkpq_clrspc_info
{
    int32_t     aValidSpcs[RKPQ_MAX_CLR_SPC_NUM];   /* see rkpq_clr_spc */
    uint32_t    nValidSpcNum;                       /* number of valid color spaces, <= RKPQ_MAX_CLR_SPCE_NUM */
} rkpq_clrspc_info;

/**
 * the information for RKPQ_QUERY_IMG_BUF_INFO
 * @Detail: bpc means 'bits per component'
 */
typedef struct _rkpq_imgbuf_info
{
    uint32_t    nColorSpace;                        /* [i] see rkpq_clr_spc */
    uint32_t    nPixFmt;                            /* [i] see rkpq_img_fmt */
    uint32_t    nPixWid;                            /* [i] pixel width */
    uint32_t    nPixHgt;                            /* [i] pixel height */
    uint32_t    nEleDepth;                          /* [i] element depth (bpc), unit: bit */
    uint32_t    nAlignment;                         /* [i] buffer alignment length / row pitch, unit: byte */
    uint32_t    aWidStrides[RKPQ_MAX_PLANE_NUM];    /* [i/o] image padding width of each plane, unit: byte. aWidStrides[0] always >= nPixWid.
                                                        Set aWidStrides[0] if padding exist, and aWidStrides[1:2] will be auto updated according to `nPixFmt`.
                                                        If aWidStrides[0] = 0, all the values will be updated with `nAlignment`. */
    uint32_t    aHgtStrides[RKPQ_MAX_PLANE_NUM];    /* [i/o] image padding height of each plane, unit: line.
                                                        Set aHgtStrides[0] if padding exist, and aHgtStrides[1:2] will be auto updated according to `nPixFmt`.
                                                        If aHgtStrides[0] = 0, it will be updated equal to `nPixHgt`. */
    uint32_t    nPixWidStrd;                        /* [o] pixel width stride with padding, unit: pixel */
    uint32_t    nPlaneNum;                          /* [o] number of valid planes */
    size_t      nFrameSize;                         /* [o] full frame size, unit: byte */
    size_t      aPlaneSizes[RKPQ_MAX_PLANE_NUM];    /* [o] size of each plane, unit: byte */
    uint32_t    aPlaneElems[RKPQ_MAX_PLANE_NUM];    /* [o] element number of each plane */
} rkpq_imgbuf_info;

/* initialization parameters */
typedef struct _rkpq_init_params
{
    rkpq_imgbuf_info    stSrcImgInfo;       /* [i] src image buffer info */
    rkpq_imgbuf_info    stDstImgInfo;       /* [i] dst image buffer info */

    // init flag
    uint32_t            nInitFlag;          /* [i] see RKPQ_FLAG_XXXX */
} rkpq_init_params;
typedef rkpq_init_params RKPQ_Init_Params;

/* execution parameters */
typedef struct _rkpq_proc_params
{
    // Data information
    uint32_t            nFrameIdx;                          /* [i] image index in the video sequence */

    uint8_t             *pImgSrcs[RKPQ_MAX_PLANE_NUM];      /* [i] plane pointers of src buffer */
    int32_t             fdImgSrc;                           /* [i] file descriptor, used to import hardware buffer */
    uint32_t            nSrcBufSize;                        /* [i] src buffer size, it should be >= stSrcImgInfo::nFrameSize! unit: byte */
    uint8_t             *pImgDsts[RKPQ_MAX_PLANE_NUM];      /* [i] plane pointers of dst buffer */
    int32_t             fdImgDst;                           /* [i] file descriptor, used to import hardware buffer */
    uint32_t            nDstBufSize;                        /* [i] dst buffer size, it should be >= stDstImgInfo::nFrameSize! unit: byte */

    // Proc flags
    uint32_t            bEnablePropControl;                 /* [i] enable real-time control with adb properties. PQTool will not work if set to 1 */
    uint32_t            bEnableSliderControl;               /* [i] enable real-time control with PQTool */
    uint32_t            bEnableCalcMeanLuma;                /* [i] enable calculate mean luma value (full-range) of output image, */
                                                            /* init flag 'RKPQ_FLAG_CALC_MEAN_LUMA' shoule be set in 'RKPQ_Init_Params::nInitFlag' */
    uint32_t            bEnableConvertFLOnly;               /* [i] enable convert input image range between full and limited, */
                                                            /* init flag 'RKPQ_FLAG_CVT_RANGE_ONLY' shoule be set in 'RKPQ_Init_Params::nInitFlag' */
    uint32_t            nProcWidth;                         /* [i] proc width ref to 'stSrcImgInfo::nPixWid', range: [0, 9600], unit: pixel */
    uint32_t            bIsIntraFrame;                      /* [i] if the video frame is the intra frame */
    uint32_t            aReservedFlags[24];                 /* reserved array, for new flags added in the future */

    // return values
    uint32_t            nMeanLuma;                          /* [o] return the mean luma value (full-range) after rkpq_proc() */

    // Module configurations
    _rkpq_csc_cfg       *pConfigCSC;                        /* [i] set to NULL if donot want to open this module */
    _rkpq_dci_cfg       *pConfigDCI;                        /* [i] set to NULL if donot want to open this module */
    _rkpq_acm_cfg       *pConfigACM;                        /* [i] set to NULL if donot want to open this module */
    _rkpq_shp_cfg       *pConfigSHP;                        /* [i] set to NULL if donot want to open this module */
    _rkpq_sr_cfg        *pConfigSR;                         /* [i] set to NULL if donot want to open this module */
    _rkpq_zme_cfg       *pConfigZME;                        /* [i] set to NULL if donot want to open this module */
    _rkpq_sd_cfg        *pConfigSD;                         /* [i] set to NULL if donot want to open this module */
    // TODO: add new module here
} rkpq_proc_params;
typedef rkpq_proc_params RKPQ_Proc_Params;

/**
 * the configurations for PQ modules below
 */
/* CSC configuration */
typedef struct _rkpq_csc_cfg
{
    bool        bEnableCSC;     // [0, (1)]

    uint32_t    nBrightness;    // [0, (256), 511]
    uint32_t    nHue;           // [0, (256), 511]
    uint32_t    nContrast;      // [0, (256), 511]
    uint32_t    nSaturation;    // [0, (256), 511]
    uint32_t    nRGain;         // [0, (256), 511]
    uint32_t    nGGain;         // [0, (256), 511]
    uint32_t    nBGain;         // [0, (256), 511]
    uint32_t    nROffset;       // [0, (256), 511]
    uint32_t    nGOffset;       // [0, (256), 511]
    uint32_t    nBOffset;       // [0, (256), 511]
} rkpq_csc_cfg;
typedef rkpq_csc_cfg RKPQ_CSC_CFG;

/* DCI configuration */
typedef struct _rkpq_dci_cfg
{
    bool        bEnableDCI;                         // [0, (1)]

    uint16_t    aWgtCoefLow[RKPQ_DCI_LUT_SIZE];     // [0, 1024]
    uint16_t    aWgtCoefMid[RKPQ_DCI_LUT_SIZE];     // [0, 1024]
    uint16_t    aWgtCoefHigh[RKPQ_DCI_LUT_SIZE];    // [0, 1024]
    uint16_t    aWeightLow[RKPQ_DCI_LUT_SIZE - 1];  // [0, 32]
    uint16_t    aWeightMid[RKPQ_DCI_LUT_SIZE - 1];  // [0, 32]
    uint16_t    aWeightHigh[RKPQ_DCI_LUT_SIZE - 1]; // [0, 32]

    /* only for env vars below: */
    uint32_t    nContrastGlobal;    // [0, (256), 511], Deprecated
    uint32_t    nContrastDark;      // [0, (256), 511], Deprecated
    uint32_t    nContrastLight;     // [0, (256), 511], Deprecated
} rkpq_dci_cfg;
typedef rkpq_dci_cfg RKPQ_DCI_CFG;

/* ACM configuration */
typedef struct _rkpq_acm_cfg
{
    bool        bEnableACM; // [0, (1)]

    int16_t     aTableDeltaYbyH[RKPQ_ACM_LUT_LENGTH_H];                         // [-255, 255]
    int16_t     aTableDeltaSbyH[RKPQ_ACM_LUT_LENGTH_H];                         // [-255, 255]
    int16_t     aTableDeltaHbyH[RKPQ_ACM_LUT_LENGTH_H];                         // [-64, 64]
    int8_t      aTableGainYbyY[RKPQ_ACM_LUT_LENGTH_H][RKPQ_ACM_LUT_LENGTH_Y];   // [-127, 127]
    int8_t      aTableGainSbyY[RKPQ_ACM_LUT_LENGTH_H][RKPQ_ACM_LUT_LENGTH_Y];   // [-127, 127]
    int8_t      aTableGainHbyY[RKPQ_ACM_LUT_LENGTH_H][RKPQ_ACM_LUT_LENGTH_Y];   // [-127, 127]
    int8_t      aTableGainYbyS[RKPQ_ACM_LUT_LENGTH_H][RKPQ_ACM_LUT_LENGTH_S];   // [-127, 127]
    int8_t      aTableGainSbyS[RKPQ_ACM_LUT_LENGTH_H][RKPQ_ACM_LUT_LENGTH_S];   // [-127, 127]
    int8_t      aTableGainHbyS[RKPQ_ACM_LUT_LENGTH_H][RKPQ_ACM_LUT_LENGTH_S];   // [-127, 127]
    uint32_t    nLumGain;           // [0, (256), 1023]
    uint32_t    nHueGain;           // [0, (256), 1023]
    uint32_t    nSatGain;           // [0, (256), 1023]

    /* only for env vars below: */
    uint32_t    nHueRed;            // [0, (256), 511], Deprecated
    uint32_t    nHueGreen;          // [0, (256), 511], Deprecated
    uint32_t    nHueBlue;           // [0, (256), 511], Deprecated
    uint32_t    nHueSkin;           // [0, (256), 511], Deprecated
    uint32_t    nSaturation;        // [0, (256), 511], Deprecated
} rkpq_acm_cfg;
typedef rkpq_acm_cfg RKPQ_ACM_CFG;

/* SR configuration */
typedef struct _rkpq_sr_cfg
{
    bool        bEnableSR;              // [0, (1)]

    /* dir filter & interp */
    bool        bEnableDirFilter;       // [0, (1)]
    uint32_t    nEdgeThreshold;         // [0, (30), 256]
    uint32_t    nSinglePixelRetain;     // [5, (10), 20]
    uint32_t    nSinglePixelAband;      // [180, (200), 220] /* not work, Reserved */
    uint32_t    nMinNeighborCandNum;    // [1, (3), 5]
    uint32_t    nMinMainDirPercent;     // [0, (128), 256]

    /* RKNN-based SR */
    bool        bEnableRknnSR;          // [0, (1)]
    bool        bEnableUsm;             // [0, (1)]
    uint32_t    nUsmGain;               // [0, (64), 256]
    uint32_t    nUsmCtrlOver;           // [0, (32), 256]
    uint32_t    nUsmCtrlUnder;          // [0, (32), 256]
    uint32_t    nColorStrength;         // [0, (128), 256], reserved
    uint32_t    nEdgeStrength;          // [0, (128), 256], reserved

    /* for future use */
    uint32_t    aReservedData[20];      // reserved for future use
} rkpq_sr_cfg;
typedef rkpq_sr_cfg RKPQ_SR_CFG;

/* ZME configuration */
typedef struct _rkpq_zme_cfg
{
    bool        bEnableZME;                         // [0, (1)]

    bool        bEnableDeringing;                   // [0, (1)]

    int16_t     aVerCoefs[RKPQ_ZME_COEF_LENGTH];    // [0, 512]
    int16_t     aHorCoefs[RKPQ_ZME_COEF_LENGTH];    // [0, 512]

    /* for future use */
    uint32_t    aReservedData[23];                  // reserved for future use
} rkpq_zme_cfg;
typedef rkpq_zme_cfg RKPQ_ZME_CFG;

/* Sharp configuration */
typedef struct _rkpq_shp_cfg
{
    bool        bEnableSHP;         // [0, (1)]
    uint32_t    nPeakingGain;       // [0, (64), 1024]

    bool        bEnableShootCtrl;   // [0, (1)]
    uint32_t    nShootCtrlOver;     // [0, (32), 128]
    uint32_t    nShootCtrlUnder;    // [0, (32), 128]

    bool        bEnableCoringCtrl;                          // [0, (1)]
    uint16_t    aCoringCtrlRatio[RKPQ_SHP_PEAKING_BAND_NUM];// [512, (2048), 2048]
    uint16_t    aCoringCtrlZero[RKPQ_SHP_PEAKING_BAND_NUM]; // [0, (4), 32]
    uint16_t    aCoringCtrlThrd[RKPQ_SHP_PEAKING_BAND_NUM]; // [0, (40), 64]

    bool        bEnableGainCtrl;                            // [0, (1)]
    uint16_t    aGainCtrlPos[RKPQ_SHP_PEAKING_BAND_NUM];    // [0, (1024), 2048]

    bool        bEnableLimitCtrl;                           // [(0), 1]
    uint16_t    aLimitCtrlPos0[RKPQ_SHP_PEAKING_BAND_NUM];  // [0, (64), 128]
    uint16_t    aLimitCtrlPos1[RKPQ_SHP_PEAKING_BAND_NUM];  // [0, (120), 128]
    uint16_t    aLimitCtrlBndPos[RKPQ_SHP_PEAKING_BAND_NUM];// [0, (65), 128]
    uint16_t    aLimitCtrlRatio[RKPQ_SHP_PEAKING_BAND_NUM]; // [0, (128), 512]
} rkpq_shp_cfg;
typedef rkpq_shp_cfg RKPQ_SHP_CFG;

/* SD configuration */
typedef struct _rkpq_sd_cfg
{
    uint32_t    bEnableSD;          // [0, (1)]
    uint32_t    bEnableAISD;        // [0, (1)]

    uint32_t    aReservedData[14];  // reserved for future use
} rkpq_sd_cfg;
typedef rkpq_sd_cfg RKPQ_SD_CFG;


/**
 * @Function: rkpq_init()
 * @Descrptn: rkpq_context initialization, create a rkpq_context instance.
 * @Params:
 *      rkpq_context *pCtxPtr - a pointer of the pq handle of context
 *      rkpq_init_params *pInitParam - a pointer of the API initialization parameters
 * @Return: error code, 0 indicates everything is ok.
 */
int rkpq_init(rkpq_context *pCtxPtr, rkpq_init_params *pInitParam);

/**
 * @Function: rkpq_proc()
 * @Descrptn: call a rkpq_context instance to execute RKPQ
 * @Params:
 *      rkpq_context ctx - the pq handle of context
 *      rkpq_proc_params *pProcParam - a pointer of the API execution parameters
 * @Return: error code, 0 indicates everything is ok.
 */
int rkpq_proc(rkpq_context ctx, rkpq_proc_params *pProcParam);

/**
 * @Function: rkpq_deinit()
 * @Descrptn: release rkpq_context resource created by rkpq_init().
 * @Params:
 *      rkpq_context ctx - the pq handle of context
 * @Return: error code, 0 indicates everything is ok.
 */
int rkpq_deinit(rkpq_context ctx);

/**
 * @Function: rkpq_query()
 * @Descrptn: query the information about image, buffer or others.
 * @Params:
 *      rkpq_context ctx - the pq handle of context
 *      rkpq_query_cmd cmd - the query command, see rkpq_query_cmd
 *      size_t size - the buffer size of retuned information
 *      void *info - the buffer pointer of retuned information value
 * @Return: error code, 0 indicates everything is ok.
 * @Detail: the detail explanation of the arguments lists below:
 *  |       Query Command               |   Need A Context  |   Return Type     |
 *  | --------------------------------- | ----------------- | ----------------- |
 *  | RKPQ_QUERY_SDK_VERSION            |       no          | rkpq_version_info |
 *  | RKPQ_QUERY_PERF_INFO              |       YES         | rkpq_perf_info    |
 *  | RKPQ_QUERY_IMG_FMT_INPUT_SUPPORT  |       no          | rkpq_imgfmt_info  |
 *  | RKPQ_QUERY_IMG_FMT_OUTPUT_SUPPORT |       no          | rkpq_imgfmt_info  |
 *  | RKPQ_QUERY_IMG_FMT_CHANGE_SUPPORT |       no          | uint32_t          |
 *  | RKPQ_QUERY_IMG_RES_CHANGE_SUPPORT |       no          | uint32_t          |
 *  | RKPQ_QUERY_IMG_COLOR_SPACE_SUPPORT|       no          | rkpq_clrspc_info  |
 *  | RKPQ_QUERY_IMG_BUF_INFO           |       no          | rkpq_imgbuf_info  |
 *  | RKPQ_QUERY_IMG_ALIGNMENT_OCL      |       YES         | uint32_t          |
 *  | RKPQ_QUERY_RKNN_SUPPORT           |       YES         | uint32_t          |
 *  | RKPQ_QUERY_MEAN_LUMA              |       YES         | uint32_t          |
 *  | RKPQ_QUERY_MODULES_SUPPORT        |       YES         | rkpq_module_info  |
 *  | RKPQ_QUERY_3DLUT_AI_TABLE         |       YES         | uint16_t[14739]   |
 */
int rkpq_query(rkpq_context ctx, rkpq_query_cmd cmd, size_t size, void *info);

/**
 * @Function: rkpq_set_loglevel()
 * @Descrptn: set the log level for a pq context
 * @Params:
 *      rkpq_context ctx - the pq handle of context, could be 0 for all rkpq_context
 *      int logLevel - the log level, valid range: {0-OFF, 1-FATAL, 2-ERROR, 3-WARNING, 4-INFO}
 * @Return: error code, 0 indicates everything is ok.
 */
int rkpq_set_loglevel(rkpq_context ctx, int logLevel);

/**
 * @Function: rkpq_set_cache_path()
 * @Descrptn: set the cache data path, for Ocl elements fast initilization.
 * @Params:
 *      rkpq_context ctx - set to NULL before calling rkpq_init()
 *      const char *pPath - the folder path, ends with '/'
 * @Return: error code, 0 indicates everything is ok.
 */
int rkpq_set_cache_path(rkpq_context ctx, const char *pPath);

/**
 * @Function: rkpq_set_default_cfg()
 * @Descrptn: set a specified module configuration to default values.
 * @Params:
 *      void *pModuleConfig - the target configuration of the specified module
 *      rkpq_module module - the specified module
 * @Return: error code, 0 indicates everything is ok.
 */
int rkpq_set_default_cfg(void *pModuleConfig, rkpq_module module);

/**
 * @Function: rkpq_set_default_cfgs()
 * @Descrptn: set all the module configurations to default values if the pointers in rkpq_init_params are valid.
 * @Params:
 *      rkpq_proc_params *pProcParam - a pointer of the API execution parameters
 * @Return: error code, 0 indicates everything is ok.
 */
int rkpq_set_default_cfgs(rkpq_proc_params *pProcParam);


#ifdef __cplusplus
}
#endif


#endif // __RKPQ_API_H_
