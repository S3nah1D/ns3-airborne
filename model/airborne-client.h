#ifndef AIRBORNE_CLIENT_H
#define AIRBORNE_CLIENT_H

#include "ns3/application.h"
#include "ns3/address.h"
#include "ns3/data-rate.h"
#include "ns3/event-id.h"
#include "ns3/socket.h"
#include "ns3/packet.h"
#include "ns3/traced-callback.h"

namespace ns3
{

/**
 * \ingroup airborne
 * Aplikacija za generisanje UDP saobracaja
 * u Airborne Wireless mrezi.
 */
class AirborneClient : public Application
{
public:

    static TypeId GetTypeId();

    AirborneClient();
    ~AirborneClient() override;

    // Dohvatanje statistike
    uint32_t GetGeneratedPackets() const;
    uint32_t GetSentPackets() const;
    uint64_t GetTotalTxBytes() const;

    // Dohvatanje intervala generisanja paketa
    Time GetPacketInterval() const;

protected:

    void DoDispose() override;

private:

    // Metode naslijedjene iz klase Application
    void StartApplication() override;
    void StopApplication() override;

    // Generisanje i slanje paketa
    void SendPacket();

    // Zakazivanje sljedeceg paketa
    void ScheduleNextTx();

    // Konfiguracijski parametri
    Address m_peerAddress;
    uint16_t m_peerPort;
    uint32_t m_packetSize;
    DataRate m_dataRate;
    uint32_t m_maxPackets;

    // UDP socket
    Ptr<Socket> m_socket;

    // Dogadjaj slanja sljedeceg paketa
    EventId m_sendEvent;

    // Stanje aplikacije
    bool m_running;

    // Statistika
    uint32_t m_generated;
    uint32_t m_sent;
    uint32_t m_seq;
    uint64_t m_totalTxBytes;

    // Trace izvor za uspjesno poslane pakete
    TracedCallback<Ptr<const Packet>> m_txTrace;
};

}

#endif /* AIRBORNE_CLIENT_H */
