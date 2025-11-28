#ifndef TCPCLIENT_H
#define TCPCLIENT_H

#include <QDialog>
#include<QtNetwork>
#include<QtWidgets>

class tcpClient : public QDialog
{
    Q_OBJECT

public:
    tcpClient(QWidget *parent = nullptr);
    ~tcpClient();

public slots:
    void start();
    void startTransfer();
    void updateclientProgress(qint64 numBytes);
    void openFile();

private:
    QProgressBar        *clientProgressBar;
    QLabel              *clientStatusLabel;
    QPushButton         *startButton;
    QPushButton         *quitButton;
    QPushButton         *openButton;
    QDialogButtonBox    *buttonBox;
    QTcpSocket          TcpClient;

    qint64      totalBytes;
    qint64      bytesWritten;
    qint64      bytesToWrite;
    qint64      loadSize;
    QString     fileName;
    QFile       *localFile;
    QByteArray  outBlock;
};
#endif // NETWORK_H
