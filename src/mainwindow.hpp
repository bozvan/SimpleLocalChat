#pragma once

#include <QMainWindow>
#include <memory>
#include "qt_chat_client.hpp"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(std::shared_ptr<QtChatClient> chat_client, QWidget* parent = nullptr);
    ~MainWindow();

    void toggleUiState(bool connected);

private slots:
    void onSendClicked();
    void onConnectClicked();
    void updateOnlineInfo(short online);
    void appendMessage(const QString& message);
    void appendStatus(const QString& status);

private:
    Ui::MainWindow* ui;
    
    std::shared_ptr<QtChatClient> chat_client_;
};