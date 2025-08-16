//
// Created by tau on 12/08/25.
//

#include "new_token.h"
#include "ui_new_token.h"

NewToken::NewToken(QWidget* parent): QDialog(parent), ui(new Ui::NewToken) {
    ui->setupUi(this);

}

NewToken::~NewToken() {
    delete ui;
}

void NewToken::create_token(Controller* controller) {
    TotopCrypt crypt = TOTOP_SHA1;

    switch (ui->comboCrypt->currentIndex()) {
        case 0:
            crypt = TOTOP_SHA1;
            break;
        case 1:
            crypt = TOTOP_SHA256;
            break;
        case 2:
            crypt = TOTOP_SHA512;
            break;
        default:
            break;
    }

    controller->add_token(
        ui->textTokenName->text().toStdString(),
        ui->textAccount->text().toStdString(),
        crypt,
        ui->textToken->text().toStdString(),
        ui->spinInterval->value(),
        ui->spinDigits->value()
    );
}



void NewToken::edit_token(Controller* controller) {
    TotopCrypt crypt = TOTOP_SHA1;

    switch (ui->comboCrypt->currentIndex()) {
    case 0:
        crypt = TOTOP_SHA1;
        break;
    case 1:
        crypt = TOTOP_SHA256;
        break;
    case 2:
        crypt = TOTOP_SHA512;
        break;
    default:
        break;
    }

    Token temp_token = Token(
        id_to_edit,
        ui->textTokenName->text().toStdString(),
        ui->textAccount->text().toStdString(),
        crypt,
        ui->textToken->text().toStdString(),
        ui->spinInterval->value(),
        ui->spinDigits->value()
    );

    controller->edit_token(id_to_edit, std::move(temp_token));
}

void NewToken::setup_edit(Token& token) {
    ui->textTokenName->setText(token.name.data());
    ui->textAccount->setText(token.accountName.data());
    ui->textToken->setText(token.get_key_base32().data());
    id_to_edit = token.id;

    switch (token.crypt) {
    case TOTOP_SHA1:
        ui->comboCrypt->setCurrentIndex(0);
        break;
    case TOTOP_SHA256:
        ui->comboCrypt->setCurrentIndex(1);
        break;
    case TOTOP_SHA512:
        ui->comboCrypt->setCurrentIndex(2);
        break;
    }

    ui->spinInterval->setValue(token.interval);
    ui->spinDigits->setValue(token.digits);
}
