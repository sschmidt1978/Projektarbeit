import QtQuick 2.12
import QtQuick.Window 2.12
import QtQuick.Controls 2.15

Window {
    id: window
    width: 480
    height: 640
    visible: true
    title: qsTr("Hello World")
    readonly property real fontScale: Math.max(0.75, Math.min(1.5, Math.min(width / 480, height / 640)))

    FontLoader {
        id: myCustomFont
        source: "qrc:/fonts/weathericons-regular-webfont.ttf"
    }

    Item {
        id: baseItem
        anchors.fill: parent

        Column {
            id: mainColumn
            anchors.fill: parent

            Row {
                id: currentWeatherRow
                height: 0.1 * parent.height
                anchors.left: parent.left
                anchors.right: parent.right
                spacing: 10
                TextField {
                    id: textField
                    anchors.verticalCenter: parent.verticalCenter
                    width: (parent.width * 0.65) - 10
                    placeholderText: qsTr("Standort")
                    text: myWeatherGrabber.location
                }
                Text {
                    id: locationStatus
                    anchors.verticalCenter: parent.verticalCenter
                    width: (parent.width * 0.35) - 10
                    text: myWeatherGrabber.weatherStatus.length > 0
                          ? myWeatherGrabber.weatherStatus
                          : myWeatherGrabber.locationStatus
                    font.pixelSize: Math.round(14 * window.fontScale)
                    elide: Text.ElideRight
                }
            }
            Row {
                id: weatherButtonRow
                anchors.left: parent.left
                anchors.right: parent.right
                height: 0.08 * parent.height
                spacing: 10
                Button {
                    id: locationButton
                    anchors.verticalCenter: parent.verticalCenter
                    width: (parent.width / 2) - 10
                    text: qsTr("Aktuellen Standort")

                    onClicked: myWeatherGrabber.determineLocation()
                }
                Button {
                    id: weatherButton
                    anchors.verticalCenter: parent.verticalCenter
                    width: (parent.width / 2) - 10
                    text: qsTr("Wetter anzeigen")

                    onClicked: {
                        myWeatherGrabber.location = textField.text
                        myWeatherGrabber.readCurrWeather()
                        myWeatherGrabber.readForecastWeather()
                    }
                }
            }
            Row {
                id: columHolder
                anchors.left: parent.left
                anchors.right: parent.right
                height: 0.62 * parent.height

                Column {
                    id: currentWeatherColumn
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.horizontalCenter: parent.horizontalCenter
                    spacing: 10

                    Text {
                        id: curDate
                        text: qsTr("Text")
                        font.pixelSize: Math.round(25 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: weatherIcon
                        text: qsTr("Icon")
                        font.family: myCustomFont.name
                        font.pixelSize: Math.round(100 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                    }

                    Text {
                        id: dayTemp
                        text: qsTr("Day")
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.pixelSize: Math.round(33 * window.fontScale)
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: minTemp
                        text: qsTr("Min")
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.pixelSize: Math.round(33 * window.fontScale)
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: maxTemp
                        text: qsTr("Max")
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.pixelSize: Math.round(33 * window.fontScale)
                        font.family: myCustomFont.name
                    }
                }
            }
            Row {
                id: forecastWeatherRow
                anchors.left: parent.left
                anchors.right: parent.right
                height: 0.2 * parent.height

                Column {
                    id: tomorrow1
                    spacing: 10
                    width: parent.width / 6
                    anchors.verticalCenter: parent.verticalCenter

                    Text {
                        id: tomorrowDate1
                        text: qsTr("Date")
                        font.pixelSize: Math.round(15 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: weatherIcon1
                        text: qsTr("Icon")
                        font.family: myCustomFont.name
                        font.pixelSize: Math.round(25 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                    }

                    Text {
                        id: tomorrowTempMax1
                        text: qsTr("Max")
                        font.pixelSize: Math.round(15 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: tomorrowTempMin1
                        text: qsTr("Min")
                        font.pixelSize: Math.round(13 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }
                }

                Column {
                    id: tomorrow2
                    spacing: 10
                    width: parent.width / 6
                    anchors.verticalCenter: parent.verticalCenter

                    Text {
                        id: tomorrowDate2
                        text: qsTr("Date")
                        font.pixelSize: Math.round(15 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: weatherIcon2
                        text: qsTr("Icon")
                        font.family: myCustomFont.name
                        font.pixelSize: Math.round(25 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                    }

                    Text {
                        id: tomorrowTempMax2
                        text: qsTr("Max")
                        font.pixelSize: Math.round(15 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: tomorrowTempMin2
                        text: qsTr("Min")
                        font.pixelSize: Math.round(13 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }
                }

                Column {
                    id: tomorrow3
                    spacing: 10
                    width: parent.width / 6
                    anchors.verticalCenter: parent.verticalCenter

                    Text {
                        id: tomorrowDate3
                        text: qsTr("Date")
                        font.pixelSize: Math.round(15 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: weatherIcon3
                        text: qsTr("Icon")
                        font.family: myCustomFont.name
                        font.pixelSize: Math.round(25 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                    }

                    Text {
                        id: tomorrowTempMax3
                        text: qsTr("Max")
                        font.pixelSize: Math.round(15 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: tomorrowTempMin3
                        text: qsTr("Min")
                        font.pixelSize: Math.round(13 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }
                }

                Column {
                    id: tomorrow4
                    spacing: 10
                    width: parent.width / 6
                    anchors.verticalCenter: parent.verticalCenter

                    Text {
                        id: tomorrowDate4
                        text: qsTr("Date")
                        font.pixelSize: Math.round(15 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: weatherIcon4
                        text: qsTr("Icon")
                        font.family: myCustomFont.name
                        font.pixelSize: Math.round(25 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                    }

                    Text {
                        id: tomorrowTempMax4
                        text: qsTr("Max")
                        font.pixelSize: Math.round(15 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: tomorrowTempMin4
                        text: qsTr("Min")
                        font.pixelSize: Math.round(13 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }
                }

                Column {
                    id: tomorrow5
                    spacing: 10
                    width: parent.width / 6
                    anchors.verticalCenter: parent.verticalCenter

                    Text {
                        id: tomorrowDate5
                        text: qsTr("Date")
                        font.pixelSize: Math.round(15 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: weatherIcon5
                        text: qsTr("Icon")
                        font.family: myCustomFont.name
                        font.pixelSize: Math.round(25 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                    }

                    Text {
                        id: tomorrowTempMax5
                        text: qsTr("Max")
                        font.pixelSize: Math.round(15 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: tomorrowTempMin5
                        text: qsTr("Min")
                        font.pixelSize: Math.round(13 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }
                }

                Column {
                    id: tomorrow6
                    spacing: 10
                    width: parent.width / 6
                    anchors.verticalCenter: parent.verticalCenter

                    Text {
                        id: tomorrowDate6
                        text: qsTr("Date")
                        font.pixelSize: Math.round(15 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: weatherIcon6
                        text: qsTr("Icon")
                        font.family: myCustomFont.name
                        font.pixelSize: Math.round(25 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                    }

                    Text {
                        id: tomorrowTempMax6
                        text: qsTr("Max")
                        font.pixelSize: Math.round(15 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }

                    Text {
                        id: tomorrowTempMin6
                        text: qsTr("Min")
                        font.pixelSize: Math.round(13 * window.fontScale)
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.family: myCustomFont.name
                    }
                }
            }

        }
    }

    Connections {
        target: myWeatherGrabber
        function onCounterChanged(count) {
            console.log("counter changed: "+count)
        }
    }

    Connections{
        target: myWeatherGrabber
        function onCurrWeatherChanged() {
            console.log("current weather changed")
            dayTemp.text = "Temp: "+myWeatherGrabber.day.toFixed(1)
            minTemp.text = "Min: "+myWeatherGrabber.min.toFixed(1)
            maxTemp.text = "Max: "+myWeatherGrabber.max.toFixed(1)
            weatherIcon.text = myWeatherGrabber.id
            curDate.text = myWeatherGrabber.date
        }
    }

    Connections{
        target: myWeatherGrabber
        function onForecastWeatherChanged() {
            console.log("forecast weather changed")
            for (var i = 0; i < myWeatherGrabber.dates.length; i++) {
                switch(i)
                {
                case 0: tomorrowDate1.text = myWeatherGrabber.dates[i]
                        weatherIcon1.text = myWeatherGrabber.icons[i]
                        tomorrowTempMax1.text = myWeatherGrabber.maxs[i].toFixed(1)
                        tomorrowTempMin1.text = myWeatherGrabber.mins[i].toFixed(1)
                        break;
                case 1: tomorrowDate2.text = myWeatherGrabber.dates[i]
                        weatherIcon2.text = myWeatherGrabber.icons[i]
                        tomorrowTempMax2.text = myWeatherGrabber.maxs[i].toFixed(1)
                        tomorrowTempMin2.text = myWeatherGrabber.mins[i].toFixed(1)
                        break;
                case 2: tomorrowDate3.text = myWeatherGrabber.dates[i]
                        weatherIcon3.text = myWeatherGrabber.icons[i]
                        tomorrowTempMax3.text = myWeatherGrabber.maxs[i].toFixed(1)
                        tomorrowTempMin3.text = myWeatherGrabber.mins[i].toFixed(1)
                        break;
                case 3: tomorrowDate4.text = myWeatherGrabber.dates[i]
                        weatherIcon4.text = myWeatherGrabber.icons[i]
                        tomorrowTempMax4.text = myWeatherGrabber.maxs[i].toFixed(1)
                        tomorrowTempMin4.text = myWeatherGrabber.mins[i].toFixed(1)
                        break;
                case 4: tomorrowDate5.text = myWeatherGrabber.dates[i]
                        weatherIcon5.text = myWeatherGrabber.icons[i]
                        tomorrowTempMax5.text = myWeatherGrabber.maxs[i].toFixed(1)
                        tomorrowTempMin5.text = myWeatherGrabber.mins[i].toFixed(1)
                        break;
                case 5: tomorrowDate6.text = myWeatherGrabber.dates[i]
                        weatherIcon6.text = myWeatherGrabber.icons[i]
                        tomorrowTempMax6.text = myWeatherGrabber.maxs[i].toFixed(1)
                        tomorrowTempMin6.text = myWeatherGrabber.mins[i].toFixed(1)
                        break;
                }
            }
        }
    }
}
