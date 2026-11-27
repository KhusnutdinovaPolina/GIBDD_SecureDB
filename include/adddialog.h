#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include "models.h"

class AddDialog : public QDialog {
    Q_OBJECT
public:
    AddDialog(QWidget *parent = nullptr);
    CarRecord getRecord() const;

    private slots:
        void onSaveClicked();

private:
    QLineEdit *fioEdit;
    QLineEdit *brandEdit;
    QLineEdit *plateEdit;
    QLineEdit *issueDateEdit;
    QLineEdit *techDateEdit;
    CarRecord record;
};