#include "weathergarabber.h"

#include <QSettings>

WeatherGrabber::WeatherGrabber(QObject *parent) : QObject(parent)
{
    QSettings settings;
    m_location = settings.value("location", m_location).toString().trimmed();
    if (m_location.isEmpty())
        m_location = "Delmenhorst";

    {
        owmIcons.insert(0,QChar(0xf056)); //tornado
        //Thunderstorms icons
        owmIcons.insert(200, QChar(0xf00e)); //thunderstorm with light rain
        owmIcons.insert(201, QChar(0xf00e)); //thunderstorm with rain
        owmIcons.insert(202, QChar(0xf010)); //thunderstorm with heavy rain
        owmIcons.insert(210, QChar(0xf00e)); //light thunderstorm
        owmIcons.insert(211, QChar(0xf010)); //thunderstorm
        owmIcons.insert(212, QChar(0xf010)); //heavy thunderstorm
        owmIcons.insert(221, QChar(0xf00e)); //ragged thunderstorm
        owmIcons.insert(230, QChar(0xf00e)); //thunderstorm with light drizzle
        owmIcons.insert(231, QChar(0xf00e)); //thunderstorm with drizzle
        owmIcons.insert(232, QChar(0xf00e)); //thunderstorm with heavy drizzle
        //Drizzle icons
        owmIcons.insert(300, QChar(0xf00b)); //light intensity drizzle
        owmIcons.insert(301, QChar(0xf00b)); //drizzle
        owmIcons.insert(302, QChar(0xf00b)); //heavy intensity drizzle
        owmIcons.insert(310, QChar(0xf00b)); //light intensity drizzle rain
        owmIcons.insert(311, QChar(0xf009)); //drizzle rain
        owmIcons.insert(312, QChar(0xf009)); //heavy intensity drizzle rain
        owmIcons.insert(313, QChar(0xf009)); //shower rain and drizzle
        owmIcons.insert(314, QChar(0xf009)); //heavy shower rain and drizzle
        owmIcons.insert(321, QChar(0xf009)); //shower drizzle
        //Rain
        owmIcons.insert(500, QChar(0xf009)); //light rain
        owmIcons.insert(501, QChar(0xf009)); //moderate rain
        owmIcons.insert(502, QChar(0xf009)); //heavy intensity rain
        owmIcons.insert(503, QChar(0xf009)); //very heavy rain
        owmIcons.insert(504, QChar(0xf008)); //extreme rain
        owmIcons.insert(511, QChar(0xf008)); //freezing rain
        owmIcons.insert(520, QChar(0xf008)); //light intensity shower rain
        owmIcons.insert(521, QChar(0xf009)); //shower rain
        owmIcons.insert(522, QChar(0xf009)); //heavy intensity shower rain
        owmIcons.insert(531, QChar(0xf009)); //ragged shower rain
        //Snow
        owmIcons.insert(600, QChar(0xf00a)); //light snow
        owmIcons.insert(601, QChar(0xf00a)); //snow
        owmIcons.insert(602, QChar(0xf00a)); //heavy snow
        owmIcons.insert(611, QChar(0xf0b2)); //sleet
        owmIcons.insert(612, QChar(0xf0b2)); //shower sleet
        owmIcons.insert(615, QChar(0xf0b2)); //light rain and snow
        owmIcons.insert(616, QChar(0xf006)); //rain and snow
        owmIcons.insert(620, QChar(0xf00a)); //light shower snow
        owmIcons.insert(621, QChar(0xf065)); //shower snow
        owmIcons.insert(622, QChar(0xf065)); //heavy shower snow
        //Atmosphere
        owmIcons.insert(701, QChar(0xf003)); //mist
        owmIcons.insert(711, QChar(0xf062)); //smoke
        owmIcons.insert(721, QChar(0xf0b6)); //haze
        owmIcons.insert(731, QChar(0xf063)); //sand, dust whirls
        owmIcons.insert(741, QChar(0xf003)); //fog
        owmIcons.insert(751, QChar(0xf063)); //sand
        owmIcons.insert(761, QChar(0xf063)); //dust
        owmIcons.insert(762, QChar(0xf0c8)); //volcanic ash
        owmIcons.insert(771, QChar(0xf050)); //squalls
        owmIcons.insert(781, QChar(0xf056)); //tornado
        //Clear
        owmIcons.insert(800, QChar(0xf00d)); //clear sky
        //Clouds
        owmIcons.insert(801, QChar(0xf002)); //few clouds
        owmIcons.insert(802, QChar(0xf002)); //scattered clouds
        owmIcons.insert(803, QChar(0xf002)); //broken clouds
        owmIcons.insert(804, QChar(0xf002)); //overcast clouds
        //Extreme
        owmIcons.insert(900, QChar(0xf056)); //tornado
        owmIcons.insert(901, QChar(0xf01d)); //tropical storm
        owmIcons.insert(902, QChar(0xf073)); //hurricane
        owmIcons.insert(903, QChar(0xf076)); //cold
        owmIcons.insert(904, QChar(0xf072)); //hot
        owmIcons.insert(905, QChar(0xf021)); //windy
        owmIcons.insert(906, QChar(0xf004)); //hail
        //Additional
        owmIcons.insert(951, QChar(0xf00d)); //calm
        owmIcons.insert(952, QChar(0xf0c4)); //light breeze
        owmIcons.insert(953, QChar(0xf0c4)); //gentle breeze
        owmIcons.insert(954, QChar(0xf0c4)); //moderate breeze
        owmIcons.insert(955, QChar(0xf0c4)); //fresh breeze
        owmIcons.insert(956, QChar(0xf021)); //strong breeze
        owmIcons.insert(957, QChar(0xf021)); //high wind, near gale
        owmIcons.insert(958, QChar(0xf050)); //gale
        owmIcons.insert(959, QChar(0xf050)); //severe gale
        owmIcons.insert(960, QChar(0xf010)); //storm
        owmIcons.insert(961, QChar(0xf010)); //violent storm
        owmIcons.insert(962, QChar(0xf073)); //hurricane
        owmIcons.insert(-1,QChar(0xf07b));
    }
    {
        nightIcons.insert(QChar(0xf00d), QChar(0xf02e));
        nightIcons.insert(QChar(0xf002), QChar(0xf086));
        nightIcons.insert(QChar(0xf000), QChar(0xf022));
        nightIcons.insert(QChar(0xf003), QChar(0xf04a));
        nightIcons.insert(QChar(0xf004), QChar(0xf024));
        nightIcons.insert(QChar(0xf0b6), QChar(0xf0b6));
        nightIcons.insert(QChar(0xf005), QChar(0xf033));
        nightIcons.insert(QChar(0xf008), QChar(0xf036));
        nightIcons.insert(QChar(0xf006), QChar(0xf026));
        nightIcons.insert(QChar(0xf007), QChar(0xf027));
        nightIcons.insert(QChar(0xf009), QChar(0xf029));
        nightIcons.insert(QChar(0xf0b2), QChar(0xf0b4));
        nightIcons.insert(QChar(0xf068), QChar(0xf06a));
        nightIcons.insert(QChar(0xf00a), QChar(0xf02a));
        nightIcons.insert(QChar(0xf06b), QChar(0xf06d));
        nightIcons.insert(QChar(0xf065), QChar(0xf067));
        nightIcons.insert(QChar(0xf00b), QChar(0xf02b));
        nightIcons.insert(QChar(0xf00e), QChar(0xf02c));
        nightIcons.insert(QChar(0xf00c), QChar(0xf083));
        nightIcons.insert(QChar(0xf010), QChar(0xf03b));
        nightIcons.insert(QChar(0xf085), QChar(0xf021));
        nightIcons.insert(QChar(0xf06e), QChar(0xf070));
        nightIcons.insert(QChar(0xf072), QChar(0xf077));
        nightIcons.insert(QChar(0xf07d), QChar(0xf080));
        nightIcons.insert(QChar(0xf0c4), QChar(0xf021));
    }
    TickTimer = new QTimer(this);
    TickTimer->setInterval(5000);
    TickTimer->start();

    m_counter = 200;

    connect(TickTimer, SIGNAL(timeout()), this, SLOT(TickTimerTimeout()));
    connect(&nc_manager, SIGNAL(finished(QNetworkReply*)), this, SLOT(replyFinishedCurrent(QNetworkReply*)));
    connect(&nf_manager, SIGNAL(finished(QNetworkReply*)), this, SLOT(replyFinishedForecast(QNetworkReply*)));
    connect(&ng_manager, SIGNAL(finished(QNetworkReply*)), this, SLOT(replyFinishedLocation(QNetworkReply*)));
    connect(&nfg_manager, SIGNAL(finished(QNetworkReply*)), this, SLOT(replyFinishedForecastLocation(QNetworkReply*)));
}

