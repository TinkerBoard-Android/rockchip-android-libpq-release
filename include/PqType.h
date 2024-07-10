/*
 * Copyright (C) 2016 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#pragma once

#include <stdint.h>
#include <string>
#include <map>
#include <vector>
#include <utils/Trace.h>
#include <cutils/properties.h>
#include <time.h>
#include "autofd.h"
#ifdef USE_LIBPQ_HWPQ
#include "rkhwpq_api.h"
#endif

namespace android {

#define PQ_MAGIC 0x83991906
#define PQ_VERSION "Pq-1.2.37"
#define PQ_VERSION_NAME "vendor.tvinput.rkpq.version"
#define PQ_DEBUG_NAME "vendor.tvinput.rkpq.log"
#define PROPERTY_MEAN_LUMA "vendor.tvinput.rkpq.mean.luma"

#define PQ_ALOGE(x, ...)  \
    ALOGE("%s,line=%d " x ,__FUNCTION__,__LINE__, ##__VA_ARGS__)

#define PQ_ALOGW(x, ...)  \
    ALOGW("%s,line=%d " x ,__FUNCTION__,__LINE__, ##__VA_ARGS__)

#define PQ_ALOGI(x, ...)  \
    ALOGI("%s,line=%d " x ,__FUNCTION__,__LINE__, ##__VA_ARGS__)

#define PQ_ALOGD_IF(x, ...)  \
    ALOGD_IF(PqLogLevel(), "%s,line=%d " x ,__FUNCTION__,__LINE__, ##__VA_ARGS__)

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

int UpdatePqLogLevel();
bool PqLogLevel();

enum PqError {
    PqNone = 0,
    PqBadVersion,
    PqBadStage,
    PqBadParameter,
    PqUnSupported,
    PqUnSucess,
    PqUnInit,
};

enum PqStage {
    PQ_UN_INIT = 0,
    PQ_INIT_SUCCESS,
    PQ_VERITY_SRC_SUCCESS,
    PQ_VERITY_DST_SUCCESS,
};

enum PqInitState {
    RKSWPQ_UN_INIT = 0,
    RKSWPQ_INITING,
    RKSWPQ_INIT_SUCCESS,
};

enum PqBufferMask {
    PQ_BUFFER_NONE = 0,
    PQ_AFBC_FORMATE = 1 << 1
};

struct PqVersion{
  int iMajor_;
  int iMinor_;
  int iPatchLevel_;
};

class PqRect{
public:
  int iLeft_;
  int iTop_;
  int iRight_;
  int iBottom_;

  int Width() const {return iRight_ - iLeft_; };
  int Height() const {return iBottom_ - iTop_; };

  PqRect() = default;
  PqRect(const PqRect& rhs){
    iLeft_   = rhs.iLeft_;
    iTop_    = rhs.iTop_;
    iRight_  = rhs.iRight_;
    iBottom_ = rhs.iBottom_;
  };

  PqRect& operator=(const PqRect& rhs){
    iLeft_   = rhs.iLeft_;
    iTop_    = rhs.iTop_;
    iRight_  = rhs.iRight_;
    iBottom_ = rhs.iBottom_;
    return *this;
  };

  bool isValid() const {
    return Width() > 0 && Height() > 0;
  };
};

class DisplayStatus{
public:
  struct LayerBufferInfo{
    PqRect intRect_;// 预处理（合成/缩放）后的目标图像区域
    PqRect srcRect_;// 预合成前源数据区域
    uint32_t uFourccFormat_;//图层格式（合成前）
    int iHalFormat_;
    uint32_t uTransform_;//Android标准的图层旋转/mirror
    int32_t uDataSpace_;//Android标准的dataspace定义
    std::string sLayerName_;
    uint32_t reserve[10];
    std::map<int,std::vector<uint8_t>> miscInfo;//预留其他复杂属性位置，属性ID+属性数据
  };
  struct PlaneInfo{
    enum PQ_LayerType{
      PQ_LAYER_TYPE_UNKNOWN=0,
      PQ_LAYER_TYPE_VIDEO,//纯视频
      PQ_LAYER_TYPE_VIDEO_TRANSFORM,//纯视频，可能存在旋转/缩放
      PQ_LAYER_TYPE_UI,//UI场景
      PQ_LAYER_TYPE_VIDEO_WITH_UI,//视频+UI，视频可能存在旋转/缩放/UI叠加
      PQ_LAYER_TYPE_OTHER//HWC侧有进行复杂后处理（视频区域可能存在变形，梯形/网格畸变等）
    };
    enum PlaneMaskType{
      PLANE_TYPE_CLUSTER,
      PLANE_TYPE_ESMART,
      PLANE_TYPE_SMART
    };
    struct PlaneType{
      PlaneMaskType type;
      int type_id;
      int win_id;
    };
    int iZpos_;
    PQ_LayerType iLayerType_ = PQ_LAYER_TYPE_VIDEO;//图层类型
    PqRect VopSrcRect_;//源buffer区域
    PqRect VopDstRect_;//目标显示区域
    uint32_t uFourccFormat_;//图层格式
    int iHalFormat_;
    uint64_t uModifier_;//内核中drm定义的modifier
    uint32_t uTransform_;//Android标准的图层旋转/mirror
    int32_t uDataSpace_;//Android标准的dataspace定义
    std::string sLayerName_;
    PlaneType PlaneType_;//目标的VOP图层
    std::vector<LayerBufferInfo> vecComposeInfo_;
    uint32_t reserve[4];//预留参数
    std::map<int,std::vector<uint8_t>> miscInfo_;//预留其他复杂属性位置，属性ID+属性数据
  };
  //配置版本
  uint32_t uVersion_;
  uint32_t uSocId_;
  int iPqZpos = -1;//做Pq图层的z坐标,如果为-1表示整个结构未初始化
  std::map<int,PlaneInfo> mapPlaneInfo_;//key为z坐标
  //VOP显示输出分辨率
  int iResolutionWidth_;
  int iResolutionHeight_;
  //低延迟模式
  bool mIsLowLatency_ = true;
  uint32_t reserve[4];//预留参数
  std::map<int,std::vector<uint8_t>> miscInfo_;//预留其他复杂属性位置，属性ID+属性数据
  // DisplayStatus() = default;
  // DisplayStatus(const DisplayStatus& rhs){

  //   mIsLowLatency_          = rhs.mIsLowLatency_;
  // };

  // DisplayStatus& operator=(const DisplayStatus& rhs){
  //   iGpuVideoLayerWidth_    = rhs.iGpuVideoLayerWidth_;
  //   iGpuVideoLayerHeight_   = rhs.iGpuVideoLayerHeight_;
  //   iGpuDisplayWidth_       = rhs.iGpuDisplayWidth_;
  //   iGpuDisplayHeight_      = rhs.iGpuDisplayHeight_;
  //   mHasGpuOverlay_         = rhs.mHasGpuOverlay_;

  //   iVopLayerInWidth_       = rhs.iVopLayerInWidth_;
  //   iVopLayerInHeight_      = rhs.iVopLayerInHeight_;
  //   iVopLayerOutWidth_      = rhs.iVopLayerOutWidth_;
  //   iVopLayerOutHeight_     = rhs.iVopLayerOutHeight_;
  //   iVopPostWidth_          = rhs.iVopPostWidth_;
  //   iVopPostHeight_         = rhs.iVopPostHeight_;
  //   mHasVopOverlay_         = rhs.mHasVopOverlay_;

  //   mIsLowLatency_          = rhs.mIsLowLatency_;
  //   return *this;
  // };
};

class PqBufferInfo{
public:
  int iFd_;
  int iWidth_;
  int iHeight_;
  int iFormat_;
  int iStride_;
  int iHeightStride_;
  uint64_t uBufferId_;
  uint64_t uDataSpace_;
  uint64_t uBufferMask_;

  PqBufferInfo() = default;
  PqBufferInfo(const PqBufferInfo& rhs){
    iFd_     = rhs.iFd_;
    iWidth_  = rhs.iWidth_;
    iHeight_ = rhs.iHeight_;
    iFormat_ = rhs.iFormat_;
    iStride_ = rhs.iStride_;
    iHeightStride_ = rhs.iHeightStride_;
    uBufferId_ = rhs.uBufferId_;
    uDataSpace_ =  rhs.uDataSpace_;
    uBufferMask_ =  rhs.uBufferMask_;

  };

  PqBufferInfo& operator=(const PqBufferInfo& rhs){
    iFd_     = rhs.iFd_;
    iWidth_  = rhs.iWidth_;
    iHeight_ = rhs.iHeight_;
    iFormat_ = rhs.iFormat_;
    iStride_ = rhs.iStride_;
    iHeightStride_ = rhs.iHeightStride_;
    uBufferId_ = rhs.uBufferId_;
    uDataSpace_ =  rhs.uDataSpace_;
    uBufferMask_ =  rhs.uBufferMask_;
    return *this;
  };

  bool isValid() const {
    return iFd_ > 0 &&
           iWidth_ > 0 &&
           iHeight_ > 0 &&
           iStride_ > 0 &&
           iFormat_ > 0;
  }
};

class PqImageInfo{
public:
  PqBufferInfo mBufferInfo_;
  PqRect mCrop_;
  UniqueFd mAcquireFence_;
  bool mValid;
  PqImageInfo() = default;
  PqImageInfo(const PqImageInfo& rhs){
    mBufferInfo_ = rhs.mBufferInfo_;
    mCrop_ = rhs.mCrop_;
    mAcquireFence_ = rhs.mAcquireFence_.Dup();
  };

  PqImageInfo& operator=(const PqImageInfo& rhs){
    mBufferInfo_ = rhs.mBufferInfo_;
    mCrop_ = rhs.mCrop_;
    mAcquireFence_ = rhs.mAcquireFence_.Dup();
    return *this;
  };
};

#ifdef USE_LIBPQ_HWPQ
class HwPqImageInfo{
public:
  PqBufferInfo mBufferInfo_;
  PqRect mCrop_;
  UniqueFd mAcquireFence_;
  bool mValid;
  void * mVirtualAddress_;
  rk_hwpq_reg * mRkHwpqReg_;
  bool mNeedAllocNewBuffer_;
  int iMetaDataFd_;
  int64_t iMetaDataOffset_;
  int64_t iMetaDataSize_;
  std::shared_ptr<android::DisplayStatus> mDisplayStatus_;
  int iRotation_;
  bool mIsFbcdFormat_;
  HwPqImageInfo() = default;
  HwPqImageInfo(const HwPqImageInfo& rhs){
    mBufferInfo_ = rhs.mBufferInfo_;
    mCrop_ = rhs.mCrop_;
    mAcquireFence_ = rhs.mAcquireFence_.Dup();
    mVirtualAddress_ = rhs.mVirtualAddress_;
    mRkHwpqReg_ = rhs.mRkHwpqReg_;
    mNeedAllocNewBuffer_ = rhs.mNeedAllocNewBuffer_;
    iMetaDataFd_ = rhs.iMetaDataFd_;
    iMetaDataOffset_ = rhs.iMetaDataOffset_;
    iMetaDataSize_ = rhs.iMetaDataSize_;
    mDisplayStatus_ = rhs.mDisplayStatus_;
    iRotation_ = rhs.iRotation_;
    mIsFbcdFormat_ = rhs.mIsFbcdFormat_;
  };

  HwPqImageInfo& operator=(const HwPqImageInfo& rhs){
    mBufferInfo_ = rhs.mBufferInfo_;
    mCrop_ = rhs.mCrop_;
    mAcquireFence_ = rhs.mAcquireFence_.Dup();
    mVirtualAddress_ = rhs.mVirtualAddress_;
    mRkHwpqReg_ = rhs.mRkHwpqReg_;
    mNeedAllocNewBuffer_ = rhs.mNeedAllocNewBuffer_;
    iMetaDataFd_ = rhs.iMetaDataFd_;
    iMetaDataOffset_ = rhs.iMetaDataOffset_;
    iMetaDataSize_ = rhs.iMetaDataSize_;
    mDisplayStatus_ = rhs.mDisplayStatus_;
    iRotation_ = rhs.iRotation_;
    mIsFbcdFormat_ = rhs.mIsFbcdFormat_;
    return *this;
  };
};

struct HwPqPreInfo{
  bool mHasVdppInfo_;
  uint8_t* pHistData;
  bool mHasAipqSdInfo_;
  float mfSDCurrTypeScores[3];
  float mfSDCurrSceneContents[5];
  int mVdppRunMode_;
  int reserve1[4];
};
#endif

class PqContext {
public:
  int mMagic_;
  PqVersion mVersion_;
  PqStage mStage_;
  PqImageInfo mSrc_;
  PqImageInfo mDst_;
#ifdef USE_LIBPQ_HWPQ
  HwPqImageInfo mHwPqSrc_;
  HwPqImageInfo mHwPqDst_;
  HwPqPreInfo mHwPqPreInfo_;
#endif
  float mEnhancementRate_;
};

class PqBackendContext {
public:
  int mMagic_;
  PqVersion mVersion_;
  PqStage mStage_;
  PqImageInfo mSrc_;
  PqImageInfo mDst_;
#ifdef USE_LIBPQ_HWPQ
  HwPqImageInfo mHwPqSrc_;
  HwPqImageInfo mHwPqDst_;
  HwPqPreInfo mHwPqPreInfo_;
#endif
  int iFenceTimeline_;
  UniqueFd ufCurrentFinishFence_;
  UniqueFd ufAcquireFence_;

  PqBackendContext(const PqContext ac):
    mMagic_(ac.mMagic_),
    mVersion_(ac.mVersion_),
    mStage_(ac.mStage_),
    mSrc_(ac.mSrc_),
    mDst_(ac.mDst_),
#ifdef USE_LIBPQ_HWPQ
    mHwPqSrc_(ac.mHwPqSrc_),
    mHwPqDst_(ac.mHwPqDst_),
    mHwPqPreInfo_(ac.mHwPqPreInfo_),
#endif
    iFenceTimeline_(0) {};
};

} // namespace android
