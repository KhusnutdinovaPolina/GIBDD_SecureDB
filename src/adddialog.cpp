#include "adddialog.h"
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <cstring>
#include <utils.h>

AddDialog::AddDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Добавление новой записи");
    setFixedSize(400, 300);

    fioEdit = new QLineEdit(this);
    brandEdit = new QLineEdit(this);
    plateEdit = new QLineEdit(this);
    issueDateEdit = new QLineEdit(this);
    techDateEdit = new QLineEdit(this);

    // Плейсхолдеры для подсказок
    fioEdit->setPlaceholderText("Иванов Иван Иванович");
    brandEdit->setPlaceholderText("Lada Vesta");
    plateEdit->setPlaceholderText("А123ВС77");
    issueDateEdit->setPlaceholderText("2020-01-01");
    techDateEdit->setPlaceholderText("2023-05-10");

    // Разрешаем только заглавные русские буквы, цифры и формат А123ВС77
    QRegularExpression plateRegex("^[АВЕКМНОРСТУХ]\\d{3}[АВЕКМНОРСТУХ]{2}\\d{2,3}$");
    QValidator *plateValidator = new QRegularExpressionValidator(plateRegex, this);
    plateEdit->setValidator(plateValidator);

    // Маски для дат (формат ГГГГ-ММ-ДД)
    issueDateEdit->setInputMask("9999-99-99;_");
    techDateEdit->setInputMask("9999-99-99;_");

    QFormLayout *formLayout = new QFormLayout();
    formLayout->addRow("ФИО владельца:", fioEdit);
    formLayout->addRow("Марка машины:", brandEdit);
    formLayout->addRow("№ машины:", plateEdit);
    formLayout->addRow("Дата выпуска:", issueDateEdit);
    formLayout->addRow("Дата ТО:", techDateEdit);

    QPushButton *saveBtn = new QPushButton("Сохранить", this);
    QPushButton *cancelBtn = new QPushButton("Отмена", this);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addWidget(saveBtn);
    btnLayout->addWidget(cancelBtn);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(formLayout);
    mainLayout->addLayout(btnLayout);

    connect(saveBtn, &QPushButton::clicked, this, &AddDialog::onSaveClicked);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

void AddDialog::onSaveClicked() {

    if (!isValidDate(issueDateEdit->text().toStdString()) ||
    !isValidDate(techDateEdit->text().toStdString())) {
        QMessageBox::warning(this, "Ошибка", "Некорректная дата! Проверьте формат (ГГГГ-ММ-ДД).");
        return;
    }


    std::memset(&record, 0, sizeof(record));
    std::strncpy(record.fio, fioEdit->text().toStdString().c_str(), sizeof(record.fio) - 1);
    std::strncpy(record.brand, brandEdit->text().toStdString().c_str(), sizeof(record.brand) - 1);
    std::strncpy(record.plate, plateEdit->text().toStdString().c_str(), sizeof(record.plate) - 1);
    std::strncpy(record.issueDate, issueDateEdit->text().toStdString().c_str(), sizeof(record.issueDate) - 1);
    std::strncpy(record.lastTechDate, techDateEdit->text().toStdString().c_str(), sizeof(record.lastTechDate) - 1);

    accept(); // Закрываем диалог с успехом
}

CarRecord AddDialog::getRecord() const {
    return record;
}