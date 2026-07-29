#include "AuthController.h"
#include <QJsonObject>
#include <QJsonDocument>
#include <QNetworkRequest>
#include <QNetworkReply>

AuthController::AuthController(QObject *parent)
    : QObject(parent),
    manager(new QNetworkAccessManager(this))
{
}

void AuthController::login(const QString &username, const QString &password)
{
    QUrl url("http://86.50.21.128:3001/login");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject payload;
    payload["username"] = username;
    payload["password"] = password;

    QNetworkReply *reply = manager->post(request, QJsonDocument(payload).toJson());

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {

        if (reply->error() != QNetworkReply::NoError) {
            emit loginFailed(reply->errorString());
            reply->deleteLater();
            return;
        }

        // Parse JSON
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        QJsonObject obj = doc.object();

        QString token = obj["token"].toString();
        int customerId = obj["customerId"].toInt();

        if (token.isEmpty() || customerId == 0) {
            emit loginFailed("Invalid login response");
        } else {
            emit loginSucceeded(token, customerId);
        }

        reply->deleteLater();
    });
}
