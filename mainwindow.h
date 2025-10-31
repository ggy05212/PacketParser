#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "packetparser.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onActionOpenFile();               // 打开文件按钮
    void onPacketParsed(const PacketInfo &info);  // 接收解析后的数据包
    void onParseFinished();                // 解析完成后更新UI

private:
    Ui::MainWindow *ui;
    PacketParser *m_parser;
};
#endif // MAINWINDOW_H
