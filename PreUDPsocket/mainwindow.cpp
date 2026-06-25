#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    udpWorker = new UDPworker(this);
    udpWorker->InitSocket();

    connect(udpWorker, &UDPworker::sig_sendTimeToGUI, this, &MainWindow::DisplayTime);
    connect(udpWorker, &UDPworker::sig_bytesAndAddressToGUI, this, &MainWindow::DisplayBytes);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [&]{

        QDateTime dateTime = QDateTime::currentDateTime();

        QByteArray dataToSend;
        QDataStream outStr(&dataToSend, QIODevice::WriteOnly);

        outStr << dateTime;

        udpWorker->SendDatagram(dataToSend);
    });

}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pb_start_clicked()
{
    timer->start(TIMER_DELAY);
}


void MainWindow::DisplayTime(QDateTime data)
{
    counterPck++;
    if(counterPck % 20 == 0){
        ui->te_result->clear();
    }

    ui->te_result->append("Текущее время: " + data.toString() + ". "
                "Принято пакетов " + QString::number(counterPck));


}


void MainWindow::on_pb_stop_clicked()
{
    timer->stop();
}

/*-----Мой код------*/
void MainWindow::on_startDatagram_clicked() //- обработка нажатия на кнопку
{
    QString datagramMessage = ui->enterMessage->text(); //- берём надпись из виджета ввода
    QByteArray data = datagramMessage.toUtf8(); //- преобразуем её в массив байтов
    udpWorker->startCustomDatagram(data); //- посылаем массив байтов в метод воркера
}

void MainWindow::DisplayBytes(QString senderAddress, int senderPort, int bytes)
{
    ui->te_result->append("От: " + senderAddress);
    ui->te_result->append("Порт: " + QString::number(senderPort));
    ui->te_result->append("Байтов: " + QString::number(bytes));
}

