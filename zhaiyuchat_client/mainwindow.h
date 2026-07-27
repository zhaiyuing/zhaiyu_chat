#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "logindialog.h"
#include "registerdialog.h"
#include "resetdialog.h"
#include "chatdialog.h"

/******************************************************************************
 *
 * @file       mainwindow.h
 * @brief      主窗口
 *
 * @author     宅鱼
 * @date       2026/05/01
 * @history
 *****************************************************************************/

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void SlotSwitchReg();               //从 登陆界面 进入 注册界面
    void SlotSwitchLogin();             //从 注册界面 返回 登录界面
    void SlotSwitchReset();             //从 登陆界面 进入 重置密码界面
    void SlotSwitchLogin2();            //从 重置密码界面 返回 登录界面
    void SlotSwitchChat();              //从 登录界面 进入 聊天界面

private:
    Ui::MainWindow *ui;
    LoginDialog * _login_dlg;
    RegisterDialog * _reg_dlg;
    ResetDialog * _reset_dlg;
    ChatDialog * _chat_dlg;

};
#endif // MAINWINDOW_H
































