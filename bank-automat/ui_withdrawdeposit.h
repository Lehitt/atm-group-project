/********************************************************************************
** Form generated from reading UI file 'withdrawdeposit.ui'
**
** Created by: Qt User Interface Compiler version 6.8.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WITHDRAWDEPOSIT_H
#define UI_WITHDRAWDEPOSIT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_withdrawDeposit
{
public:
    QPushButton *btnWithdraw;
    QPushButton *btnDeposit;
    QPushButton *btnPoistu;
    QLabel *labelSaldo;
    QTextEdit *lineEditSumma;

    void setupUi(QWidget *withdrawDeposit)
    {
        if (withdrawDeposit->objectName().isEmpty())
            withdrawDeposit->setObjectName("withdrawDeposit");
        withdrawDeposit->resize(880, 596);
        btnWithdraw = new QPushButton(withdrawDeposit);
        btnWithdraw->setObjectName("btnWithdraw");
        btnWithdraw->setGeometry(QRect(290, 220, 141, 101));
        btnDeposit = new QPushButton(withdrawDeposit);
        btnDeposit->setObjectName("btnDeposit");
        btnDeposit->setGeometry(QRect(510, 220, 141, 101));
        btnPoistu = new QPushButton(withdrawDeposit);
        btnPoistu->setObjectName("btnPoistu");
        btnPoistu->setGeometry(QRect(620, 420, 141, 51));
        labelSaldo = new QLabel(withdrawDeposit);
        labelSaldo->setObjectName("labelSaldo");
        labelSaldo->setGeometry(QRect(450, 80, 71, 16));
        lineEditSumma = new QTextEdit(withdrawDeposit);
        lineEditSumma->setObjectName("lineEditSumma");
        lineEditSumma->setEnabled(true);
        lineEditSumma->setGeometry(QRect(360, 160, 231, 31));
        lineEditSumma->setMouseTracking(true);

        retranslateUi(withdrawDeposit);

        QMetaObject::connectSlotsByName(withdrawDeposit);
    } // setupUi

    void retranslateUi(QWidget *withdrawDeposit)
    {
        withdrawDeposit->setWindowTitle(QCoreApplication::translate("withdrawDeposit", "Form", nullptr));
        btnWithdraw->setText(QCoreApplication::translate("withdrawDeposit", "Nosto", nullptr));
        btnDeposit->setText(QCoreApplication::translate("withdrawDeposit", "Talletus", nullptr));
        btnPoistu->setText(QCoreApplication::translate("withdrawDeposit", "Poistu", nullptr));
        labelSaldo->setText(QCoreApplication::translate("withdrawDeposit", "Saldo 0.00", nullptr));
        lineEditSumma->setHtml(QCoreApplication::translate("withdrawDeposit", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", nullptr));
        lineEditSumma->setPlaceholderText(QCoreApplication::translate("withdrawDeposit", "Summa", nullptr));
    } // retranslateUi

};

namespace Ui {
    class withdrawDeposit: public Ui_withdrawDeposit {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WITHDRAWDEPOSIT_H
