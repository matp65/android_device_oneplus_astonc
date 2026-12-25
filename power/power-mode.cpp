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

#include <charconv>
#include <cstdint>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>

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

static bool setDoubleTapViaService(bool enabled) {
    using namespace OplusTouchConstants;
    const std::string instance = std::string(IOplusTouch::descriptor) + "/default";
    auto touch = IOplusTouch::fromBinder(
            ndk::SpAIBinder(AServiceManager_checkService(instance.c_str())));
    if (!touch) {
        LOG(WARNING) << "OPlus touch service unavailable for double tap to wake";
        return false;
    }

    // On Synaptics HBP, node 1 gates all gestures. Node 21 is the OPlus
    // gesture mask, read as hex and written as decimal by TouchscreenGesture.
    std::string raw;
    const auto status = touch->touchReadNodeFile(DEFAULT_TP_IC_ID, DOUBLE_TAP_INDEP_NODE, &raw);
    if (!status.isOk()) {
        LOG(WARNING) << "Failed to read OPlus gesture mask: " << status.getDescription();
        return false;
    }

    std::string_view hex(raw);
    constexpr std::string_view whitespace = " \t\r\n";
    const auto first = hex.find_first_not_of(whitespace);
    if (first == std::string_view::npos) {
        LOG(WARNING) << "Empty OPlus gesture mask";
        return false;
    }
    hex = hex.substr(first, hex.find_last_not_of(whitespace) - first + 1);
    if (hex.substr(0, 2) == "0x" || hex.substr(0, 2) == "0X") hex.remove_prefix(2);
    uint32_t mask = 0;
    const auto end = hex.data() + hex.size();
    const auto parsed = std::from_chars(hex.data(), end, mask, 16);
    if (parsed.ec != std::errc{} || parsed.ptr != end) {
        LOG(WARNING) << "Invalid OPlus gesture mask, leaving gestures unchanged";
        return false;
    }

    const auto writeNode = [&](int node, const std::string& value) {
        int32_t result = -1;
        const auto rc = touch->touchWriteNodeFile(DEFAULT_TP_IC_ID, node, value, &result);
        if (rc.isOk() && result >= 0) return true;
        LOG(WARNING) << "Failed to set OPlus touch node " << node << ": "
                     << rc.getDescription() << ", result=" << result;
        return false;
    };
    mask = enabled ? mask | DOUBLE_TAP_GESTURE : mask & ~DOUBLE_TAP_GESTURE;
    // Keep the gate open for single tap, draw gestures and subsequent HAL updates.
    return writeNode(DOUBLE_TAP_ENABLE_NODE, "1") &&
           writeNode(DOUBLE_TAP_INDEP_NODE, std::to_string(mask));
}

bool setDeviceSpecificMode(Mode type, bool enabled) {
    if (type != Mode::DOUBLE_TAP_TO_WAKE && (type != Mode::INTERACTIVE || enabled)) {
        return false;
    }

    static std::mutex lock;
    static std::optional<bool> pending;
    std::lock_guard guard(lock);
    // If touchDaemon was not ready at boot, retry the latest request at screen off.
    if (type == Mode::DOUBLE_TAP_TO_WAKE) pending = enabled;
    if (!pending.has_value() || !setDoubleTapViaService(*pending)) return false;
    pending.reset();
    return type == Mode::DOUBLE_TAP_TO_WAKE;
}

}  // namespace aidl::google::hardware::power::impl::pixel
