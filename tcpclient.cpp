#include "tcpClient.h"

tcpClient::tcpClient(QWidget *parent)
    : QDialog(parent)
{
    loadSize = 1024*4;
    totalBytes = 0;
    bytesToWrite = 0;
    bytesWritten = 0;
    clientProgressBar = new QProgressBar;
    clientStatusLabel = new QLabel(tr("客戶端就緒"));
    startButton = new QPushButton(tr("開始"));
    quitButton = new QPushButton(tr("退出"));
    openButton = new QPushButton(tr("開檔"));
    startButton->setEnabled(false);
    buttonBox = new QDialogButtonBox;
    buttonBox->addButton(startButton, QDialogButtonBox::ActionRole);
    buttonBox->addButton(openButton, QDialogButtonBox::ActionRole);
    buttonBox->addButton(quitButton, QDialogButtonBox::RejectRole);

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(clientProgressBar);
    mainLayout->addWidget(clientStatusLabel);
    mainLayout->addStretch(1);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(buttonBox);
    setLayout (mainLayout);
    setWindowTitle(tr("檔案傳送"));
    connect(openButton, SIGNAL(clicked()), this, SLOT(openFile()));
    connect(startButton, SIGNAL(clicked()), this, SLOT(start()));
    connect(&TcpClient, SIGNAL(connected()), this, SLOT(startTransfer()));
    connect(&TcpClient, SIGNAL(bytesWritten(qint64)), this, SLOT(updateClientProgress(qint64)));
    connect(quitButton, SIGNAL(clicked()), this, SLOT(close()));
}

tcpClient::~tcpClient() {}
void tcpClient::start(){
    startButton->setEnabled(false);
    bytesWritten = 0;
    clientStatusLabel->setText(tr("連線中....."));
    TcpClient.connectToHost(QHostAddress::LocalHost, 16689);

}

void tcpClient::startTransfer(){
    localFile = new QFile(fileName);
    if(!localFile->open(QFile::ReadOnly))
    {
        QMessageBox::warning(this, tr("應用程式"),tr("無法讀取 %1:\n%2.").arg(fileName).arg(localFile->errorString()));
        return;
    }

    totalBytes = localFile->size();
    QDataStream sendOut(&outBlock, QIODevice::WriteOnly);
    sendOut.setVersion(QDataStream::Qt_4_6);
    QString currentFile = fileName.right(fileName.size()-fileName.lastIndexOf("/")-1);

    sendOut <<qint64(0)<<qint64(0)<<currentFile;
    totalBytes += outBlock.size();

    sendOut.device()->seek(0);
    sendOut<<totalBytes<<qint64((outBlock.size()-sizeof(qint64)*2));
    bytesToWrite = totalBytes - TcpClient.write(outBlock);
    clientStatusLabel->setText(tr("已連接"));
    qDebug() <<currentFile<<totalBytes;
    outBlock.resize(0);

}
void tcpClient::updateclientProgress(qint64 numBytes){
    bytesWritten += (int) numBytes;
    if(bytesToWrite > 0)
    {
        outBlock = localFile->read(qMin(bytesToWrite, loadSize));
        bytesToWrite -= (int) TcpClient.write(outBlock);
        outBlock.resize(0);
    }else
    {
        localFile->close();
    }

    clientProgressBar->setMaximum(totalBytes);
    clientProgressBar->setValue(bytesWritten);
    clientStatusLabel->setText(tr("已傳送 %1 Bytes").arg(bytesWritten));

}
void tcpClient::openFile(){
    fileName = QFileDialog::getOpenFileName(this);
    if(!fileName.isEmpty()) startButton->setEnabled(true);
}
