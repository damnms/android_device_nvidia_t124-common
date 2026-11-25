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
 * camera.tegra.so (Android 7 era) calls android::IPowerManager::asInterface()
 * from libpowermanager and then IPowerManager::acquireWakeLock() through the
 * old vtable. Android 12+ only has the AIDL android::os::IPowerManager, whose
 * vtable differs. Provide the old interface with the Android 11 method order
 * (IInterface, getInterfaceDescriptor, then the methods below) so the blob's
 * virtual calls land on the right functions. The calls succeed without IPC:
 * the camera HAL then holds no wakelock of its own and sends no power hints.
 */

#define LOG_TAG "camera_power_shim"

#include <binder/IBinder.h>
#include <binder/IInterface.h>
#include <log/log.h>
#include <utils/Errors.h>
#include <utils/String16.h>

namespace android {

class IPowerManager : public IInterface {
  public:
    static sp<IPowerManager> asInterface(const sp<IBinder>& obj);

    // Same order as frameworks/native/include/powermanager/IPowerManager.h
    // on Android 11, after DECLARE_META_INTERFACE's getInterfaceDescriptor().
    virtual const String16& getInterfaceDescriptor() const = 0;
    virtual status_t acquireWakeLock(int flags, const sp<IBinder>& lock, const String16& tag,
                                     const String16& packageName, bool isOneWay) = 0;
    virtual status_t acquireWakeLockWithUid(int flags, const sp<IBinder>& lock,
                                            const String16& tag, const String16& packageName,
                                            int uid, bool isOneWay) = 0;
    virtual status_t releaseWakeLock(const sp<IBinder>& lock, int flags, bool isOneWay) = 0;
    virtual status_t updateWakeLockUids(const sp<IBinder>& lock, int len, const int* uids,
                                        bool isOneWay) = 0;
    virtual status_t powerHint(int hintId, int data) = 0;
    virtual status_t goToSleep(int64_t event_time_ms, int reason, int flags) = 0;
    virtual status_t reboot(bool confirm, const String16& reason, bool wait) = 0;
    virtual status_t shutdown(bool confirm, const String16& reason, bool wait) = 0;
    virtual status_t crash(const String16& message) = 0;
};

namespace {

class NoopPowerManager : public IPowerManager {
  public:
    explicit NoopPowerManager(const sp<IBinder>& remote) : mRemote(remote) {}

    const String16& getInterfaceDescriptor() const override {
        static const String16 kDescriptor("android.os.IPowerManager");
        return kDescriptor;
    }
    status_t acquireWakeLock(int, const sp<IBinder>&, const String16&, const String16&,
                             bool) override {
        logOnce();
        return OK;
    }
    status_t acquireWakeLockWithUid(int, const sp<IBinder>&, const String16&, const String16&,
                                    int, bool) override {
        logOnce();
        return OK;
    }
    status_t releaseWakeLock(const sp<IBinder>&, int, bool) override { return OK; }
    status_t updateWakeLockUids(const sp<IBinder>&, int, const int*, bool) override { return OK; }
    status_t powerHint(int, int) override { return OK; }
    status_t goToSleep(int64_t, int, int) override { return OK; }
    status_t reboot(bool, const String16&, bool) override { return OK; }
    status_t shutdown(bool, const String16&, bool) override { return OK; }
    status_t crash(const String16&) override { return OK; }

  protected:
    IBinder* onAsBinder() override { return mRemote.get(); }

  private:
    static void logOnce() {
        static bool sLogged = false;
        if (!sLogged) {
            sLogged = true;
            ALOGI("camera.tegra wakelock and power hints are no-ops on this Android version");
        }
    }

    sp<IBinder> mRemote;
};

}  // namespace

sp<IPowerManager> IPowerManager::asInterface(const sp<IBinder>& obj) {
    if (obj == nullptr) return nullptr;
    return sp<NoopPowerManager>::make(obj);
}

}  // namespace android
