#include "mainwindow.hpp"
#include "ui_mainwindow.h"

MainWindow::MainWindow(std::shared_ptr<QtChatClient> chat_client, QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , chat_client_(chat_client) 
{
    ui->setupUi(this);

    connect(ui->send_button, &QPushButton::clicked, this, &MainWindow::onSendClicked);
    connect(ui->connect_button, &QPushButton::clicked, this, &MainWindow::onConnectClicked);
    connect(ui->message_input, &QLineEdit::returnPressed, this, &MainWindow::onSendClicked);

    if (chat_client_) 
    {
        connect(chat_client_.get(), &QtChatClient::messageReceived, this, &MainWindow::appendMessage);
        connect(chat_client_.get(), &QtChatClient::statusMessage, this, &MainWindow::appendStatus);
        connect(chat_client_.get(), &QtChatClient::onlineInfo, this, &MainWindow::updateOnlineInfo);
        connect(chat_client_.get(), &QtChatClient::repeatConnection, this, &MainWindow::toggleUiState);
    }
}

MainWindow::~MainWindow() 
{
    delete ui;
}

void MainWindow::onSendClicked() 
{
    QString text = ui->message_input->text().trimmed();
    if (!text.isEmpty() && chat_client_) 
    {
        chat_client_->DoWrite(text.toStdString());
        
        ui->chat_history->append("<span style='color:green;'>[You]: </span>" + text);
        ui->message_input->clear();
    }
}

void MainWindow::onConnectClicked()
{
    QString ip_str = ui->ip_input->text().trimmed();
    QString username_str = ui->username_input->text().trimmed();

    if (ip_str.isEmpty() || username_str.isEmpty()) 
    {
        ui->chat_history->append("<span style='color:red;'>* Invalid IP address or enter a username! *</span>");
        return;
    }

    try
    {
        boost::asio::ip::tcp::endpoint ep(boost::asio::ip::make_address(ip_str.toStdString()), 4242);
        if (chat_client_)
        {
            chat_client_->DoConnect(ep);
            chat_client_->DoWrite(username_str.toStdString());
            toggleUiState(true);
        }
    }
    catch(const std::exception& e)
    {
        ui->chat_history->append("<span style='color:red;'>* Error: Incorrect IP format! *</span>");
    }
}

void MainWindow::updateOnlineInfo(short diff)
{
    ui->online_info->setText("Online Users: " + QString::number(diff));
}

void MainWindow::appendMessage(const QString& message) 
{
    ui->chat_history->append(message);
}

void MainWindow::appendStatus(const QString& status) 
{
    ui->chat_history->append("<i>* " + status + " *</i>");
}

void MainWindow::toggleUiState(bool connected)
{
    //Connect settings objects
    ui->username_label->setEnabled(!connected);
    ui->username_input->setEnabled(!connected);
    ui->ip_label->setEnabled(!connected);
    ui->ip_input->setEnabled(!connected);
    ui->port_label->setEnabled(!connected);
    ui->port_info->setEnabled(!connected);
    ui->connect_button->setEnabled(!connected);

    //Chat client objects
    ui->chat_history->setEnabled(connected);
    ui->message_input->setEnabled(connected);
    ui->send_button->setEnabled(connected);
}