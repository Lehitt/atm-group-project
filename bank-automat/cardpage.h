#ifndef CARDPAGE_H
#define CARDPAGE_H

#include <QWidget>
#include <QNetworkAccessManager>
#include <QAbstractTableModel>
#include <QVector>
#include <QString>
#include <QTimer>
namespace Ui {
class CardPage;
}

// mainPage-luokan eteenpäinmääritys
class mainPage;
class Login;

class CardPage : public QWidget
{
    Q_OBJECT

public:
    explicit CardPage(QWidget *parent = nullptr);
    ~CardPage();

private:
    Ui::CardPage *ui;
    mainPage *mainPageWindow;
    QNetworkAccessManager *manager;
    QTimer*Timer;
    Login *loginWindow;

    void getCardID();
    void getCardType();

private slots:
    void on_BtnExitCard_clicked();
    void timeout();
};

#endif // CARDPAGE_H
