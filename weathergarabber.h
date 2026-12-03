#ifndef WEATHERGARABBER_H
#define WEATHERGARABBER_H

#include <QObject>
#include <QTimer>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QJsonArray>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrlQuery>
#include <QDebug>

#include "openweathermap_api_key.h"

class WeatherGrabber : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString location READ location WRITE setLocation);
    Q_PROPERTY(float day MEMBER m_day);
    Q_PROPERTY(float min MEMBER m_min);
    Q_PROPERTY(float max MEMBER m_max);
    Q_PROPERTY(float night MEMBER m_night);
    Q_PROPERTY(float eve MEMBER m_eve);
    Q_PROPERTY(float morn MEMBER m_morn);
    Q_PROPERTY(QString date MEMBER m_date);
    Q_PROPERTY(QString id MEMBER weather_id);
    Q_PROPERTY(QString text MEMBER weather_text);
    Q_PROPERTY(QString desc MEMBER weather_desc);
    Q_PROPERTY(qint32 icon MEMBER weather_icon);
    Q_PROPERTY(QVariantList dates MEMBER m_dates);
    Q_PROPERTY(QVariantList icons MEMBER m_icons);
    Q_PROPERTY(QVariantList temps MEMBER m_temps);
    Q_PROPERTY(QVariantList mins MEMBER m_mins);
    Q_PROPERTY(QVariantList maxs MEMBER m_maxs);

public:
    explicit WeatherGrabber(QObject *parent = nullptr);
    ~WeatherGrabber();

    void setLocation(const QString &a);
    QString location() const;

public slots:
    void readCurrWeather();             // from QML
    void readForecastWeather();

signals:
    void counterChanged(int count);     // to QML
    void currWeatherChanged();
    void forecastWeatherChanged();

private:
    void parseCurrentWeather();
    void parseForecastWeather();
    void requestForecastForCoordinates(double latitude, double longitude);
    QMap<int, QString> owmIcons;
    QMap<QString, QString> nightIcons;
    QTimer *TickTimer;

    int m_counter;                      //QML

    QString m_location = {"Delmenhorst"};
    float lat;
    float lon;

    float m_day;
    float m_min;
    float m_max;
    float m_night;
    float m_eve;
    float m_morn;
    QString m_date;
    QString weather_id;
    QString weather_text;
    QString weather_desc;
    qint32 weather_icon;
    QVariantList m_dates;
    QVariantList m_icons;
    QVariantList m_temps;
    QVariantList m_mins;
    QVariantList m_maxs;

    const QString ApiKey = QStringLiteral(OPENWEATHERMAP_API_KEY);
    const QString BaseUrl = {"https://api.openweathermap.org"};
    QNetworkAccessManager nc_manager, nf_manager, ng_manager, nfg_manager;

private slots:
    void TickTimerTimeout();

    void replyFinishedCurrent(QNetworkReply *reply);
    void replyFinishedForecast(QNetworkReply *reply);
    void replyFinishedLocation(QNetworkReply *reply);
    void replyFinishedForecastLocation(QNetworkReply *reply);

};

#endif // WEATHERGARABBER_H
