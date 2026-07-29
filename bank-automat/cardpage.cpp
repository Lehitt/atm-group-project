#include "cardpage.h"
#include "ui_cardpage.h"
#include "login.h"
#include "mainpage.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QNetworkAccessManager>
#include <QUrl>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>
#include <QString>

CardPage::CardPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CardPage),
    manager(new QNetworkAccessManager(this))
{
    ui->setupUi(this);
   Timer = new QTimer(this);
    connect(Timer, &QTimer::timeout, this, &CardPage::timeout);
    Timer->start(30000); // 30 sekuntia


    getCardID();
}

CardPage::~CardPage()
{
    delete ui;
}

void CardPage::timeout(){
    Timer->stop();
    loginWindow = new Login();
    loginWindow->show();
    this->close();
}

void CardPage::on_BtnExitCard_clicked(){
    Timer->stop();
    mainPageWindow = new mainPage;
    mainPageWindow->show();
    this->close();
}

void CardPage::getCardID(){

    QString cardId = Session::instance().getidCard();

    QString site_url = "http://86.50.21.128:3001/Card/" + cardId;

    QNetworkRequest request{ QUrl(site_url) };

    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QString bearerToken = "Bearer " + Session::instance().getToken();
    request.setRawHeader("Authorization", bearerToken.toUtf8());

    // lähettää get requestin
    QNetworkReply* reply = manager->get(request);

    connect(reply, &QNetworkReply::finished, [this, reply]() {
        QByteArray rawJson = reply->readAll();

        // kirjoittaa virheen jos getti ei mennyt läpi
        if (reply->error() != QNetworkReply::NoError) {
            ui->labelCardPageID->setText("Virhe: " + reply->errorString());
        } else { // tallentaa id ja typen ja näyttää ne
            QJsonDocument doc = QJsonDocument::fromJson(rawJson);
            QJsonObject obj = doc.object();

            int id = obj["idCard"].toInt();
            ui->labelCardPageID->setText(QString::number(id));
            QString type = obj["Account.AccountType"].toString();
            ui->labelCardType->setText(type);
        reply->deleteLater();
    }
    });
}
