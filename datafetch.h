#ifndef DATAFETCH_H
#define DATAFETCH_H

#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>

class DataFetch : public QObject
{
    Q_OBJECT
public:
    explicit DataFetch(QObject *parent = nullptr);
    void fetchWeeks();

private:
    int nWeeks;
    QNetworkAccessManager *_manager;
    const QString _baseUrl = "https://www.dunkest.com/api/stats/table";
    const QString _configUrl = "https://fantaking-api.dunkest.com/api/v1/leagues/10/config";
private slots:
    void onReply();
signals:
    void onWNumber(int week);
};

#endif // DATAFETCH_H
