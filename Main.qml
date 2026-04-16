import QtQuick
import QtQuick.Dialogs
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Controls.Material

ApplicationWindow {
    width: 360
    height: 400
    visible: true
    palette.text: "white"
    palette.windowText: "white"
    font.pixelSize: 18
    title: "Recluse"

    Material.theme: Material.System
    Material.accent: Material.color(Material.DeepPurple)
    Material.containerStyle: Material.Outlined

    Component.onCompleted: {
        if (Qt.platform.os === "android") {
            backend.requestPermissions();
        }
    }

    FolderDialog {
        id: folderDialog
        title: "select folder"
        onAccepted: backend.folder = selectedFolder.toString()
    }

    Timer {
        id: debounceTimer
        interval: 500
        repeat: false
        onTriggered: backend.onFromChanged()
    }

    ColumnLayout {
        anchors {
            left: parent.left
            right: parent.right
            margins: 8
            topMargin: 8
        }
        // anchors.verticalCenter: parent.verticalCenter
        spacing: 8

        RowLayout {
            spacing: 8
            Button {
                icon.source: "icons/folder.svg"
                icon.color: "white"
                Layout.alignment: Qt.AlignHCenter
                onClicked: folderDialog.open()
                background: Rectangle {
                        radius: 8
                        color: parent.down    ? Qt.darker(Material.accentColor, 1.3)
                             : parent.hovered ? Qt.lighter(Material.accentColor, 1.1)
                             :                  Material.accentColor
                }

            }
            ScrollView {
                Layout.fillWidth: true
                clip: true
                Label {
                    // color: "white"
                    text: backend.folder !== "" ? backend.folder : "Choose folder"

                }
            }
        }
        ScrollView {
            Layout.fillWidth: true
            clip: true
            TextEdit {
                readOnly: true
                selectByMouse: true
                selectByKeyboard: true
                wrapMode: TextEdit.Wrap
                Layout.fillWidth: true

                text: backend.file
                color: palette.text
                // font: parent.font
                font.pixelSize: 18

                cursorVisible: false
            }
        }
        TextField {
            text: backend.from
            font.pixelSize: 18
            Layout.fillWidth: true
            onEditingFinished: backend.from = text
            onTextChanged: {
                backend.from = text;
                debounceTimer.restart();
            }
        }

        TextField {
            id: fromInput
            text: backend.to
            font.pixelSize: 18
            Layout.fillWidth: true
            onEditingFinished: backend.to = text
        }
        ScrollView {
            Layout.fillWidth: true
            clip: true
            Label {
                text: backend.example
                color: "#68888d"
            }
        }
        RowLayout {
            spacing: 8
            Button {
                text: "reset"
                Layout.alignment: Qt.AlignHCenter
                onClicked: backend.reset()
                background: Rectangle {
                        radius: 8
                        color: parent.down    ? Qt.darker("#3f3e40", 1.3)
                             : parent.hovered ? Qt.lighter("#3f3e40", 1.1)
                             :                  "#3f3e40"
                }
            }
            Button {
                text: "rename"
                Layout.alignment: Qt.AlignHCenter
                onClicked: backend.rename()
                background: Rectangle {
                        radius: 8
                        color: parent.down    ? Qt.darker(Material.accentColor, 1.3)
                             : parent.hovered ? Qt.lighter(Material.accentColor, 1.1)
                             :                  Material.accentColor
                }
            }
        }
        ScrollView {
            Layout.fillWidth: true
            clip: true
            Label {
                text: backend.error
                color: "#ff6aad"
            }
        }
    }
}
