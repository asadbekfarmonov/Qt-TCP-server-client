#ifndef COMMON_H
#define COMMON_H

#include <QtCore>

struct MyPacket {
    QString userName;
    quint64 clientId;
    QDateTime serverTime;
    quint32 connectedClients;

    friend QDataStream& operator<<(QDataStream& out, const MyPacket& p) {
        return out << p.userName << p.clientId << p.serverTime << p.connectedClients;
    }
    friend QDataStream& operator>>(QDataStream& in, MyPacket& p) {
        return in >> p.userName >> p.clientId >> p.serverTime >> p.connectedClients;
    }
};

inline QByteArray packFrame(const MyPacket& pkt) {
    QByteArray payload;
    {
        QDataStream out(&payload, QIODevice::WriteOnly);
        out.setVersion(QDataStream::Qt_6_5);
        out << pkt;
    }
    QByteArray frame;
    {
        QDataStream out(&frame, QIODevice::WriteOnly);
        out.setVersion(QDataStream::Qt_6_5);
        out << quint32(payload.size());
        frame.append(payload);
    }
    return frame;
}

#endif // COMMON_H
