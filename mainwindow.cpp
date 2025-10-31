#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QProgressDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), m_parser(new PacketParser(this)) {
    ui->setupUi(this);
    setWindowTitle("PCAP Viewer");

    // 初始化表格（数据包列表）
    ui->packetTable->setColumnCount(6);
    ui->packetTable->setHorizontalHeaderLabels(
        {"序号", "时间戳", "源地址", "目的地址", "协议", "长度"});
    ui->packetTable->horizontalHeader()->setStretchLastSection(true);

    // 关联信号槽
    connect(ui->actionOpen, &QAction::triggered, this, &MainWindow::onActionOpenFile);
    connect(m_parser, &PacketParser::packetParsed, this, &MainWindow::onPacketParsed);
    connect(m_parser, &PacketParser::parseFinished, this, &MainWindow::onParseFinished);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::onActionOpenFile() {
    // 打开文件选择对话框
    QString filePath = QFileDialog::getOpenFileName(
        this, "选择PCAP文件", "", "PCAP Files (*.pcap *.pcapng)");
    if (filePath.isEmpty()) return;

    // 清空之前的数据
    ui->packetTable->setRowCount(0);
    ui->detailText->clear();

    // 打开文件并解析
    if (m_parser->openFile(filePath)) {
        QProgressDialog progress("正在解析数据包...", "取消", 0, 0, this);
        progress.setWindowTitle("解析中");
        progress.setWindowModality(Qt::WindowModal);
        progress.show();

        // 启动解析（建议在子线程中执行，避免UI卡顿）
        m_parser->parseAllPackets();
    } else {
        QMessageBox::warning(this, "错误", "无法打开PCAP文件！");
    }
}

void MainWindow::onPacketParsed(const PacketInfo &info) {
    // 添加到表格
    int row = ui->packetTable->rowCount();
    ui->packetTable->insertRow(row);
    ui->packetTable->setItem(row, 0, new QTableWidgetItem(QString::number(info.index)));
    ui->packetTable->setItem(row, 1, new QTableWidgetItem(info.timestamp));
    ui->packetTable->setItem(row, 2, new QTableWidgetItem(info.srcIp.isEmpty() ? info.srcMac : info.srcIp));
    ui->packetTable->setItem(row, 3, new QTableWidgetItem(info.dstIp.isEmpty() ? info.dstMac : info.dstIp));
    ui->packetTable->setItem(row, 4, new QTableWidgetItem(info.protocol));
    ui->packetTable->setItem(row, 5, new QTableWidgetItem(QString::number(info.length)));
}

void MainWindow::onParseFinished() {
    QMessageBox::information(this, "完成",
        QString("解析完成，共%1个数据包").arg(ui->packetTable->rowCount()));
}
