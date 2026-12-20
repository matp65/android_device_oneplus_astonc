/*
 * Copyright (C) 2024 The LineageOS Project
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

#include <OplusTouchConstants.h>
#include <aidl/android/hardware/power/Mode.h>
#include <aidl/vendor/oplus/hardware/touch/IOplusTouch.h>
#include <android-base/logging.h>
#include <android/binder_manager.h>

#include <string>

namespace aidl::google::hardware::power::impl::pixel {

using ::aidl::android::hardware::power::Mode;
using ::aidl::vendor::oplus::hardware::touch::IOplusTouch;

bool isDeviceSpecificModeSupported(Mode type, bool* supported) {
    if (type != Mode::DOUBLE_TAP_TO_WAKE) {
        return false;
    }
    *supported = true;
    return true;
}

bool setDeviceSpecificMode(Mode type, bool enabled) {
    if (type != Mode::DOUBLE_TAP_TO_WAKE) {
        return false;
    }

    const std::string instance = std::string(IOplusTouch::descriptor) + "/default";
    auto touch = IOplusTouch::fromBinder(
            ndk::SpAIBinder(AServiceManager_checkService(instance.c_str())));
    if (!touch) {
        LOG(WARNING) << "OPlus touch service unavailable for double tap to wake";
        return false;
    }

    // The v2 driver updates only DOU_TAP under its lock. Writing the entire
    // double_tap_enable_indep mask here would race the gesture HAL.
    int32_t result = -1;
    const auto status = touch->touchWriteNodeFile(OplusTouchConstants::DEFAULT_TP_IC_ID,
                                                 OplusTouchConstants::DOUBLE_TAP_ENABLE_NODE,
                                                 enabled ? "1" : "0", &result);
    if (!status.isOk() || result < 0) {
        LOG(WARNING) << "Failed to set double tap to wake, status=" << status.getDescription()
                     << ", result=" << result;
        return false;
    }
    return true;
}

}  // namespace aidl::google::hardware::power::impl::pixel
