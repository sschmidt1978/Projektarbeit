# Probearbeit

Qt Quick weather application using the OpenWeatherMap API.

## API key setup

Create a local API key header from the example and add your OpenWeatherMap API key:

```sh
cp openweathermap_api_key.h.example openweathermap_api_key.h
```

The local `openweathermap_api_key.h` is ignored by Git and must not be committed.

## Build

Open `Probearbeit.pro` in Qt Creator, or build it with qmake and make for the
desired Qt kit.

## Standortermittlung

Die Schaltfläche „Aktuellen Standort“ verwendet die Qt-Positionierung des Geräts.
Auf Android sind dafür Standortberechtigung und Standortdienste erforderlich.
