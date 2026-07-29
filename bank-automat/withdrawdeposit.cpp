#include "withdrawdeposit.h"
#include "ui_withdrawdeposit.h"
#include "mainPage.h"
#include "login.h"
#include "accountcontroller.h"
#include <QMessageBox>
#include <QNetworkRequest>
#include <QDebug>
#include <QString>

withdrawDeposit::withdrawDeposit(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::withdrawDeposit)
    , controller(new AccountController(this)) // Alustetaan kontrolleri
{
    ui->setupUi(this);


    manager = new QNetworkAccessManager(this);

    Timer = new QTimer(this);
    connect(Timer, &QTimer::timeout, this, &withdrawDeposit::timeout);
    Timer->start(30000); // 30 sekuntia
    // Kytketään kontrollerin signaalit UI-metodeihin
    connect(controller, &AccountController::balanceReady, this, &withdrawDeposit::updateBalanceDisplay);

    connect(controller, &AccountController::withdrawSuccess, this, [this]() {
        QMessageBox::information(this, "Nosto", "Nosto onnistui!");
        getBalance(); // Päivitetään saldo noston jälkeen
    });

    connect(controller, &AccountController::depositSuccess, this, [this]() {
        QMessageBox::information(this, "Talletus", "Talletus onnistui!");
        getBalance(); // Päivitetään saldo talletuksen jälkeen
    });

    connect(controller, &AccountController::withdrawFailed, this, [this](QString reason) {
        QMessageBox::warning(this, "Virhe", "Nosto epäonnistui: " + reason);
    });

}

// TÄMÄ ON TÄRKEÄ: Tätä kutsutaan heti ikkunan luomisen jälkeen
void withdrawDeposit::setCredentials(int id, QString token) {
    qDebug() << "withdrawDeposit: Asetetaan tunnisteet ID =" << id;
    controller->setCustomerId(id);
    controller->setSession(token, id);

    // NYT meillä on tiedot, haetaan saldo palvelimelta
    getBalance();
}

//test
void withdrawDeposit::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);
    getBalance();
}

withdrawDeposit::~withdrawDeposit()
{
    delete ui;
}


// teesti
void withdrawDeposit::sendTransaction(const QString &type)
{
    bool ok;
    double amount = ui->lineEditSumma->toPlainText().trimmed().toDouble(&ok);

    if (!ok || amount <= 0) {
        QMessageBox::warning(this, "VIRHE", "Syötä kelvollinen summa");
        return;
    }

    // luo json objektin
    QJsonObject json;
    json["amount"] = amount;  // double
    json["type"] = type;      // "otto", "pano"


    //qDebug() << "transaction JSON:" << QJsonDocument(json).toJson(QJsonDocument::Compact);

    controller->newTransaction(amount, type);
}


void withdrawDeposit::on_btnWithdraw_clicked()
{
    sendTransaction("otto"); // nosto
    qDebug() << "Nosto tehty!";
}

void withdrawDeposit::on_btnDeposit_clicked()
{
    sendTransaction("pano"); // talletus
    qDebug() << "Talletus tehty!";
}


// suoritetaan kun saadaan balanceReady signaali
void withdrawDeposit::updateBalanceDisplay(double balance)
{
    qDebug() << "UI vastaanotti uuden saldon:" << balance;
    ui->labelSaldo->setText(QString::number(balance, 'f', 2) + " €");
}



void withdrawDeposit::timeout(){
    Timer->stop();
    loginWindow = new Login();
    loginWindow->show();
    this->close();
}


void withdrawDeposit::on_btnPoistu_clicked()
{
    Timer->stop();
    mainPageWindow = new mainPage;
    mainPageWindow->show();
    this->close();
}


void withdrawDeposit::getBalance()
{
    QString site_url = "http://86.50.21.128:3001/transactions/balance";

    QNetworkRequest request{ QUrl(site_url) };
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QString token = Session::instance().getToken();


    QString bearerToken = "Bearer " + token;
    request.setRawHeader("Authorization", bearerToken.toUtf8());

    QNetworkReply* reply = manager->get(request);



    connect(reply, &QNetworkReply::finished, [this, reply]() {

        QByteArray rawJson = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(rawJson);

        QJsonObject obj = doc.object();


        if (obj.contains("balance")) {
            // Try to parse as double
            bool ok;
            double balanceValue = obj["balance"].toString().toDouble(&ok);
            if (!ok) {
                ui->labelSaldo->setText("Virhe: balance invalid");
            } else {
                ui->labelSaldo->setText(QString::number(balanceValue, 'f', 2) + " €");
            }
        } else {
            ui->labelSaldo->setText("Balance puuttuu");
        }

        reply->deleteLater();
    });
}

