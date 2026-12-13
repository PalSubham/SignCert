// SPDX-License-Identifier: GPL-3.0-or-later

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

import SignCertQml

Popup {
    id: passwordModal
    modal: true
    focus: true
    closePolicy: Popup.NoAutoClose
    height: parent.height
    width: parent.width
    padding: 0
    background: Rectangle {
        color: Qt.rgba(0, 0, 0, 0.7)
    }

    property bool passwordVisible: false
    readonly property bool passwordPresent: passwordField.text.length > 0

    Rectangle {
        width: passwordColumn.implicitWidth + 40
        height: passwordColumn.implicitHeight + 40
        anchors.centerIn: parent
        color: passwordModal.palette.base
        anchors.margins: 0
        border.color: "gray"
        radius: 8

        ColumnLayout {
            id: passwordColumn
            spacing: 15
            anchors.margins: 20
            anchors.fill: parent

            RowLayout {
                spacing: 10
                Layout.fillWidth: true

                Label {
                    text: qsTr("Password for CA Key")
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    font.bold: true
                    font.italic: true
                }
            }

            RowLayout {
                spacing: 10
                Layout.fillWidth: true

                Label {
                    text: qsTr("Password:")
                    Layout.preferredWidth: 70
                    Layout.fillHeight: true
                    verticalAlignment: Text.AlignVCenter
                }

                RowLayout {
                    spacing: 5

                    TextField {
                        id: passwordField
                        Layout.preferredWidth: 400
                        Layout.fillHeight: true
                        placeholderText: qsTr("Enter Password...")
                        focus: true
                        echoMode: passwordModal.passwordVisible ? TextInput.Normal : TextInput.Password
                    }

                    Button {
                        Layout.fillHeight: true
                        Layout.preferredWidth: height
                        icon.source: passwordModal.passwordVisible ? "qrc:/icons/visibility_off" : "qrc:/icons/visibility"
                        icon.color: passwordModal.palette.text
                        onClicked: passwordModal.passwordVisible = !passwordModal.passwordVisible
                    }
                }
            }

            Button {
                id: okButton
                Layout.preferredWidth: 80
                Layout.fillHeight: true
                text: qsTr("Ok")
                contentItem: Text {
                    text: okButton.text
                    color: passwordModal.palette.text
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                enabled: passwordModal.passwordPresent
                onClicked: {
                    Controller.providePassword(passwordField.text);
                    passwordField.text="";
                    passwordModal.close();
                }
                Layout.alignment: Qt.AlignRight
            }
        }
    }
}
