#include <jni.h>
#include <android/log.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace {

constexpr const char* kLogTag = "NATIVE_GUARD";

bool checkTraceState() {
    FILE* statusFile = std::fopen("/proc/self/status", "r");
    if (statusFile == nullptr) {
        __android_log_print(ANDROID_LOG_WARN, kLogTag, "Unable to open process status");
        return false;
    }

    char line[256];
    bool traced = false;

    while (std::fgets(line, sizeof(line), statusFile) != nullptr) {
        if (std::strncmp(line, "TracerPid:", 10) == 0) {
            int tracerPid = std::atoi(line + 10);
            traced = tracerPid > 0;
            __android_log_print(ANDROID_LOG_INFO, kLogTag, "Trace state checked: pid=%d", tracerPid);
            break;
        }
    }

    std::fclose(statusFile);
    return traced;
}

bool lineHasSuspiciousMarker(const char* line) {
    const char* markers[] = {
            "frida",
            "gum-js-loop",
            "gdbserver",
            "lldb-server",
            "xposed",
            "substrate",
            "magisk",
            "riru",
            "zygisk"
    };

    for (const char* marker : markers) {
        if (std::strstr(line, marker) != nullptr) {
            __android_log_print(ANDROID_LOG_WARN, kLogTag, "Map marker matched: %s", marker);
            return true;
        }
    }

    return false;
}

bool scanLoadedMaps() {
    FILE* mapsFile = std::fopen("/proc/self/maps", "r");
    if (mapsFile == nullptr) {
        __android_log_print(ANDROID_LOG_WARN, kLogTag, "Unable to open loaded maps");
        return false;
    }

    char line[512];
    bool suspicious = false;

    while (std::fgets(line, sizeof(line), mapsFile) != nullptr) {
        if (lineHasSuspiciousMarker(line)) {
            suspicious = true;
            break;
        }
    }

    std::fclose(mapsFile);
    __android_log_print(ANDROID_LOG_INFO, kLogTag, "Loaded map scan result: %s",
                        suspicious ? "flagged" : "clear");
    return suspicious;
}

bool evaluateNativeSecurity() {
    bool traced = checkTraceState();
    bool mapFinding = scanLoadedMaps();
    bool suspicious = traced || mapFinding;

    __android_log_print(ANDROID_LOG_INFO, kLogTag, "Native security status: %s",
                        suspicious ? "suspicious" : "normal");
    return suspicious;
}

int factorialOf(int n) {
    if (n < 0 || n > 12) {
        __android_log_print(ANDROID_LOG_WARN, kLogTag, "Rejected factorial input: %d", n);
        return -1;
    }

    int result = 1;
    for (int value = 2; value <= n; ++value) {
        result *= value;
    }

    return result;
}

}  // namespace

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_nativeguardapp_MainActivity_getNativeGreeting(
        JNIEnv* env,
        jobject /* this */) {
    __android_log_print(ANDROID_LOG_INFO, kLogTag, "Greeting requested through JNI");
    std::string greeting = "Native bridge is online";
    return env->NewStringUTF(greeting.c_str());
}

extern "C" JNIEXPORT jint JNICALL
Java_com_example_nativeguardapp_MainActivity_computeFactorial(
        JNIEnv* /* env */,
        jobject /* this */,
        jint n) {
    int result = factorialOf(static_cast<int>(n));
    __android_log_print(ANDROID_LOG_INFO, kLogTag, "Factorial request n=%d result=%d", n, result);
    return result;
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_nativeguardapp_MainActivity_isEnvironmentSuspicious(
        JNIEnv* /* env */,
        jobject /* this */) {
    return evaluateNativeSecurity() ? JNI_TRUE : JNI_FALSE;
}
