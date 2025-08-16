//
// Created by tau on 27/06/25.
//

#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QTimer>

#include "controller.h"
#include "new_token.h"
#include "token_widget.h"

QT_BEGIN_NAMESPACE

namespace Ui {
    class MainWindow;
}

QT_END_NAMESPACE

class MainWindow : public QMainWindow {

    Controller* controller;
    QTimer* updateTimer;
    NewToken* new_token_dialog;
    std::vector<TokenWidget*> token_widgets;
        Q_OBJECT

    public:
        MainWindow(QWidget* parent = nullptr);
        ~MainWindow();
        void new_token();
        void show_edit_token_dialog(long id);
        void create_token_from_dialog();

    private:
        Ui::MainWindow* ui;
        void create_widget_from_token(Token& token);
        void update_token_widgets();
        void update_token_widget_with_id(long id);
        void delete_token(long id);
        void edit_token_from_dialog();
        void closeEvent(QCloseEvent* event);
};

#endif // MAIN_WINDOW_H
