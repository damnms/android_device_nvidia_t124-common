/*
 * Copyright (C) 2026 The LineageOS Project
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

/*
 * glgps (Broadcom GPS daemon) calls SensorManager::createEventQueue(String8,
 * int). Android 12 added an attribution tag argument, so the old symbol is
 * gone and the daemon would not load. Forward to the new signature.
 */

#include <sensor/SensorEventQueue.h>
#include <sensor/SensorManager.h>
#include <utils/String16.h>
#include <utils/String8.h>

using android::SensorEventQueue;
using android::SensorManager;
using android::sp;
using android::String16;
using android::String8;

// The mangled C++ name is exported through C linkage on purpose.
#pragma clang diagnostic ignored "-Wreturn-type-c-linkage"

extern "C" sp<SensorEventQueue> _ZN7android13SensorManager16createEventQueueENS_7String8Ei(
        SensorManager* thiz, String8 packageName, int mode) {
    return thiz->createEventQueue(packageName, mode, String16(""));
}
