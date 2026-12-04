import QtQuick
import QtQuick.Layouts

import Style 1.0

import "../Controls2/TextTypes"

// Live traffic on the home screen: speed, data used in this session and time connected.
// Shown only while connected.
Rectangle {
    id: root

    implicitHeight: content.implicitHeight + 24
    radius: 16
    color: AmneziaStyle.color.bgSurface
    border.width: 1
    border.color: AmneziaStyle.color.borderFaint

    Accessible.role: Accessible.StaticText
    Accessible.name: qsTr("Download %1, upload %2, connected %3")
                         .arg(ConnectionController.downloadSpeedText)
                         .arg(ConnectionController.uploadSpeedText)
                         .arg(ConnectionController.connectedTimeText)

    RowLayout {
        id: content

        anchors.fill: parent
        anchors.margins: 12
        spacing: 8

        ColumnLayout {
            Layout.fillWidth: true
            Layout.preferredWidth: 1
            spacing: 2
            visible: ConnectionController.hasTrafficStats

            CaptionTextType {
                Layout.alignment: Qt.AlignHCenter
                text: qsTr("Download")
            }
            SmallTextType {
                Layout.alignment: Qt.AlignHCenter
                color: AmneziaStyle.color.textPrimary
                text: ConnectionController.downloadSpeedText
            }
            CaptionTextType {
                Layout.alignment: Qt.AlignHCenter
                text: ConnectionController.downloadTotalText
            }
        }

        Rectangle {
            Layout.fillHeight: true
            Layout.preferredWidth: 1
            color: AmneziaStyle.color.borderFaint
            visible: ConnectionController.hasTrafficStats
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.preferredWidth: 1
            spacing: 2
            visible: ConnectionController.hasTrafficStats

            CaptionTextType {
                Layout.alignment: Qt.AlignHCenter
                text: qsTr("Upload")
            }
            SmallTextType {
                Layout.alignment: Qt.AlignHCenter
                color: AmneziaStyle.color.textPrimary
                text: ConnectionController.uploadSpeedText
            }
            CaptionTextType {
                Layout.alignment: Qt.AlignHCenter
                text: ConnectionController.uploadTotalText
            }
        }

        Rectangle {
            Layout.fillHeight: true
            Layout.preferredWidth: 1
            color: AmneziaStyle.color.borderFaint
            visible: ConnectionController.hasTrafficStats
        }

        // Without traffic counters only the time is shown, centered between two spacers.
        Item {
            Layout.fillWidth: true
            visible: !ConnectionController.hasTrafficStats
        }

        ColumnLayout {
            Layout.fillWidth: ConnectionController.hasTrafficStats
            Layout.preferredWidth: ConnectionController.hasTrafficStats ? 1 : -1
            spacing: 2

            CaptionTextType {
                Layout.alignment: Qt.AlignHCenter
                text: qsTr("Connected")
            }
            SmallTextType {
                Layout.alignment: Qt.AlignHCenter
                color: AmneziaStyle.color.textPrimary
                text: ConnectionController.connectedTimeText
            }
            CaptionTextType {
                Layout.alignment: Qt.AlignHCenter
                text: " "
            }
        }

        Item {
            Layout.fillWidth: true
            visible: !ConnectionController.hasTrafficStats
        }
    }
}
