/*#include "callmanager.h"
#include <QDebug>
#include <QSerialPort>
#include <QSerialPortInfo>

CallManager::CallManager(QObject *parent)
    : QObject(parent)
{
    qDebug() << "CallManager constructed";
}

void CallManager::makeCall(const QString &number)
{
    qDebug() << "========== MAKECALL CALLED ==========";
    qDebug() << "Number to call:" << number;

#ifdef Q_OS_ANDROID
    qDebug() << "Android detected - Using AT command dialing";

    // ✅ 1️⃣ GET GPS LOCATION FIRST ----->newly added
   //QString locationUrl = getLocation();
    //qDebug() << "Location URL:" << locationUrl;

   // QString smsText = "EMERGENCY! My Location: " + locationUrl;

//----------

    QSerialPort modem;

    // ⚠️ Change this if your modem uses different port
    modem.setPortName("/dev/ttyUSB2");

    modem.setBaudRate(QSerialPort::Baud115200);
    modem.setDataBits(QSerialPort::Data8);
    modem.setParity(QSerialPort::NoParity);
    modem.setStopBits(QSerialPort::OneStop);
    modem.setFlowControl(QSerialPort::NoFlowControl);

    if (!modem.open(QIODevice::ReadWrite))
    {
        qDebug() << "❌ Failed to open modem port!";
        qDebug() << "Error:" << modem.errorString();
        return;
    }

    qDebug() << "✅ Modem port opened successfully";

    // Basic AT check
    modem.write("AT\r");
    modem.waitForBytesWritten(1000);
    modem.waitForReadyRead(2000);
    qDebug() << "Modem Response:" << modem.readAll();

    // Dial command
    QString command = "ATD" + number + ";\r";
    modem.write(command.toUtf8());
    modem.waitForBytesWritten(3000);

    qDebug() << "📞 AT Call command sent:" << command;

    modem.close();

#else
    qDebug() << "Not running on Android";
#endif

    qDebug() << "========== MAKECALL COMPLETED ==========";
}

*/
//callmanager.cpp file
/*#include "callmanager.h"
#include <QDebug>
#include <QSerialPort>
#include <QSerialPortInfo>

#ifdef Q_OS_ANDROID
#include <QtAndroid>
#include <QAndroidJniObject>
#endif

CallManager::CallManager(QObject *parent)
    : QObject(parent)
{
    qDebug() << "CallManager constructed";
}

#ifdef Q_OS_ANDROID
QString CallManager::getLocation()
{
    qDebug() << "Fetching GPS location...";

    QtAndroid::PermissionResult result =
        QtAndroid::checkPermission("android.permission.ACCESS_FINE_LOCATION");

    if (result != QtAndroid::PermissionResult::Granted)
    {
        qDebug() << "❌ Location permission not granted!";
        return "Location Permission Denied";
    }

    QAndroidJniObject activity = QtAndroid::androidActivity();
    if (!activity.isValid())
    {
        qDebug() << "❌ Android activity invalid";
        return "Location Not Available";
    }

    QAndroidJniObject locationService = activity.callObjectMethod(
        "getSystemService",
        "(Ljava/lang/String;)Ljava/lang/Object;",
        QAndroidJniObject::getStaticObjectField(
            "android/content/Context",
            "LOCATION_SERVICE",
            "Ljava/lang/String;").object<jstring>());

    if (!locationService.isValid())
    {
        qDebug() << "❌ Location service invalid";
        return "Location Not Available";
    }

    QAndroidJniObject provider = QAndroidJniObject::fromString("gps");

    QAndroidJniObject location = locationService.callObjectMethod(
        "getLastKnownLocation",
        "(Ljava/lang/String;)Landroid/location/Location;",
        provider.object<jstring>());

    if (!location.isValid())
    {
        qDebug() << "❌ No last known location available";
        return "Location Not Available";
    }

    double latitude = location.callMethod<double>("getLatitude");
    double longitude = location.callMethod<double>("getLongitude");

    QString url = QString("https://maps.google.com/?q=%1,%2")
                      .arg(latitude)
                      .arg(longitude);

    qDebug() << "✅ Location fetched:" << url;

    return url;
}
#endif


void CallManager::makeCall(const QString &number)
{
    qDebug() << "========== MAKECALL CALLED ==========";
    qDebug() << "Number to call:" << number;

#ifdef Q_OS_ANDROID
    qDebug() << "Android detected - Starting eCall sequence";

    // 🔹 1️⃣ Get GPS Location
    QString locationUrl = getLocation();

    QString smsText =
        "🚨 AUTOMOTIVE EMERGENCY ALERT 🚨\n"
        "Driver may be in accident.\n"
        "Vehicle ID: OKT507-ECALL\n"
        "Location:\n" + locationUrl + "\n"
                        "Please respond immediately.";

    qDebug() << "Prepared SMS text:" << smsText;

    // 🔹 2️⃣ Setup Modem
    QSerialPort modem;

    modem.setPortName("/dev/ttyUSB2");
    modem.setBaudRate(QSerialPort::Baud115200);
    modem.setDataBits(QSerialPort::Data8);
    modem.setParity(QSerialPort::NoParity);
    modem.setStopBits(QSerialPort::OneStop);
    modem.setFlowControl(QSerialPort::NoFlowControl);

    if (!modem.open(QIODevice::ReadWrite))
    {
        qDebug() << "❌ Failed to open modem port!";
        qDebug() << "Error:" << modem.errorString();
        return;
    }

    qDebug() << "✅ Modem port opened successfully";

    // 🔹 3️⃣ Basic AT Check
    modem.write("AT\r");
    modem.waitForBytesWritten(1000);
    modem.waitForReadyRead(2000);
    qDebug() << "AT Response:" << modem.readAll();

    // 🔹 4️⃣ Send SMS
    qDebug() << "Sending SMS...";

    modem.write("AT+CMGF=1\r"); // Text mode
    modem.waitForBytesWritten(1000);
    modem.waitForReadyRead(2000);
    qDebug() << modem.readAll();

    QString cmgs = "AT+CMGS=\"" + number + "\"\r";
    modem.write(cmgs.toUtf8());
    modem.waitForBytesWritten(1000);
    modem.waitForReadyRead(2000);
    qDebug() << modem.readAll();

    modem.write(smsText.toUtf8());
    modem.write(QByteArray(1, char(26))); // CTRL+Z
    modem.waitForBytesWritten(3000);
    modem.waitForReadyRead(5000);
    qDebug() << "SMS Response:" << modem.readAll();

    qDebug() << "✅ SMS Sent Successfully";

    // 🔹 5️⃣ Dial Emergency Call
    QString command = "ATD" + number + ";\r";
    modem.write(command.toUtf8());
    modem.waitForBytesWritten(3000);

    qDebug() << "📞 AT Call command sent:" << command;

    modem.close();

#else
    qDebug() << "Not running on Android";
#endif

    qDebug() << "========== MAKECALL COMPLETED ==========";
}
*/

