/********************************************************************************
** Form generated from reading UI file 'withdrawalpage.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WITHDRAWALPAGE_H
#define UI_WITHDRAWALPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_WithdrawalPage
{
public:

    void setupUi(QWidget *WithdrawalPage)
    {
        if (WithdrawalPage->objectName().isEmpty())
            WithdrawalPage->setObjectName("WithdrawalPage");
        WithdrawalPage->resize(400, 300);

        retranslateUi(WithdrawalPage);

        QMetaObject::connectSlotsByName(WithdrawalPage);
    } // setupUi

    void retranslateUi(QWidget *WithdrawalPage)
    {
        WithdrawalPage->setWindowTitle(QCoreApplication::translate("WithdrawalPage", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class WithdrawalPage: public Ui_WithdrawalPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WITHDRAWALPAGE_H
