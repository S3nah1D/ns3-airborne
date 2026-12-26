#include "airborne-sink.h"
#include "airborne-header.h"

#include "ns3/log.h"
#include "ns3/simulator.h"
#include "ns3/uinteger.h"
#include "ns3/udp-socket-factory.h"
#include "ns3/inet-socket-address.h"
#include "ns3/ipv4-address.h"
#include "ns3/abort.h"

namespace ns3
{

NS_LOG_COMPONENT_DEFINE("AirborneSink");

NS_OBJECT_ENSURE_REGISTERED(AirborneSink);


// =====================================================
// Registracija klase i konfiguracijskih atributa
// =====================================================

TypeId
AirborneSink::GetTypeId()
{
    static TypeId tid = TypeId("ns3::AirborneSink")
        .SetParent<Application>()
        .SetGroupName("Airborne")
        .AddConstructor<AirborneSink>()

        .AddAttribute(
            "Port",
            "UDP port prijemne aplikacije.",
            UintegerValue(9000),
            MakeUintegerAccessor(&AirborneSink::m_port),
            MakeUintegerChecker<uint16_t>(1))

        .AddTraceSource(
            "Rx",
            "Ispravni i jedinstveni primljeni paketi.",
            MakeTraceSourceAccessor(&AirborneSink::m_rxTrace),
            "ns3::Packet::TracedCallback")

        .AddTraceSource(
            "Delay",
            "Kasnjenje pojedinacnog primljenog paketa.",
            MakeTraceSourceAccessor(&AirborneSink::m_delayTrace),
            "ns3::Time::TracedCallback");

    return tid;
}


// =====================================================
// Konstruktor i destruktor
// =====================================================

AirborneSink::AirborneSink()
    : m_socket(nullptr),
      m_receivedPackets(0),
      m_totalRxBytes(0),
      m_totalPayloadBytes(0),
      m_duplicatePackets(0),
      m_invalidPackets(0),
      m_totalDelay(Seconds(0))
{
    NS_LOG_FUNCTION(this);
}

AirborneSink::~AirborneSink()
{
    NS_LOG_FUNCTION(this);
}


// =====================================================
// Oslobadjanje resursa
// =====================================================

void
AirborneSink::DoDispose()
{
    NS_LOG_FUNCTION(this);

    StopApplication();

    m_socket = nullptr;

    Application::DoDispose();
}


// =====================================================
// Pokretanje prijemne aplikacije
// =====================================================

void
AirborneSink::StartApplication()
{
    NS_LOG_FUNCTION(this);

    if (m_socket == nullptr)
    {
        m_socket = Socket::CreateSocket(
            GetNode(),
            UdpSocketFactory::GetTypeId());

        InetSocketAddress localAddress(
            Ipv4Address::GetAny(),
            m_port);

        int result = m_socket->Bind(localAddress);

        NS_ABORT_MSG_IF(
            result < 0,
            "Neuspjesno povezivanje prijemnog UDP socketa");
    }

    // Registracija funkcije za obradu primljenih paketa
    m_socket->SetRecvCallback(
        MakeCallback(&AirborneSink::HandleRead, this));
}


// =====================================================
// Zaustavljanje prijemne aplikacije
// =====================================================

void
AirborneSink::StopApplication()
{
    NS_LOG_FUNCTION(this);

    if (m_socket != nullptr)
    {
        m_socket->SetRecvCallback(
            MakeNullCallback<void, Ptr<Socket>>());

        m_socket->Close();

        m_socket = nullptr;
    }
}


// =====================================================
// Obrada primljenih paketa
// =====================================================

void
AirborneSink::HandleRead(Ptr<Socket> socket)
{
    NS_LOG_FUNCTION(this << socket);

    Ptr<Packet> packet;
    Address from;

    while ((packet = socket->RecvFrom(from)))
    {
        AirborneHeader header;

        uint32_t packetSize = packet->GetSize();

        // Provjera minimalne velicine paketa
        if (packetSize < header.GetSerializedSize())
        {
            m_invalidPackets++;

            NS_LOG_WARN("Primljen paket neispravne velicine");

            continue;
        }

        // Kopija kompletnog paketa za Rx trace
        Ptr<Packet> originalPacket = packet->Copy();

        // Uklanjanje aplikacijskog zaglavlja
        packet->RemoveHeader(header);

        // Dohvatanje podataka iz zaglavlja
        uint32_t sourceId = header.GetSourceId();
        uint32_t sequence = header.GetSeq();

        Time timestamp = header.GetTs();

        // Provjera vremenske oznake
        if (timestamp < Seconds(0) ||
            timestamp > Simulator::Now())
        {
            m_invalidPackets++;

            NS_LOG_WARN("Neispravna vremenska oznaka");

            continue;
        }

        // Statistika izvornog aviona
        SourceStatistics& stats = m_sourceStats[sourceId];

        // Provjera duplikata
        bool isNewPacket =
            stats.receivedSequences.insert(sequence).second;

        if (!isNewPacket)
        {
            m_duplicatePackets++;

            NS_LOG_WARN("Primljen duplikat paketa");

            continue;
        }

        // Racunanje kasnjenja paketa
        Time delay = Simulator::Now() - timestamp;

        // Azuriranje ukupne statistike
        m_receivedPackets++;

        m_totalRxBytes += packetSize;

        m_totalPayloadBytes += packet->GetSize();

        m_totalDelay += delay;

        // Azuriranje statistike pojedinacnog aviona
        stats.receivedPackets++;

        stats.receivedBytes += packetSize;

        stats.totalDelay += delay;

        // Aktiviranje trace izvora
        m_rxTrace(originalPacket);

        m_delayTrace(delay);

        NS_LOG_INFO(
            "Primljen paket: SourceId=" << sourceId
            << ", Seq=" << sequence
            << ", Delay=" << delay.GetMilliSeconds()
            << " ms");
    }
}


// =====================================================
// Dohvatanje ukupne statistike
// =====================================================

uint64_t
AirborneSink::GetReceivedPackets() const
{
    return m_receivedPackets;
}

uint64_t
AirborneSink::GetTotalRxBytes() const
{
    return m_totalRxBytes;
}

uint64_t
AirborneSink::GetTotalPayloadBytes() const
{
    return m_totalPayloadBytes;
}

uint64_t
AirborneSink::GetDuplicatePackets() const
{
    return m_duplicatePackets;
}

uint64_t
AirborneSink::GetInvalidPackets() const
{
    return m_invalidPackets;
}


// =====================================================
// Dohvatanje statistike kasnjenja
// =====================================================

Time
AirborneSink::GetTotalDelay() const
{
    return m_totalDelay;
}

Time
AirborneSink::GetAverageDelay() const
{
    if (m_receivedPackets == 0)
    {
        return Seconds(0);
    }

    return Seconds(
        m_totalDelay.GetSeconds() /
        static_cast<double>(m_receivedPackets));
}


// =====================================================
// Statistika pojedinacnog aviona
// =====================================================

uint64_t
AirborneSink::GetReceivedPackets(uint32_t sourceId) const
{
    auto it = m_sourceStats.find(sourceId);

    if (it == m_sourceStats.end())
    {
        return 0;
    }

    return it->second.receivedPackets;
}

Time
AirborneSink::GetAverageDelay(uint32_t sourceId) const
{
    auto it = m_sourceStats.find(sourceId);

    if (it == m_sourceStats.end() ||
        it->second.receivedPackets == 0)
    {
        return Seconds(0);
    }

    return Seconds(
        it->second.totalDelay.GetSeconds() /
        static_cast<double>(it->second.receivedPackets));
}

}
