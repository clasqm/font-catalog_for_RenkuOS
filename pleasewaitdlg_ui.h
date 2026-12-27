/********************************************************************************
** Form generated from reading UI file 'PleaseWait.ui'
**
** Created by: Qt User Interface Compiler version 4.8.6
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef PLEASEWAITDLG_UI_H
#define PLEASEWAITDLG_UI_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QApplication>
#include <QtGui/QButtonGroup>
#include <QtGui/QDialog>
#include <QtGui/QGridLayout>
#include <QtGui/QHeaderView>
#include <QtGui/QLabel>

QT_BEGIN_NAMESPACE

class Ui_PleaseWaitDialog
{
public:
    QGridLayout *gridLayout;
    QLabel *label;

    void setupUi(QDialog *PleaseWaitDialog)
    {
        if (PleaseWaitDialog->objectName().isEmpty())
            PleaseWaitDialog->setObjectName(QString::fromUtf8("PleaseWaitDialog"));
        PleaseWaitDialog->resize(652, 412);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/icons/system.png"), QSize(), QIcon::Normal, QIcon::Off);
        PleaseWaitDialog->setWindowIcon(icon);
        PleaseWaitDialog->setModal(false);
        gridLayout = new QGridLayout(PleaseWaitDialog);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        label = new QLabel(PleaseWaitDialog);
        label->setObjectName(QString::fromUtf8("label"));
        QFont font;
        font.setPointSize(58);
        label->setFont(font);
        label->setPixmap(QPixmap(QString::fromUtf8(":/images/images/PleaseWait.png")));

        gridLayout->addWidget(label, 0, 0, 1, 1);


        retranslateUi(PleaseWaitDialog);

        QMetaObject::connectSlotsByName(PleaseWaitDialog);
    } // setupUi

    void retranslateUi(QDialog *PleaseWaitDialog)
    {
        PleaseWaitDialog->setWindowTitle(QString());
    } // retranslateUi

};

namespace Ui {
    class PleaseWaitDialog: public Ui_PleaseWaitDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // PLEASEWAITDLG_UI_H
