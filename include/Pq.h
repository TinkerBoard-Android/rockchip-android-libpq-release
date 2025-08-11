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

#include "autolock.h"
#include "PqType.h"
#include "PqBackend.h"
#include "rkpq.h"

namespace android {

class Pq {
public:
  static Pq* Get() { return GetInstance(); }
  Pq();
  ~Pq();
  Pq(const Pq&)=delete;
  Pq& operator=(const Pq&)=delete;

  // Init Context info
  int InitCtx(PqContext &ctx);
  // Set src-image info
  int SetSrcImage(PqContext &ctx, const PqImageInfo &src);
  // Set dst-image info
  int SetDstImage(PqContext &ctx, const PqImageInfo &dst);
  // Run and get FinishFence
  int Run(const PqContext &ctx);
  // Run and get FinishFence
  int RunAsync(const PqContext &ctx, int *outFence);
  // Deinit pq
  int DeInit();
  // Init pq
  int Init(const char *version_str);
  int setAcmEnable(bool enable);
  bool getAcmEnable();
  int setDciEnable(bool enable);
  bool getDciEnable();
  int setSharpEnable(bool enable);
  bool getSharpEnable();
  int updatePqConfig(const char* path);
  uint32_t getDimmingSize(const uint32_t crtc_id);
  int getDimmingConfig(const uint32_t crtc_id, uint8_t* uSpiBuffAddr, uint32_t* uSpiProtLength);
  int getDimmingConfig(const PqImageInfo &src, uint8_t* uSpiBuffAddr, uint32_t* uSpiProtLength);
#ifdef USE_LIBPQ_HWPQ
  // Set hwpq src-image info
  int SetHwPqSrcImage(const HwPqImageInfo &src, HwPqImageInfo &dst, bool *needAllocNewBuffer);
  // Set hwpq dst-image info
  int SetHwPqDstImage(const HwPqImageInfo &dst);
  // RunHwPq
  int RunHwPq();
  // RunHwPqAsync
  int RunHwPqAsync(int *releaseFence, int acquireFence = -1);
  // get luma avg
  int getLumaAvg(const HwPqImageInfo &src, int *releaseFence);
  // Query pq info
  int Query(const HwPqImageInfo &src, HwPqImageInfo &dst, bool *needAllocNewBuffer);
  // Get hwpq reg config
  int getHwPqRegConfig(rk_hwpq_reg *reg);
#endif

private:
  int Init();
  static Pq* GetInstance(){
    static Pq pq;
    if(pq.Init())
      return NULL;
    else
      return &pq;
  }
  // Verify dlss context
  int VerifyCtx(const PqContext &ctx, const PqStage stage);
  // Verify src info
  int VerifySrcInfo(PqContext &ctx, const PqImageInfo &src);
  // Verify dst info
  int VerifyDstInfo(PqContext &ctx, const PqImageInfo &dst);
  // Dump Ctx info
  int DumpCtx(const PqContext &ctx);
#ifdef USE_LIBPQ_HWPQ
  // Verify hwpq src info
  int VerifyHwPqSrcInfo(PqContext &ctx, const HwPqImageInfo &src);
  // Verify hwpq dst info
  int VerifyHwPqDstInfo(PqContext &ctx, const HwPqImageInfo &dst);
  // Verify vdpp work mode
  int VerifyVdppWorkMode(const HwPqImageInfo &src);
  // Parse Hwpq Meta data
  void ParseHwpqMetaData(PqContext &ctx, const HwPqImageInfo &src);
#endif
  PqError bInitState_;
  PqVersion mVersion_;
  PqBackend mPqBackend_;
  PqContext mPqContext_;
  mutable pthread_mutex_t mLock_;
  std::unique_ptr<rkpq> mRkpq_;
  bool mRkpqInited_;
};
} //namespace android
