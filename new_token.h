//
// Created by tau on 27/06/25.
//

#ifndef NEW_TOKEN_H
#define NEW_TOKEN_H

#include <QDialog>

#include "controller.h"

QT_BEGIN_NAMESPACE

namespace Ui {
    class NewToken;
}

QT_END_NAMESPACE

class NewToken : public QDialog {

        Q_OBJECT

    public:
        NewToken(QWidget* parent = nullptr);
        ~NewToken();
        void create_token(Controller* controller);
        void edit_token(Controller* controller);
        void setup_edit(Token& token);
        long id_to_edit;

    private:
        Ui::NewToken* ui;
};

#endif // NEW_TOKEN_H
