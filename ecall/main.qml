//main.qml
import QtQuick 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    visible: true
    width: 480
    height: 800
    title: "Emergency eCall"

    Rectangle {
        anchors.fill: parent
        color: "black"

        Column {
            anchors.centerIn: parent
            spacing: 30

            Text {
                text: "EMERGENCY CALL SYSTEM"
                color: "white"
                font.pixelSize: 20
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
            }

            Button {
                text: "🚨 EMERGENCY CALL 🚨"
                width: 350
                height: 120

                background: Rectangle {
                    color: "red"
                    radius: 30
                    border.color: "white"
                    border.width: 3
                }

                contentItem: Text {
                    text: parent.text
                    color: "white"
                    font.pixelSize: 24
                    font.bold: true
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                onClicked: {
                    console.log("🚨 EMERGENCY BUTTON PRESSED!")
                    CallManager.makeCall("9182540633")  // Change to your emergency number
                }
            }

            Text {
                text: "Press button to call emergency number"
                color: "gray"
                font.pixelSize: 14
                anchors.horizontalCenter: parent.horizontalCenter
            }
        }
    }

    Component.onCompleted: {
        console.log("QML loaded successfully!")
    }
}
