/*
 * Copyright (C) 2026 The Android Open Source Project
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

#include "AtQueryHelper.h"
#include <log/log_radio.h>
#include "atCmds.h"

namespace aidl {
namespace android {
namespace hardware {
namespace radio {
namespace implementation {

std::optional<std::string> queryAtr(const AtChannel::RequestPipe& requestPipe,
                                    AtChannel::Conversation& conversation) {
    AtResponsePtr response =
        conversation(requestPipe, atCmds::getATR,
                     [](const AtResponse& response) -> bool {
                        return response.holds<AtResponse::CATR>() ||
                               response.holds<AtResponse::CmeError>() ||
                               response.isERROR();
                     });
    if (!response || response->isParseError()) {
        RLOGE("Failed to get ATR from simulator");
    } else if (const auto* catr = response->get_if<AtResponse::CATR>()) {
        return catr->atr;
    } else if (response->isERROR() || response->holds<AtResponse::CmeError>()) {
        RLOGE("Simulator returned error for ATR query");
    }
    return std::nullopt;
}

std::optional<std::string> queryEid(const AtChannel::RequestPipe& requestPipe,
                                    AtChannel::Conversation& conversation) {
    AtResponsePtr response =
        conversation(requestPipe, atCmds::getEID,
                     [](const AtResponse& response) -> bool {
                        return response.holds<AtResponse::CEID>() ||
                               response.holds<AtResponse::CmeError>() ||
                               response.isERROR();
                     });
    if (!response || response->isParseError()) {
        RLOGE("Failed to get EID from simulator");
    } else if (const auto* ceid = response->get_if<AtResponse::CEID>()) {
        return ceid->eid;
    } else if (response->isERROR() || response->holds<AtResponse::CmeError>()) {
        RLOGE("Simulator returned error for EID query");
    }
    return std::nullopt;
}

}  // namespace implementation
}  // namespace radio
}  // namespace hardware
}  // namespace android
}  // namespace aidl
