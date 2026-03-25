#include "datafetch.h"
#include <iostream>

DataFetch::DataFetch(QObject *parent) : QObject(parent)
{
    _manager = new QNetworkAccessManager(this);
}

void DataFetch::fetchWeeks()
{
    QNetworkRequest request(_configUrl);
    request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0");

    QNetworkReply *reply = _manager->get(request);
    connect(reply, &QNetworkReply::finished,this, &DataFetch::onReply);
}

void DataFetch::onReply()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());

    if (!reply){
        qDebug() << "!reply";
    }
    if (reply->error() == QNetworkReply::NoError){
        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        QVariant var = doc.toVariant();
        QVariantMap rootMap = var.toMap();
        QVariantMap dataMap = rootMap.value("data").toMap();
        QVariantMap currWeek = dataMap.value("current_matchday").toMap();
        emit onWNumber(currWeek.value("number").toInt());


    }
}
