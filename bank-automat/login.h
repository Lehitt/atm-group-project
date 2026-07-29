#ifndef LOGIN_H
#define LOGIN_H
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>


#include <QWidget>

namespace Ui {
class Login;
}

class mainPage;

class Login : public QWidget
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();

private slots:
    void on_BtnLogin_clicked();
    void loginSlot();


private:
    Ui::Login *ui;
    QNetworkAccessManager *manager;
    QNetworkReply *reply;
    QByteArray webToken;
    mainPage *mainPageWindow;
    int logInTries =0;

};

// TESTI tokenin talletus

class Session {
public:
    static Session& instance() {
    static Session sess;
    return sess;
    }

    void setToken(const QString& t) { token = t; }
    QString getToken() const { return token; }

    void setidCard(const QString& id) {idCard  = id; }
    QString getidCard() const { return idCard; }

    // teesti
    int getCardNumber() const { return currentCardNumber; }
    void setCardNumber(int number) { currentCardNumber = number; }



private:
    QString token;
    QString idCard;

    // teesti
    int currentCardNumber;

    };



#endif // LOGIN_H
