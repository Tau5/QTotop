//
// Created by tau on 27/06/25.
//

#include "main_window.h"

#include <ui_token.h>
#include <QErrorMessage>

#include "new_token.h"
#include "token_widget.h"
#include "ui_main_window.h"

MainWindow::MainWindow(QWidget* parent)
    :QMainWindow(parent), ui(new Ui::MainWindow) {

    ui->setupUi(this);
    connect(ui->buttonNew, &QPushButton::clicked, this, &MainWindow::new_token);

    this->controller = new Controller();

    for (Token& token : controller->tokenList) {
        create_widget_from_token(token);
    }

    this->updateTimer = new QTimer(this);

    connect(updateTimer, &QTimer::timeout, this, QOverload<>::of(&MainWindow::update_token_widgets));
    updateTimer->start(100);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::new_token() {
    new_token_dialog = new NewToken(this);
    new_token_dialog->setModal(true);
    new_token_dialog->show();
    connect(new_token_dialog, &QDialog::accepted, this, &MainWindow::create_token_from_dialog);
}


void MainWindow::show_edit_token_dialog(long id) {
    auto maybe_token = controller->get_token(id);
    if (maybe_token.has_value()) {
        auto token = maybe_token.value();
        new_token_dialog = new NewToken(this);
        new_token_dialog->setup_edit(*token);
        new_token_dialog->setModal(true);
        new_token_dialog->show();
        connect(new_token_dialog, &QDialog::accepted, this, &MainWindow::edit_token_from_dialog);
    } else {
        auto msg = new QErrorMessage(this);
        msg->showMessage("Couldn't find token to edit");
    }
}

void MainWindow::create_token_from_dialog() {
    if (new_token_dialog != nullptr) {
        new_token_dialog->create_token(controller);

        create_widget_from_token(controller->tokenList[controller->tokenList.size() - 1]);
    }

}

void MainWindow::create_widget_from_token(Token& token) {
    auto token_widget = new TokenWidget(this);
    token_widget->setup(token);
    connect(token_widget, &TokenWidget::clicked_delete, this, &MainWindow::delete_token);
    connect(token_widget, &TokenWidget::clicked_edit, this, &MainWindow::show_edit_token_dialog);
    token_widgets.push_back(token_widget);
    ui->tokenList->addWidget(token_widget);
    //ui->tokenList->removeItem(
    //    ui->tokenList->spacerItem()
    //);

    //ui->tokenList->addSpacerItem(
    //    new QSpacerItem(100, 20, QSizePolicy::Minimum, QSizePolicy::Expanding)
    //);
    token_widget->show();
}

void MainWindow::update_token_widgets() {
    for (int i = 0; i < ui->tokenList->count(); i++) {
        auto widget = token_widgets[i];

        for (auto ij = controller->tokenList.begin(); ij != controller->tokenList.end(); ij++) {
            if (ij->id == widget->id) {
                widget->update_with_token(*ij);
                break;
            }
        }
    }
}


void MainWindow::update_token_widget_with_id(long id) {
    for (int i = 0; i < ui->tokenList->count(); i++) {
        auto widget = token_widgets[i];
        if (widget->id == id) {
            if (auto token = controller->get_token(id)) {
                widget->update_with_token(*token.value());
                widget->reset_animation(*token.value());
            }
            break;
        }
    }
}

void MainWindow::delete_token(long id) {
    for (auto it = token_widgets.begin(); it != token_widgets.end(); it++) {
        if ((*it.base())->id == id) {
            ui->tokenList->removeWidget(*it.base());
            (*it.base())->deleteLater();
            token_widgets.erase(it);
            controller->delete_token(id);
            break;
        }
    }
}

void MainWindow::edit_token_from_dialog() {
    if (new_token_dialog != nullptr) {
        new_token_dialog->edit_token(controller);

        update_token_widget_with_id(new_token_dialog->id_to_edit);
    }
}

void MainWindow::closeEvent(QCloseEvent* event) {
    controller->save();
    QMainWindow::closeEvent(event);
}

