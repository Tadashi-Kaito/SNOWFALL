LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc
ifeq ($(TARGET_ARCH_ABI), armeabi-v7a)
    LOCAL_MODULE := DamzSnowfall
    LOCAL_CFLAGS += -mfloat-abi=softfp
else
    LOCAL_MODULE := DamzSnowfall64
endif

LOCAL_SRC_FILES := src/aml_plugin.cpp src/simulation.cpp mod/logger.cpp mod/config.cpp
LOCAL_C_INCLUDES += $(LOCAL_PATH)/include $(LOCAL_PATH)/psdk
LOCAL_CFLAGS += -DNDEBUG
LOCAL_CPPFLAGS += -std=c++17 -O2 -Wall -Wextra
LOCAL_LDLIBS += -llog

include $(BUILD_SHARED_LIBRARY)
