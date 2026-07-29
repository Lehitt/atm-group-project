#include "accountController.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QNetworkRequest>
#include <QDateTime>
#include "login.h"
#include "transactionspage.h"

AccountController::AccountController(QObject *parent)
    : QObject(parent),
    manager(new QNetworkAccessManager(this)),
    customerId(-1)
{
}

void AccountController::setSession(const QString &token, int id)
{
    sessionToken = token;
    customerId = id;
}



void AccountController::newTransaction(double amount, const QString &type)
{
    QString url = "http://86.50.21.128:3001/transactions/newtransaction";
    QNetworkRequest request{ QUrl(url) };
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    // Send JWT as Bearer token
    QString bearerToken = "Bearer " + Session::instance().getToken();
    request.setRawHeader("Authorization", bearerToken.toUtf8());

    // amount ja type, cardnumber tulee tokenista
    QJsonObject json;
    json["amount"] = amount;
    json["type"] = type;

    //qDebug() << "Sending transaction JSON:" << QJsonDocument(json).toJson(QJsonDocument::Compact);

    QNetworkReply* reply = manager->post(request, QJsonDocument(json).toJson());

    connect(reply, &QNetworkReply::finished, [this, reply, type]() {
        if (reply->error() != QNetworkReply::NoError) {
            emit transactionFailed(reply->errorString());
        } else {
            if (type == "otto") {
                emit withdrawSuccess();
            } else if (type == "pano") {
                emit depositSuccess();
            }


        }
        reply->deleteLater();
    });
}
