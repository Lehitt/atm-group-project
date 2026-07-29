/********************************************************************************
** Form generated from reading UI file 'cardpage.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CARDPAGE_H
#define UI_CARDPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CardPage
{
public:
    QLabel *CardPageText;
    QPushButton *BtnExitCard;
    QLabel *labelCardPageID;
    QLabel *labelCardType;
    QFrame *frame;
    QLabel *label;

    void setupUi(QWidget *CardPage)
    {
        if (CardPage->objectName().isEmpty())
            CardPage->setObjectName("CardPage");
        CardPage->resize(595, 341);
        CardPageText = new QLabel(CardPage);
        CardPageText->setObjectName("CardPageText");
        CardPageText->setGeometry(QRect(40, 30, 81, 81));
        QFont font;
        font.setPointSize(20);
        CardPageText->setFont(font);
        BtnExitCard = new QPushButton(CardPage);
        BtnExitCard->setObjectName("BtnExitCard");
        BtnExitCard->setGeometry(QRect(440, 280, 121, 41));
        labelCardPageID = new QLabel(CardPage);
        labelCardPageID->setObjectName("labelCardPageID");
        labelCardPageID->setGeometry(QRect(150, 90, 91, 61));
        labelCardPageID->setFont(font);
        labelCardType = new QLabel(CardPage);
        labelCardType->setObjectName("labelCardType");
        labelCardType->setGeometry(QRect(150, 50, 401, 41));
        labelCardType->setFont(font);
        frame = new QFrame(CardPage);
        frame->setObjectName("frame");
        frame->setGeometry(QRect(60, 180, 261, 141));
        frame->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    background-color: #2c3e50;    /* Kortin v\303\244ri */\n"
"    border-radius: 15px;          /* Py\303\266ristetyt kulmat */\n"
"    border: 2px solid #ecf0f1;    /* Reunaviiva */\n"
"}"));
        frame->setFrameShape(QFrame::Shape::StyledPanel);
        frame->setFrameShadow(QFrame::Shadow::Raised);
        label = new QLabel(CardPage);
        label->setObjectName("label");
        label->setGeometry(QRect(430, 250, 49, 16));

        retranslateUi(CardPage);

        QMetaObject::connectSlotsByName(CardPage);
    } // setupUi

    void retranslateUi(QWidget *CardPage)
    {
        CardPage->setWindowTitle(QCoreApplication::translate("CardPage", "Form", nullptr));
        CardPageText->setText(QCoreApplication::translate("CardPage", "Kortti:", nullptr));
        BtnExitCard->setText(QCoreApplication::translate("CardPage", "Poistu", nullptr));
        labelCardPageID->setText(QString());
        labelCardType->setText(QString());
        label->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class CardPage: public Ui_CardPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CARDPAGE_H
