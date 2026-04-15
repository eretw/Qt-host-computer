#include "widget.h"
#include "ui_widget.h"
#include <QSerialPortInfo>
#include <QSerialPort>
#include <QMessageBox>
#include <QString>

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);
    QStringList serialNamePort;
    serialPort = new QSerialPort(this);
    connect(serialPort,SIGNAL(readyRead()),this,SLOT(serialPortReadyRead()));


    foreach(const QSerialPortInfo &info,QSerialPortInfo::availablePorts())
    {
        serialNamePort<<info.portName();
    }
    ui -> serialCb->addItems(serialNamePort);
}

Widget::~Widget()
{
    delete ui;
}
void Widget::serialPortReadyRead()
{
    QString buf;
    buf = QString(serialPort->readAll());
    ui->recvEdit->appendPlainText(buf);
}




//打开串口
void Widget::on_openBt_clicked()
{
    QSerialPort::BaudRate baudRate;
    QSerialPort::DataBits dataBits;
    QSerialPort::StopBits stopBits;
    QSerialPort::Parity parity;
    //设置波特率
    if(ui -> baundrate -> currentText() == "4800")
    {
        baudRate = QSerialPort::Baud4800;
    }else if(ui -> baundrate -> currentText() == "9600")
    {
        baudRate = QSerialPort::Baud9600;
    }else if(ui -> baundrate -> currentText() == "115200")
    {
        baudRate = QSerialPort::Baud115200;
    }
    //设置数据位
    if(ui -> dataCb ->currentText() == "5")
    {
        dataBits = QSerialPort::Data5;
    }else if(ui -> dataCb ->currentText() == "6")
    {
        dataBits = QSerialPort::Data6;
    }else if(ui -> dataCb ->currentText() == "7")
    {
        dataBits = QSerialPort::Data7;
    }else if(ui -> dataCb ->currentText() == "8")
    {
        dataBits = QSerialPort::Data8;
    }
    //设置停止位
    if(ui -> stopCb ->currentText() == "1")
    {
        stopBits = QSerialPort::OneStop;
    }else if(ui -> stopCb ->currentText() == "1.5")
    {
        stopBits = QSerialPort::OneAndHalfStop;
    }else if(ui -> stopCb ->currentText() == "2")
    {
        stopBits = QSerialPort::TwoStop;
    }
    if (ui -> checkCb ->currentText() == "none")
    {
        parity = QSerialPort::NoParity;
    }
    serialPort->setPortName(ui->serialCb->currentText());
    serialPort->setBaudRate(baudRate);
    serialPort->setDataBits(dataBits);
    serialPort->setStopBits(stopBits);
    serialPort->setParity(parity);
    if(serialPort->open(QIODevice::ReadWrite) == true)
    {
        QMessageBox::information(this,"提示","成功");
    }else
    {
        QMessageBox::critical(this,"提示","失败");
    }
}
//退出界面
void Widget::on_pushButton_clicked()
{
    this -> close();
}

void Widget::on_closeBt_clicked()
{
    serialPort -> close();
}

void Widget::on_sendBt_clicked()
{
    serialPort->write(ui -> sendEdit->text().toLocal8Bit().data());
}

void Widget::on_clearBt_clicked()
{
    ui->recvEdit->clear();
}
