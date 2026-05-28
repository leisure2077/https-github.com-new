#include "jokefetcher.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QEventLoop>

JokeFetcher::JokeFetcher(QObject *parent)
    : QObject(parent), manager(new QNetworkAccessManager(this))
{
    connect(manager, &QNetworkAccessManager::finished,
            this, &JokeFetcher::onReplyFinished);
}

JokeFetcher::~JokeFetcher() = default;

void JokeFetcher::fetchJoke()
{
    QUrl url("https://api.api-ninjas.com/v1/jokes");
    QNetworkRequest request(url);
    manager->get(request);
}

void JokeFetcher::onReplyFinished(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        emit errorOccurred(QString("Network error: %1").arg(reply->errorString()));
        reply->deleteLater();
        return;
    }

    QByteArray response = reply->readAll();
    reply->deleteLater();

    QString joke = parseJoke(QString::fromUtf8(response));
    if (!joke.isEmpty()) {
        emit jokeReceived(joke);
    } else {
        emit errorOccurred("Failed to parse joke");
    }
}

QString JokeFetcher::parseJoke(const QString &response)
{
    QJsonDocument doc = QJsonDocument::fromJson(response.toUtf8());

    if (doc.isArray() && !doc.array().isEmpty()) {
        QJsonObject obj = doc.array().at(0).toObject();
        return obj.value("joke").toString();
    }

    return QString();
}