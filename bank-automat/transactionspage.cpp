#include "transactionspage.h"
#include "ui_transactionspage.h"
#include "mainpage.h"
#include "ui_mainpage.h"
#include "login.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QNetworkAccessManager>
#include <QUrl>
#include <QDebug>


#include <QAbstractTableModel>
#include <QVector>
#include <QString>


TransactionsHistory::TransactionsHistory(QObject *parent)
    : QAbstractTableModel(parent)
{
}

int TransactionsHistory::rowCount(const QModelIndex &) const
{
    return m_transactions.size();
}

int TransactionsHistory::columnCount(const QModelIndex &) const
{
    return 4; // idTransaction, date, amount, type
}

QVariant TransactionsHistory::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || role != Qt::DisplayRole)
        return {};

    const Transaction &t = m_transactions.at(index.row());

    switch (index.column()) {
    case 0: return t.idTransaction;
    case 1: return t.date;
    case 2: return QString::number(t.amount, 'f', 2) + " €";
    case 3: return t.type;
    }
    return {};
}

void TransactionsHistory::setTransactions(const QVector<Transaction> &transactions)
{
    beginResetModel();
    m_transactions = transactions;
    endResetModel();
}


// antaa kolumneille nimet
QVariant TransactionsHistory::headerData(int section,
                                         Qt::Orientation orientation,
                                         int role) const
{
    if (role != Qt::DisplayRole)
        return {};

    if (orientation == Qt::Horizontal) {
        switch (section) {
        case 0: return "ID";
        case 1: return "Date";
        case 2: return "Amount (€)";
        case 3: return "Type";
        }
    }

    return {};
}


TransactionsPage::TransactionsPage(QWidget *parent)
    : QWidget(parent),
    ui(new Ui::TransactionsPage),
    manager(new QNetworkAccessManager(this))
{
    ui->setupUi(this);

    Timer = new QTimer(this);
    connect(Timer, &QTimer::timeout, this, &TransactionsPage::timeout);
    Timer->start(30000); // 30 sekuntia

    model = new TransactionsHistory(this);
    ui->transactionsTable->setModel(model);
    ui->transactionsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    getBalance();
    getTransactionsHistory();
}

TransactionsPage::~TransactionsPage()
{
    delete ui;
}

void TransactionsPage::on_BtnExitTransactions_clicked(){
    // avaa main näkymän uudelleen kun "Poistu" nappia painetaan
    Timer->stop();
    mainPageWindow = new mainPage;
    mainPageWindow->show();
    this->hide();
}

void TransactionsPage::timeout(){
    Timer->stop();
    loginWindow = new Login();
    loginWindow->show();
    this->close();
}


void TransactionsPage::getBalance()
{
    QString site_url = "http://86.50.21.128:3001/transactions/balance";
    QNetworkRequest request{ QUrl(site_url) };
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    // noutaa tokenin
    QString bearerToken = "Bearer " + Session::instance().getToken();
    request.setRawHeader("Authorization", bearerToken.toUtf8());

    QNetworkReply* reply = manager->get(request);

    connect(reply, &QNetworkReply::finished, [this, reply]() {
        QByteArray rawJson = reply->readAll();

        // tulostaa saldon
        //qDebug() << "saldo:" << rawJson;

        if (reply->error() != QNetworkReply::NoError) {
            qDebug() << "Network error:" << reply->errorString();
            ui->balanceLabel->setText("Virhe: " + reply->errorString());
            reply->deleteLater();
            return;
        }

        QJsonDocument doc = QJsonDocument::fromJson(rawJson);
        QJsonObject obj = doc.object();

        if (obj.contains("balance")) {
            QString balanceStr = obj["balance"].toString();
            ui->balanceLabel->setText(balanceStr + " €");
        } else {
            ui->balanceLabel->setText("Balance puuttuu");
        }

        reply->deleteLater();
    });
}

void TransactionsPage::getTransactionsHistory()
{
    QString url = "http://86.50.21.128:3001/transactions/history";

    QNetworkRequest request(QUrl{url});
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

     QString token = Session::instance().getToken();

    // tulostaa tokenin
    // qDebug() << "token:" << token;


    // noutaa tokenin
    QString bearerToken = "Bearer " + Session::instance().getToken();
    request.setRawHeader("Authorization", bearerToken.toUtf8());

    QNetworkReply* reply = manager->get(request);

    connect(reply, &QNetworkReply::finished, [this, reply]() {
        QByteArray rawJson = reply->readAll();
        reply->deleteLater();

        //qDebug() << "transactions data:" << rawJson;

        QJsonDocument doc = QJsonDocument::fromJson(rawJson);
        if (!doc.isArray()) {
            qDebug() << "Transactions JSON is not an array";
            return;
        }

        QVector<Transaction> transactions;
        for (const auto &objRef : doc.array()) {
            QJsonObject obj = objRef.toObject();
            Transaction t;

            t.idTransaction = obj["idTransaction"].toInt();
                QString datetime = obj["Date"].toString();
                QDateTime date = QDateTime::fromString(datetime, Qt::ISODateWithMs);
                date = date.toLocalTime();

            t.date = date.toString("yyyy-MM-dd HH:mm:ss");
            t.amount = obj["Amount"].toString().toDouble();
            t.type = obj["Type"].toString();
            transactions.append(t);
        }

        // näyttää vain 10 viimeisintä tilitapahtumaa
        while (transactions.size() > 10)
            transactions.removeFirst();

        model->setTransactions(transactions);
    });
}
