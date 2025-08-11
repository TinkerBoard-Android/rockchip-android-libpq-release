#pragma once

#include "PqType.h"

namespace android {

class LocalDimmingUtils {
public:
    static uint32_t getDimmingSize(const uint32_t crtc_id);
    static int readDimmingNode(const char* path);
    static int getDimmingData(const uint32_t crtc_id, int* brightness_bpc, int* brightness_max, int* zone_max);
    static int getDimmingData(const uint32_t crtc_id, int* brightness_bpc, int* brightness_max, int* brightness_min,
        int* hzone_num, int* vzone_num, int* zone_max, int* magic_num);
};

} // namespace android