WeatherGrabber::~WeatherGrabber()
{

}

void WeatherGrabber::TickTimerTimeout()
{
    m_counter++;
    emit counterChanged(m_counter);
}

void WeatherGrabber::setLocation(const QString &a)
{
    const QString normalized = a.trimmed();
    if (normalized.isEmpty() || normalized == m_location)
        return;

    m_location = normalized;

    QSettings settings;
    settings.setValue("location", m_location);
    settings.sync();
    if (settings.status() != QSettings::NoError)
        qWarning() << "Unable to save location setting:" << settings.status();
}

QString WeatherGrabber::location() const
{
    return m_location;
}

void WeatherGrabber::readCurrWeather()
{
    QUrlQuery query;
    query.addQueryItem("q", m_location);
    query.addQueryItem("limit", "1");
    query.addQueryItem("appid", ApiKey);

    QUrl url(BaseUrl + "/geo/1.0/direct");
    url.setQuery(query);
    ng_manager.get(QNetworkRequest(url));
}

void WeatherGrabber::replyFinishedLocation(QNetworkReply *reply)
{
    if (reply->error()) {
        qDebug() << "ERROR reading geocoding api!";
        qDebug() << reply->errorString();
        reply->deleteLater();
        return;
    }

    const QJsonDocument document = QJsonDocument::fromJson(reply->readAll());
    const QJsonArray locations = document.isArray() ? document.array() : QJsonArray();
    reply->deleteLater();

    if (locations.isEmpty()) {
        qDebug() << "ERROR: location not found!";
        return;
    }

    const QJsonObject location = locations.first().toObject();
    lat = location.value("lat").toDouble();
    lon = location.value("lon").toDouble();

    QUrlQuery query;
    query.addQueryItem("lat", QString::number(lat, 'f', 6));
    query.addQueryItem("lon", QString::number(lon, 'f', 6));
    query.addQueryItem("units", "metric");
    query.addQueryItem("appid", ApiKey);

    QUrl url(BaseUrl + "/data/2.5/weather");
    url.setQuery(query);
    nc_manager.get(QNetworkRequest(url));
}

