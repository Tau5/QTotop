//
// Created by tau on 12/08/25.
//

#include "token_widget.h"

#include "controller.h"
#include "token.h"
#include "ui_token.h"

TokenWidget::TokenWidget(QWidget* parent): QWidget(parent), ui(new Ui::TokenWidget) {
    ui->setupUi(this);
}

TokenWidget::TokenWidget(QWidget* parent, Token& token): QWidget(parent), ui(new Ui::TokenWidget) {
    ui->setupUi(this);
    id = token.id;
    update_with_token(token);
    connect(ui->buttonDelete, &QPushButton::clicked, this, &TokenWidget::send_signal_clicked_delete);
}

void TokenWidget::setup(Token& token) {
    ui->barTimeLeft->setMaximum(INT_MAX);
    id = token.id;
    update_with_token(token);
    connect(ui->buttonDelete, &QPushButton::clicked, this, &TokenWidget::send_signal_clicked_delete);
    connect(ui->buttonEdit, &QPushButton::clicked, this, &TokenWidget::send_signal_clicked_edit);
}

TokenWidget::~TokenWidget() {
    delete ui;
}

void TokenWidget::update_with_token(Token& token) {
    auto digits = token.get_code();
    ui->labelTokenName->setText(QString::fromStdString(token.name));
    ui->labelAccount->setText(QString::fromStdString(token.accountName));
    ui->lcdDigits->display((int) digits);
    //ui->barTimeLeft->setValue(token.remaining_time());
    this->set_animation(token);
}

void TokenWidget::set_animation(Token& token) {
    if (animation == nullptr || animation->currentValue() == animation->endValue()) {
        auto now = std::chrono::system_clock::now();
        auto utime_now = now.time_since_epoch();
        auto diff = (std::chrono::seconds(token.utime_to_refresh()) - utime_now);
        auto diff_milli = diff / std::chrono::milliseconds(1);
        auto percentage = (1 - diff_milli / (token.interval * 1000.0)) * INT_MAX;
        animation = new QPropertyAnimation(ui->barTimeLeft, "value", this);
        animation->setDuration(diff_milli);
        animation->setStartValue((int) percentage);
        animation->setEndValue(INT_MAX);
        animation->start();
    }
}

void TokenWidget::reset_animation(Token& token) {
    animation->deleteLater();
    animation = nullptr;
    set_animation(token);
}

void TokenWidget::send_signal_clicked_delete() {
    clicked_delete(this->id);
}

void TokenWidget::send_signal_clicked_edit() {
    clicked_edit(this->id);
}