#include "callmanager.h"
#include <QDebug>
#include <QSerialPort>
#include <QSerialPortInfo>

#ifdef Q_OS_ANDROID
#include <QtAndroid>
#include <QAndroidJniObject>
#endif

CallManager::CallManager(QObject *parent)
    : QObject(parent)
{
    qDebug() << "CallManager constructed";
}

#ifdef Q_OS_ANDROID
QString CallManager::getLocation()
{
    qDebug() << "Fetching GPS location...";

    // Check location permission
    QtAndroid::PermissionResult result =
        QtAndroid::checkPermission("android.permission.ACCESS_FINE_LOCATION");

    if (result != QtAndroid::PermissionResult::Granted)
    {
        qDebug() << "❌ Location permission not granted!";
        return "Location Permission Denied";
    }

    QAndroidJniObject activity = QtAndroid::androidActivity();
    if (!activity.isValid())
    {
        qDebug() << "❌ Android activity invalid";
        return "Location Not Available";
    }

    // Get LocationManager service
    QAndroidJniObject locationService = activity.callObjectMethod(
        "getSystemService",
        "(Ljava/lang/String;)Ljava/lang/Object;",
        QAndroidJniObject::getStaticObjectField(
            "android/content/Context",
            "LOCATION_SERVICE",
            "Ljava/lang/String;").object<jstring>());

    if (!locationService.isValid())
    {
        qDebug() << "❌ Location service invalid";
        return "Location Not Available";
    }

    QAndroidJniObject provider = QAndroidJniObject::fromString("gps");

    // Get last known location
    QAndroidJniObject location = locationService.callObjectMethod(
        "getLastKnownLocation",
        "(Ljava/lang/String;)Landroid/location/Location;",
        provider.object<jstring>());

    if (!location.isValid())
    {
        qDebug() << "❌ No last known location available";
        return "Location Not Available";
    }

    double latitude = location.callMethod<double>("getLatitude");
    double longitude = location.callMethod<double>("getLongitude");

    QString url = QString("https://maps.google.com/?q=%1,%2")
                      .arg(latitude)
                      .arg(longitude);

    qDebug() << "✅ Location fetched:" << url;

    return url;
}
#endif