void WeatherGrabber::replyFinishedCurrent(QNetworkReply *reply)
{
    if(reply->error())
    {
        qDebug() << "ERROR reading weather api!";
        qDebug() << reply->errorString();
        reply->deleteLater();
        return;
    }
    QFile *file = new QFile("current_weather.json");
    if(file->open(QIODevice::ReadWrite | QIODevice::Truncate | QIODevice::Text))
    {
        file->write(reply->readAll());
        file->flush();
        file->close();
    }
    delete file;

    reply->deleteLater();
    parseCurrentWeather();
}

void WeatherGrabber::parseCurrentWeather()
{
    QString val;
    QFile file;
    QJsonDocument document;
    QJsonObject baseObject;
    QJsonValue value;
    QJsonArray arr;

    file.setFileName("current_weather.json");
    file.open(QIODevice::ReadOnly | QIODevice::Text);
    val = file.readAll();
    file.close();
    // get base object
    document = QJsonDocument::fromJson(val.toUtf8());
    if(document.isObject())
    {
        baseObject = document.object();
        // get coordinates for later use
        value = baseObject.value(QString("coord"));
        QJsonObject coord = value.toObject();
        value = coord["lon"];
        lon = value.toDouble();
        value = coord["lat"];
        lat = value.toDouble();
        //get temperatures
        value = baseObject.value(QString("main"));
        QJsonObject temps = value.toObject();
        value = temps["temp"];
        m_day = value.toDouble();
        value = temps["temp_min"];
        m_min = value.toDouble();
        value = temps["temp_max"];
        m_max = value.toDouble();
        //get weather icon
        value = baseObject.value(QString("weather"));
        arr = value.toArray();
        //first object
        QJsonObject data = arr[0].toObject();
        value = data["id"];
        weather_id.clear();
        weather_id.append(owmIcons.value(value.toInt()));
        // current date
        value = baseObject.value(QString("dt"));
        m_date = QDateTime::fromMSecsSinceEpoch((qint64)value.toDouble()*1000).toString("dd.MM.yyyy");
    }

    emit currWeatherChanged();
}

