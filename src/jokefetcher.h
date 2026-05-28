#ifndef JOKEFETCHER_H
#define JOKEFETCHER_H

#include <QString>
#include <QObject>
#include <QNetworkAccessManager>

class QNetworkReply;

class JokeFetcher : public QObject {
    Q_OBJECT

public:
    explicit JokeFetcher(QObject *parent = nullptr);
    ~JokeFetcher();

    void fetchJoke();

signals:
    void jokeReceived(const QString &joke);
    void errorOccurred(const QString &error);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QNetworkAccessManager *manager;
    QString parseJoke(const QString &response);
};

#endif // JOKEFETCHER_H