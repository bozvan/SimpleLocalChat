#include "mainwindow.hpp"
#include "ui_mainwindow.h"

MainWindow::MainWindow(std::shared_ptr<QtChatClient> chat_client, QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , chat_client_(chat_client) 
{
    ui->setupUi(this);

    connect(ui->send_button, &QPushButton::clicked, this, &MainWindow::onSendClicked);
    connect(ui->message_input, &QLineEdit::returnPressed, this, &MainWindow::onSendClicked);

    if (chat_client_) {
        connect(chat_client_.get(), &QtChatClient::messageReceived, this, &MainWindow::appendMessage);
        connect(chat_client_.get(), &QtChatClient::statusMessage, this, &MainWindow::appendStatus);
    }
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::onSendClicked() {
    QString text = ui->message_input->text().trimmed();
    if (!text.isEmpty() && chat_client_) {
        chat_client_->DoWrite(text.toStdString());
        
        ui->chat_history->append("[Вы]: " + text);
        ui->message_input->clear();
    }
}

void MainWindow::appendMessage(const QString& message) {
    ui->chat_history->append(message);
}

void MainWindow::appendStatus(const QString& status) {
    ui->chat_history->append("<i>* " + status + " *</i>");
}