void WeatherGrabber::readForecastWeather()
{
    QUrlQuery query;
    query.addQueryItem("q", m_location);
    query.addQueryItem("limit", "1");
    query.addQueryItem("appid", ApiKey);

    QUrl url(BaseUrl + "/geo/1.0/direct");
    url.setQuery(query);
    nfg_manager.get(QNetworkRequest(url));
}

void WeatherGrabber::replyFinishedForecastLocation(QNetworkReply *reply)
{
    if (reply->error()) {
        qDebug() << "ERROR reading forecast location from geocoding api!";
        qDebug() << reply->errorString();
        reply->deleteLater();
        return;
    }

    const QJsonDocument document = QJsonDocument::fromJson(reply->readAll());
    const QJsonArray locations = document.isArray() ? document.array() : QJsonArray();
    reply->deleteLater();

    if (locations.isEmpty()) {
        qDebug() << "ERROR: forecast location not found!";
        return;
    }

    const QJsonObject location = locations.first().toObject();
    lat = location.value("lat").toDouble();
    lon = location.value("lon").toDouble();
    requestForecastForCoordinates(lat, lon);
}

void WeatherGrabber::requestForecastForCoordinates(double latitude, double longitude)
{
    QUrlQuery query;
    query.addQueryItem("lat", QString::number(latitude, 'f', 6));
    query.addQueryItem("lon", QString::number(longitude, 'f', 6));
    query.addQueryItem("units", "metric");
    query.addQueryItem("appid", ApiKey);

    QUrl url(BaseUrl + "/data/2.5/forecast");
    url.setQuery(query);
    nf_manager.get(QNetworkRequest(url));
}

void WeatherGrabber::replyFinishedForecast(QNetworkReply *reply)
{
    if(reply->error())
    {
        qDebug() << "ERROR reading weather api!";
        qDebug() << reply->errorString();
        reply->deleteLater();
        return;
    }
    QFile *file = new QFile("forecast_weather.json");
    if(file->open(QIODevice::ReadWrite | QIODevice::Truncate | QIODevice::Text))
    {
        file->write(reply->readAll());
        file->flush();
        file->close();
    }
    delete file;

    reply->deleteLater();
    parseForecastWeather();
}

void WeatherGrabber::parseForecastWeather()
{
    QFile file("forecast_weather.json");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        emit forecastWeatherChanged();
        return;
    }

    const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
    file.close();

    m_dates.clear();
    m_icons.clear();
    m_temps.clear();
    m_mins.clear();
    m_maxs.clear();

    if (!document.isObject()) {
        emit forecastWeatherChanged();
        return;
    }

    const QJsonArray forecasts = document.object().value("list").toArray();
    const QString today = QDate::currentDate().toString(Qt::ISODate);
    QString lastDate;

    for (const QJsonValue &forecastValue : forecasts) {
        const QJsonObject forecast = forecastValue.toObject();
        const qint64 timestamp = forecast.value("dt").toDouble();
        const QDateTime dateTime = QDateTime::fromSecsSinceEpoch(timestamp);
        const QString date = dateTime.date().toString(Qt::ISODate);

        if (date == today)
            continue;

        const QJsonObject main = forecast.value("main").toObject();
        const QJsonArray weatherArray = forecast.value("weather").toArray();
        if (weatherArray.isEmpty())
            continue;

        const int weatherId = weatherArray.first().toObject().value("id").toInt();
        const double temperature = main.value("temp").toDouble();
        const double minimum = main.value("temp_min").toDouble();
        const double maximum = main.value("temp_max").toDouble();

        if (date != lastDate) {
            m_dates.append(dateTime.toString("dd.MM.yyyy"));
            m_temps.append(temperature);
            m_mins.append(minimum);
            m_maxs.append(maximum);
            m_icons.append(owmIcons.value(weatherId));
            lastDate = date;
        } else {
            const int index = m_dates.size() - 1;
            m_mins[index] = qMin(m_mins[index].toDouble(), minimum);
            m_maxs[index] = qMax(m_maxs[index].toDouble(), maximum);

            const int hour = dateTime.time().hour();
            if (hour >= 12 && hour <= 15)
                m_temps[index] = temperature;
        }

        if (m_dates.size() == 6)
            break;
    }

    emit forecastWeatherChanged();
}
