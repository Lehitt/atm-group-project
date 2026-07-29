#include "mainPage.h"
#include "ui_mainpage.h"
#include "transactionspage.h"
#include "login.h"
#include "cardpage.h"
#include "withdrawdeposit.h"
#include <QTimer>



mainPage::mainPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::mainPage)
{
    ui->setupUi(this);


    Timer = new QTimer(this);
    connect(Timer, &QTimer::timeout, this, &mainPage::timeout);
    Timer->start(30000); // 30 sekuntia


    connect(ui->BtnTransactions,&QPushButton::clicked,this, &mainPage::menuButtonsSlot);
    connect(ui->BtnCards,&QPushButton::clicked,this, &mainPage::menuButtonsSlot);
    connect(ui->BtnWithdrawal,&QPushButton::clicked,this, &mainPage::menuButtonsSlot);
    connect(ui->BtnExit,&QPushButton::clicked,this, &mainPage::menuButtonsSlot);
}

mainPage::~mainPage()
{
    delete ui;
}

void mainPage::timeout(){
    Timer->stop();
    openLoginPage();
}

void mainPage::openLoginPage() {
    Timer->stop();
    loginWindow = new Login();
    loginWindow->show();
    this->close();
}
//esimerkki joka aukaisee transactions sivun
void mainPage::openTransactionsPage(){
    Timer->stop();
    TransactionsPageWindow = new TransactionsPage();
    TransactionsPageWindow->show();
    this->close();
}

void mainPage::openCardPage(){
    Timer->stop();
    CardPageWindow = new CardPage();
    CardPageWindow->show();
    this->close();
}

void mainPage::openWithdrawdeposit()
{

    Timer->stop();
    withdrawWindow = new withdrawDeposit();
    withdrawWindow->show();
    this->close();
}
void mainPage::menuButtonsSlot()
{
    Timer->start(30000);

    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (btn == ui->BtnTransactions){
        openTransactionsPage(); //nämä tehty esimerkiksi/testiksi että kaikki muuten toimii

    }else if(btn == ui->BtnCards){
        openCardPage();

    }else if (btn == ui->BtnWithdrawal){
        qDebug() << "Nosto/Talletus-nappia painettu!";
        openWithdrawdeposit();
    }

    else if (btn == ui->BtnExit){
        openLoginPage(); // heittää login sivulle kun painetaan POISTU
    }
}

