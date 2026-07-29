/********************************************************************************
** Form generated from reading UI file 'mainpage.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINPAGE_H
#define UI_MAINPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_mainPage
{
public:
    QLabel *mainPageText;
    QPushButton *BtnTransactions;
    QPushButton *BtnCards;
    QPushButton *BtnWithdrawal;
    QPushButton *BtnExit;

    void setupUi(QWidget *mainPage)
    {
        if (mainPage->objectName().isEmpty())
            mainPage->setObjectName("mainPage");
        mainPage->resize(754, 441);
        mainPageText = new QLabel(mainPage);
        mainPageText->setObjectName("mainPageText");
        mainPageText->setGeometry(QRect(250, 10, 451, 131));
        QFont font;
        font.setPointSize(20);
        mainPageText->setFont(font);
        BtnTransactions = new QPushButton(mainPage);
        BtnTransactions->setObjectName("BtnTransactions");
        BtnTransactions->setGeometry(QRect(40, 190, 241, 61));
        QFont font1;
        font1.setPointSize(18);
        BtnTransactions->setFont(font1);
        BtnCards = new QPushButton(mainPage);
        BtnCards->setObjectName("BtnCards");
        BtnCards->setGeometry(QRect(340, 190, 241, 61));
        BtnCards->setFont(font1);
        BtnWithdrawal = new QPushButton(mainPage);
        BtnWithdrawal->setObjectName("BtnWithdrawal");
        BtnWithdrawal->setGeometry(QRect(40, 260, 241, 61));
        BtnWithdrawal->setFont(font1);
        BtnExit = new QPushButton(mainPage);
        BtnExit->setObjectName("BtnExit");
        BtnExit->setGeometry(QRect(340, 260, 241, 61));
        BtnExit->setFont(font1);

        retranslateUi(mainPage);

        QMetaObject::connectSlotsByName(mainPage);
    } // setupUi

    void retranslateUi(QWidget *mainPage)
    {
        mainPage->setWindowTitle(QCoreApplication::translate("mainPage", "Form", nullptr));
        mainPageText->setText(QCoreApplication::translate("mainPage", "P\303\244\303\244valikko", nullptr));
        BtnTransactions->setText(QCoreApplication::translate("mainPage", "Tilitapahtumat", nullptr));
        BtnCards->setText(QCoreApplication::translate("mainPage", "Kortit", nullptr));
        BtnWithdrawal->setText(QCoreApplication::translate("mainPage", "Talletus/Nosto", nullptr));
        BtnExit->setText(QCoreApplication::translate("mainPage", "Poistu", nullptr));
    } // retranslateUi

};

namespace Ui {
    class mainPage: public Ui_mainPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINPAGE_H
