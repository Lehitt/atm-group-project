#ifndef TRANSACTIONSPAGE_H
#define TRANSACTIONSPAGE_H

#include "accountController.h"
#include <QWidget>
#include <QNetworkAccessManager>
#include <QAbstractTableModel>
#include <QVector>
#include <QString>
#include <QTimer>
namespace Ui {
class TransactionsPage;
}

// mainPage luokan määritys
class mainPage;
class Login;
// transaction tableview:n sarakkeet
/*struct Transaction
{
    int idTransaction;
    QString date;
    double amount;
    QString type;
};*/

// TableModel tilitapahtumille
class TransactionsHistory : public QAbstractTableModel {
    Q_OBJECT

public:
    explicit TransactionsHistory(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;


    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    void setTransactions(const QVector<Transaction> &transactions);

private:
    QVector<Transaction> m_transactions;

};

// tilitapahtumat ikkuna
class TransactionsPage : public QWidget
{
    Q_OBJECT

public:
    explicit TransactionsPage(QWidget *parent = nullptr);
    ~TransactionsPage();

private:
    Ui::TransactionsPage *ui;
    mainPage *mainPageWindow;
    QNetworkAccessManager *manager;
    TransactionsHistory *model;

    QString m_token;
    QString m_cardNumber;

    QTimer*Timer;
    Login *loginWindow;

    void getBalance();
    void getTransactionsHistory();


private slots:
    void on_BtnExitTransactions_clicked();
    void timeout();
};

#endif // TRANSACTIONSPAGE_H
