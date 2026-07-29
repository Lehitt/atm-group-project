#include "login.h"
#include "mainpage.h"
#include "ui_login.h"
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QIntValidator>

Login::Login(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);
    manager = new QNetworkAccessManager(this);
    //määrittää sen että PIN ja kortin numero kohtaan on vain mahdollista kirjoittaa 4 numeroa väliltä 0-9
    ui->Pin->setValidator(new QIntValidator(0,9999,this));
    ui->cardNumber->setValidator(new QIntValidator(0,9999,this));
}

Login::~Login()
{
    delete ui;
}

void Login::on_BtnLogin_clicked()
{
    QString site_url="http://86.50.21.128:3001/login";
    QNetworkRequest request(site_url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        // muuttaa cardNumberin ja PIN json muotoon
    QJsonObject json;
    json["cardNumber"] = ui->cardNumber->text();
    json["pin"] = ui->Pin->text();
    // lähettää tiedot post:illa ja saadaan takaisin tokeni
    reply = manager->post(request, QJsonDocument(json).toJson());

    connect(reply, &QNetworkReply::finished, this, &Login::loginSlot);
}
void Login::loginSlot()
{
    // Tarkistetaan verkkovirheet ja se että PIN ja Kortti ovat oikeita
    if (reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt()==401){
        ui->TextP->setText("Kirjautuminen epäonnistui!\nVäärä PIN tai kortin numero!");
        qDebug()<<"Kirjautuminen epäonnistui! Väärä PIN tai kortin numero";
        logInTries++;
        if (logInTries ==3){
            ui->BtnLogin->setEnabled(false);
            ui->TextP->setText("Kortti lukittu!\nLiian monta yritystä.");
        }
    }else if((reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt()==500)){
        ui->TextP->setText("Verkkovirhe!");
        qWarning() << "Network error:" << reply->errorString();
        qDebug()<<"Network error:";
        reply->deleteLater();
        return;
    }else {

        QByteArray response_data=reply->readAll();
            // Muunnetaan vastaus QByteArray-tyyppisestä JSON-dokumentiksi
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        // Muunnetaan JSON-dokumentti JSON-arrayksi
        QJsonObject json_obj = json_doc.object();
        // Käsitellään JSON-Objectia

        QString token = json_obj["token"].toString();

        QString idCard = json_obj["cardNumber"].toString();
        if(idCard.isEmpty()){
            idCard = QString::number(json_obj["cardNumber"].toInt());
        }



        // tarkistaa saatiinko token vai onko se tyhjä
        if (!token.isEmpty()){
            QByteArray myToken="Bearer "+token.toUtf8();
            Session::instance().setidCard(idCard);



            // TESTI tokenin talletus
            Session::instance().setToken(token);  // vain pelkkä token ilman "Bearer "

            // alkuperänen
            //Session::instance().setToken("Bearer " + token);

            qDebug()<<"Kirjautuminen onnistui!";
            ui->TextP->setText("Kirjautuminen onnistui!");

            mainPageWindow = new mainPage;
            //aukaisee uuden ikkunan ja tuo sen eteen
            mainPageWindow->show();
            mainPageWindow->raise();
            this->hide(); //piilottaa sen login ikkunan
        } else {
            qDebug()<<"VIRHE! Täytä PIN ja kortin numero!";
            ui->TextP->setText("VIRHE! Täytä PIN ja kortin numero!");
        }
        reply->deleteLater();
    }
};
