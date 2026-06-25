#ifndef UDPWORKER_H
#define UDPWORKER_H

#include <QUdpSocket>
#include <QNetworkDatagram>
#include <QDateTime>


#define BIND_PORT 12345

class UDPworker : public QObject
{
    Q_OBJECT
public:
    explicit UDPworker(QObject *parent = nullptr);
    void InitSocket( void );
    void ReadDatagram( QNetworkDatagram datagram);
    void SendDatagram(QByteArray data );
    /*--Мои методы--*/
    void startCustomDatagram(QByteArray data);
    void readCustom(QNetworkDatagram datagram);


private slots:
    void readPendingDatagrams(void);
    void readCustomDatagrams(void);//- моё

private:
    QUdpSocket* serviceUdpSocket;
    QUdpSocket* customSocket;//- моё

signals:
    void sig_sendTimeToGUI(QDateTime data);
    void sig_bytesAndAddressToGUI(QString senderAddress, int senderPort, int bytes);//- моё

};

#endif // UDPWORKER_H
