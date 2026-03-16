//callmanager.h file
/*#ifndef CALLMANAGER_H
#define CALLMANAGER_H

#include <QObject>

class CallManager : public QObject
{
    Q_OBJECT
public:
    // Ensure that the constructor is declared here with the correct signature
    explicit CallManager(QObject *parent = nullptr);

    Q_INVOKABLE void makeCall(const QString &number);
    //Q_INVOKABLE void makeCall(const QString &number);  // Notice the const reference for efficiency
    Q_INVOKABLE QString getLocation();//----> newly added
};

#endif // CALLMANAGER_H
*/
#ifndef CALLMANAGER_H
#define CALLMANAGER_H

#include <QObject>
#include <QString>

#ifdef Q_OS_ANDROID
#include <QtAndroidExtras/QAndroidJniObject>
#include <QtAndroidExtras/QtAndroid>
#endif

class CallManager : public QObject
{
    Q_OBJECT
public:
    explicit CallManager(QObject *parent = nullptr);

    Q_INVOKABLE void makeCall(const QString &number);
    Q_INVOKABLE void sendEmergencySms(const QString &number, const QString &message);
    Q_INVOKABLE QString getLocation();  // example location

private:
#ifdef Q_OS_ANDROID
    bool checkAndRequestPermission(const QString &permission);
#endif
};

#endif // CALLMANAGER_H
