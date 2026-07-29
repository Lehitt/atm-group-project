/********************************************************************************
** Form generated from reading UI file 'transactionspage.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TRANSACTIONSPAGE_H
#define UI_TRANSACTIONSPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_TransactionsPage
{
public:
    QPushButton *BtnExitTransactions;
    QLabel *balanceLabel;
    QTableView *transactionsTable;

    void setupUi(QWidget *TransactionsPage)
    {
        if (TransactionsPage->objectName().isEmpty())
            TransactionsPage->setObjectName("TransactionsPage");
        TransactionsPage->resize(629, 411);
        BtnExitTransactions = new QPushButton(TransactionsPage);
        BtnExitTransactions->setObjectName("BtnExitTransactions");
        BtnExitTransactions->setGeometry(QRect(10, 10, 75, 24));
        balanceLabel = new QLabel(TransactionsPage);
        balanceLabel->setObjectName("balanceLabel");
        balanceLabel->setGeometry(QRect(270, 10, 81, 31));
        transactionsTable = new QTableView(TransactionsPage);
        transactionsTable->setObjectName("transactionsTable");
        transactionsTable->setGeometry(QRect(10, 40, 601, 331));

        retranslateUi(TransactionsPage);

        QMetaObject::connectSlotsByName(TransactionsPage);
    } // setupUi

    void retranslateUi(QWidget *TransactionsPage)
    {
        TransactionsPage->setWindowTitle(QCoreApplication::translate("TransactionsPage", "Form", nullptr));
        BtnExitTransactions->setText(QCoreApplication::translate("TransactionsPage", "Poistu", nullptr));
        balanceLabel->setText(QCoreApplication::translate("TransactionsPage", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TransactionsPage: public Ui_TransactionsPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TRANSACTIONSPAGE_H
