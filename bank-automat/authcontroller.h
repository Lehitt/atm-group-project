#ifndef AUTHCONTROLLER_H
#define AUTHCONTROLLER_H

#include <QObject>
#include <QNetworkReply>
#include <QNetworkAccessManager>

class AuthController : public QObject
{
    Q_OBJECT
public:
    explicit AuthController(QObject *parent = nullptr);

public slots:
    void login(const QString &username, const QString &password);
  //  void testLogin();

signals:
    void loginSucceeded(const QString &token, int customerId);
    void loginFailed(const QString &error);

private:
    QNetworkAccessManager *manager;
};

#endif // AUTHCONTROLLER_H
