#ifndef ACCOUNTCONTROLLER_H
#define ACCOUNTCONTROLLER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QVector>
#include <QString>


struct Transaction {
    int idTransaction;
    QString date;
    double amount;
    QString type;
};

class AccountController : public QObject
{
    Q_OBJECT

public:
    explicit AccountController(QObject *parent = nullptr);

    // Session tiedot (asetetaan AuthControllerista)
    void setSession(const QString &token, int customerId);
    void setCustomerId(int id) { customerId = id; }
    void setSessionToken(QString token) { sessionToken = token; }

    // Tilitoiminnot
    //void fetchBalance();
    void withdrawMoney(int amount);
    void depositMoney (int amount);
    void fetchHistory(); // Lisätty historian haku


    // teesti
    void newTransaction(double amount, const QString &type);



signals:
    // UI-signaalit
    void balanceReady(double balance);
    void withdrawSuccess();
    void withdrawFailed(QString reason);
    void depositSuccess();
    void depositFailed(QString reason);
    void historyReady(const QVector<Transaction> &history);
    void cardsReady(QList<QString> cardTypes);
    void errorOccurred(QString message);

    //teesti
    void transactionSuccess();
    void transactionFailed(QString reason);

private slots:


private:
    QNetworkAccessManager *manager;
    QString sessionToken;
    int customerId;
};

#endif // ACCOUNTCONTROLLER_H
