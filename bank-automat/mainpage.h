#ifndef MAINPAGE_H
#define MAINPAGE_H
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QWidget>
#include <QPushButton>
#include <QTimer>


namespace Ui {
class mainPage;
}



//Luokkien määrittely
class Login;
class TransactionsPage;
class CardPage;
class withdrawDeposit;


class mainPage : public QWidget
{
    Q_OBJECT

public:
    explicit mainPage(QWidget *parent = nullptr);
    ~mainPage();


private slots:

    void menuButtonsSlot();
    void openLoginPage();
    void openTransactionsPage();
    void openCardPage();
    void openWithdrawdeposit();
    void timeout();

private:
    Ui::mainPage *ui;
    Login *loginWindow;
    CardPage *CardPageWindow;
    TransactionsPage *TransactionsPageWindow;
    withdrawDeposit *withdrawWindow;
    //ja pitää lisätä erillinen class jokaiselle napille
    //TÄHÄN tiedoston, jos includaa .h tiedoston voi tulla looppi mikä saattaa rikkoo asioita :(
    //Toki saa kokeilla
    // tänne tulee lisää
    QString m_token;
    QTimer*Timer;
};

#endif // MAINPAGE_H