void CallManager::makeCall(const QString &number)
{
    qDebug() << "========== MAKECALL CALLED ==========";
    qDebug() << "Number to call:" << number;

#ifdef Q_OS_ANDROID
    qDebug() << "Android detected - Using modem for eCall";

    // 1️⃣ Fetch GPS location (optional)
    QString locationUrl = getLocation();
    qDebug() << "Location URL:" << locationUrl;

    QString smsText =
        "🚨 AUTOMOTIVE EMERGENCY ALERT 🚨\n"
        "Driver may be in accident.\n"
        "Vehicle ID: OKT507-ECALL\n"
        "Location:\n" + locationUrl + "\n"
                        "Please respond immediately.";

    // 2️⃣ Configure modem
    QSerialPort modem;
    modem.setPortName("/dev/ttyUSB2");  // Change if your modem is on a different port
    modem.setBaudRate(QSerialPort::Baud115200);
    modem.setDataBits(QSerialPort::Data8);
    modem.setParity(QSerialPort::NoParity);
    modem.setStopBits(QSerialPort::OneStop);
    modem.setFlowControl(QSerialPort::NoFlowControl);

    if (!modem.open(QIODevice::ReadWrite)) {
        qDebug() << "❌ Failed to open modem port!";
        qDebug() << "Error:" << modem.errorString();
        return;
    }

    qDebug() << "✅ Modem port opened successfully";

    // 3️⃣ Basic AT check
    modem.write("AT\r");
    modem.waitForBytesWritten(1000);
    modem.waitForReadyRead(2000);
    qDebug() << "AT Response:" << modem.readAll();

    // 4️⃣ Send SMS with location
    qDebug() << "Sending SMS to:" << number;

    modem.write("AT+CMGF=1\r"); // Set SMS text mode
    modem.waitForBytesWritten(1000);
    modem.waitForReadyRead(2000);
    qDebug() << modem.readAll();

    QString cmgs = "AT+CMGS=\"" + number + "\"\r";
    modem.write(cmgs.toUtf8());
    modem.waitForBytesWritten(1000);
    modem.waitForReadyRead(2000);
    qDebug() << modem.readAll();

    // Send message text + Ctrl+Z
    modem.write(smsText.toUtf8());
    modem.write(QByteArray(1, char(26))); // Ctrl+Z to send
    modem.waitForBytesWritten(3000);
    modem.waitForReadyRead(5000);
    qDebug() << "SMS Response:" << modem.readAll();
    qDebug() << "✅ SMS sent successfully";

    // 5️⃣ Dial the number
    QString command = "ATD" + number + ";\r";  // ATD<number>; for voice call
    modem.write(command.toUtf8());
    modem.waitForBytesWritten(3000);
    qDebug() << "📞 AT Call command sent:" << command;

    modem.close();
    qDebug() << "✅ Modem closed";

#else
    qDebug() << "Not running on Android - cannot make phone call via modem";
#endif

    qDebug() << "========== MAKECALL COMPLETED ==========";
}
