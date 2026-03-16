/*#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDebug>
#include <QDir>
#include <QResource>
#include <QFile>
#include "callmanager.h"

#ifdef Q_OS_ANDROID
#include <QtAndroid>
#include <QAndroidJniObject>
#endif

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    qDebug() << "========== EMERGENCY CALL APP STARTED ==========";
    qDebug() << "Current working directory:" << QDir::currentPath();

#ifdef Q_OS_ANDROID
    qDebug() << "Platform: Android - checking permissions";

    // Check and request CALL_PHONE permission
    //NEWLY ADDED
    QtAndroid::requestPermissionsSync(QStringList() << "android.permission.CALL_PHONE");

    QtAndroid::PermissionResult r = QtAndroid::checkPermission("android.permission.CALL_PHONE");
    qDebug() << "Initial CALL_PHONE permission status:"
             << (r == QtAndroid::PermissionResult::Granted ? "GRANTED" : "DENIED");

    if (r != QtAndroid::PermissionResult::Granted) {
        qDebug() << "Requesting CALL_PHONE permission...";
        auto result = QtAndroid::requestPermissionsSync(QStringList() << "android.permission.CALL_PHONE");

        if (result.contains("android.permission.CALL_PHONE")) {
            QtAndroid::PermissionResult r2 = result.value("android.permission.CALL_PHONE");
            qDebug() << "Permission request result:"
                     << (r2 == QtAndroid::PermissionResult::Granted ? "GRANTED" : "DENIED");
        }
    }
#else
    qDebug() << "Platform: Desktop";
#endif

    // List all available resources for debugging
    qDebug() << "Available resources in :/ :";
    QStringList resources = QDir(":").entryList();
    foreach (const QString &path, resources) {
        qDebug() << "  :/" << path;
    }

    // Check if main.qml exists in resources
    bool mainQmlExists = QFile::exists(":/main.qml");
    qDebug() << "Resource :/main.qml exists:" << mainQmlExists;

    // If not found, check alternative paths
    if (!mainQmlExists) {
        qDebug() << "Checking alternative paths:";
        qDebug() << "  :/qml/main.qml exists:" << QFile::exists(":/qml/main.qml");
        qDebug() << "  :/resources/main.qml exists:" << QFile::exists(":/resources/main.qml");
        qDebug() << "  main.qml (local) exists:" << QFile::exists("main.qml");
    }

    QQmlApplicationEngine engine;

    qDebug() << "Creating CallManager...";
    CallManager callManager;

    qDebug() << "Setting context property...";
    engine.rootContext()->setContextProperty("CallManager", &callManager);

    // Try multiple possible paths for QML
    QStringList possiblePaths;
    possiblePaths << "qrc:/main.qml"
                  << "qrc:///main.qml"
                  << "qrc:/qml/main.qml"
                  << "qrc:///qml/main.qml"
                  << "main.qml";

    bool loaded = false;
    for (const QString &path : possiblePaths) {
        qDebug() << "Attempting to load:" << path;
        engine.load(QUrl(path));

        if (!engine.rootObjects().isEmpty()) {
            qDebug() << "SUCCESS! Loaded from:" << path;
            loaded = true;
            break;
        }
    }

    if (!loaded) {
        qDebug() << "ERROR: Failed to load QML from any path!";
        qDebug() << "Please check that main.qml is in the resources.";
        return -1;
    }

    qDebug() << "========== APP RUNNING SUCCESSFULLY ==========";

    return app.exec();
}
*/
//main.cpp file
/*#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDebug>
#include <QDir>
#include <QFile>
#include "callmanager.h"
#ifdef Q_OS_ANDROID
#include <QtAndroid>
#include <QAndroidJniObject>
#endif

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    qDebug() << "========== EMERGENCY CALL APP STARTED ==========";
    qDebug() << "Current working directory:" << QDir::currentPath();

#ifdef Q_OS_ANDROID
    qDebug() << "Platform: Android - requesting permissions";

    // ✅ Request all required permissions at once
    QStringList permissions;
    permissions << "android.permission.CALL_PHONE"
                << "android.permission.SEND_SMS"
                << "android.permission.ACCESS_FINE_LOCATION";

    auto results = QtAndroid::requestPermissionsSync(permissions);

    for (auto it = results.begin(); it != results.end(); ++it) {
        qDebug() << "Permission:" << it.key()
        << (it.value() == QtAndroid::PermissionResult::Granted ? "GRANTED" : "DENIED");
    }

#else
    qDebug() << "Platform: Desktop";
#endif

    // Debug: List resources
    qDebug() << "Available resources in :/ :";
    QStringList resources = QDir(":").entryList();
    foreach (const QString &path, resources) {
        qDebug() << "  :/" << path;
    }

    // Check if main.qml exists
    bool mainQmlExists = QFile::exists(":/main.qml");
    qDebug() << "Resource :/main.qml exists:" << mainQmlExists;

    if (!mainQmlExists) {
        qDebug() << "Checking alternative paths:";
        qDebug() << "  :/qml/main.qml exists:" << QFile::exists(":/qml/main.qml");
        qDebug() << "  :/resources/main.qml exists:" << QFile::exists(":/resources/main.qml");
        qDebug() << "  main.qml (local) exists:" << QFile::exists("main.qml");
    }

    QQmlApplicationEngine engine;

    qDebug() << "Creating CallManager...";
    CallManager callManager;

    qDebug() << "Setting context property...";
    engine.rootContext()->setContextProperty("CallManager", &callManager);

    // Try loading QML from possible paths
    QStringList possiblePaths;
    possiblePaths << "qrc:/main.qml"
                  << "qrc:///main.qml"
                  << "qrc:/qml/main.qml"
                  << "qrc:///qml/main.qml"
                  << "main.qml";

    bool loaded = false;
    for (const QString &path : possiblePaths) {
        qDebug() << "Attempting to load:" << path;
        engine.load(QUrl(path));

        if (!engine.rootObjects().isEmpty()) {
            qDebug() << "SUCCESS! Loaded from:" << path;
            loaded = true;
            break;
        }
    }

    if (!loaded) {
        qDebug() << "ERROR: Failed to load QML from any path!";
        return -1;
    }

    qDebug() << "========== APP RUNNING SUCCESSFULLY ==========";

    return app.exec();
}

*/
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "callmanager.h"
#include <QtAndroid>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // Request runtime permissions for Android
#ifdef Q_OS_ANDROID
    const QVector<QString> permissions = {
        "android.permission.CALL_PHONE",
        "android.permission.SEND_SMS",
        "android.permission.ACCESS_FINE_LOCATION"
    };
    for (const QString &perm : permissions) {
        QtAndroid::requestPermissionsSync(QStringList(perm));
    }
#endif

    CallManager manager;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("callManager", &manager);

    const QUrl url(QStringLiteral("qrc:/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
                         if (!obj && url == objUrl)
                             QCoreApplication::exit(-1);
                     }, Qt::QueuedConnection);

    engine.load(url);

    return app.exec();
}
