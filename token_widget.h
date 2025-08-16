//
// Created by tau on 12/08/25.
//

#ifndef TOKEN_WIDGET_H
#define TOKEN_WIDGET_H
#include <QWidget>
#include <QPropertyAnimation>

#include "controller.h"
#include "token.h"

QT_BEGIN_NAMESPACE

namespace Ui {
    class TokenWidget;
}

QT_END_NAMESPACE

class TokenWidget : public QWidget {
    Q_OBJECT

    public:
        long id;

    TokenWidget(QWidget* parent = nullptr);
        TokenWidget(QWidget* parent, Token& token);
    void setup(Token& token);
    ~TokenWidget();
        void update_with_token(Token& token);
        void set_animation(Token& token);
    void reset_animation(Token& token);

private:
        Ui::TokenWidget* ui;
        QPropertyAnimation* animation = nullptr;
        Controller* controller = nullptr;
        void send_signal_clicked_delete();
        void send_signal_clicked_edit();

    signals:
        void clicked_delete(long id);
        void clicked_edit(long id);
};

#endif //TOKEN_WIDGET_H
