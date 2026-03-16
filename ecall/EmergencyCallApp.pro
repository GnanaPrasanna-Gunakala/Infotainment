QT += quick androidextras serialport

CONFIG += c++11 debug
DEFINES += QT_MESSAGELOGCONTEXT

SOURCES += \
    main.cpp \
    callmanager.cpp

HEADERS += \
    callmanager.h

RESOURCES += Resources.qrc

android {
    QT += androidextras
    ANDROID_PACKAGE_SOURCE_DIR = $$PWD/android
    ANDROID_BUILD_TOOLS_VERSION = 36.0.0
    ANDROID_TARGET_SDK_VERSION = 36

    DISTFILES += \
        android/AndroidManifest.xml

    contains(ANDROID_TARGET_ARCH,armeabi-v7a) {
        ANDROID_EXTRA_LIBS =
    }
}
