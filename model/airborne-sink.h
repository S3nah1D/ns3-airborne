#ifndef AIRBORNE_SINK_H
#define AIRBORNE_SINK_H

#include "ns3/application.h"
#include "ns3/socket.h"
#include "ns3/packet.h"
#include "ns3/nstime.h"
#include "ns3/traced-callback.h"

#include <map>
#include <set>

namespace ns3
{

/**
 * \ingroup airborne
 * Prijemna aplikacija za UDP saobracaj
 * u Airborne Wireless mrezi.
 */
class AirborneSink : public Application
{
public:

    static TypeId GetTypeId();

    AirborneSink();
    ~AirborneSink() override;

    // Ukupna statistika prijema
    uint64_t GetReceivedPackets() const;
    uint64_t GetTotalRxBytes() const;
    uint64_t GetTotalPayloadBytes() const;
    uint64_t GetDuplicatePackets() const;
    uint64_t GetInvalidPackets() const;

    // Statistika kasnjenja
    Time GetTotalDelay() const;
    Time GetAverageDelay() const;

    // Statistika pojedinacnog aviona
    uint64_t GetReceivedPackets(uint32_t sourceId) const;
    Time GetAverageDelay(uint32_t sourceId) const;

protected:

    void DoDispose() override;

private:

    void StartApplication() override;
    void StopApplication() override;

    // Obrada primljenih paketa
    void HandleRead(Ptr<Socket> socket);

    // Statistika pojedinacnog izvora
    struct SourceStatistics
    {
        uint64_t receivedPackets = 0;
        uint64_t receivedBytes = 0;

        Time totalDelay = Seconds(0);

        std::set<uint32_t> receivedSequences;
    };

    // Konfiguracijski parametri
    uint16_t m_port;

    // UDP socket
    Ptr<Socket> m_socket;

    // Ukupna statistika
    uint64_t m_receivedPackets;
    uint64_t m_totalRxBytes;
    uint64_t m_totalPayloadBytes;
    uint64_t m_duplicatePackets;
    uint64_t m_invalidPackets;

    Time m_totalDelay;

    // Statistika za svaki izvorni avion
    std::map<uint32_t, SourceStatistics> m_sourceStats;

    // Trace izvori
    TracedCallback<Ptr<const Packet>> m_rxTrace;
    TracedCallback<Time> m_delayTrace;
};

}

#endif /* AIRBORNE_SINK_H */
