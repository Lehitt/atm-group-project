#ifndef WITHDRAWDEPOSIT_H
#define WITHDRAWDEPOSIT_H

#include <QWidget>
#include "accountController.h" // Tärkeä!
#include "mainPage.h"
#include <QTimer>

namespace Ui {
class withdrawDeposit;
}
class Login;

class withdrawDeposit : public QWidget
{
    Q_OBJECT

public:
    explicit withdrawDeposit(QWidget *parent = nullptr);
    ~withdrawDeposit();
    void setCredentials(int id, QString token);

    // Lisätään metodi session asettamiseen
    void setControllerSession(QString token, int id);
    void initSession(QString token, int id);

    void getBalance();

private slots:
    void on_btnWithdraw_clicked();
    void on_btnDeposit_clicked();
    void on_btnPoistu_clicked();
    void updateBalanceDisplay(double balance);
    void timeout();

private:
    Ui::withdrawDeposit *ui;
    AccountController *controller;
    Login *loginWindow;
    mainPage *mainPageWindow;
    QTimer*Timer;


    // teesti
    void sendTransaction(const QString &type);
    QNetworkAccessManager *manager;

//test
protected:
    void showEvent(QShowEvent *event) override;
};

#endif
