#ifndef PROFILERSERVER_H
#define PROFILERSERVER_H
#include <winsock2.h>
#include <QObject>
#include <string>

class ProfilerServer : public QObject {
    Q_OBJECT
public:
    explicit ProfilerServer(QObject *parent = nullptr);
    void start(int port);
signals:
    void jsonDataReceived(const QString &json);
private:
    void handleClient(SOCKET clientSocket);
};

#endif // PROFILERSERVER_H




