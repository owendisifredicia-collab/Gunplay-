LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := Gunplay64
LOCAL_SRC_FILES := src/main.cpp vendor/aml/mod/config.cpp vendor/aml/mod/logger.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/vendor/aml $(LOCAL_PATH)/vendor/aml/include $(LOCAL_PATH)/vendor/aml-psdk
LOCAL_CPPFLAGS += -std=c++17 -O2 -fno-exceptions -fno-rtti
LOCAL_LDLIBS += -llog
include $(BUILD_SHARED_LIBRARY)
