#include "airborne-client.h"
#include "airborne-header.h"

#include "ns3/log.h"
#include "ns3/simulator.h"
#include "ns3/uinteger.h"
#include "ns3/udp-socket-factory.h"
#include "ns3/inet-socket-address.h"
#include "ns3/ipv4-address.h"
#include "ns3/node.h"
#include "ns3/abort.h"

namespace ns3
{

NS_LOG_COMPONENT_DEFINE("AirborneClient");

NS_OBJECT_ENSURE_REGISTERED(AirborneClient);


// =====================================================
// Registracija klase i konfiguracijskih atributa
// =====================================================

TypeId
AirborneClient::GetTypeId()
{
    static TypeId tid = TypeId("ns3::AirborneClient")
        .SetParent<Application>()
        .SetGroupName("Airborne")
        .AddConstructor<AirborneClient>()

        .AddAttribute(
            "RemoteAddress",
            "IP adresa odredisne zemaljske stanice.",
            AddressValue(),
            MakeAddressAccessor(&AirborneClient::m_peerAddress),
            MakeAddressChecker())

        .AddAttribute(
            "RemotePort",
            "UDP port odredisne aplikacije.",
            UintegerValue(9000),
            MakeUintegerAccessor(&AirborneClient::m_peerPort),
            MakeUintegerChecker<uint16_t>(1))

        .AddAttribute(
            "PacketSize",
            "Velicina UDP korisnog sadrzaja sa AirborneHeader.",
            UintegerValue(512),
            MakeUintegerAccessor(&AirborneClient::m_packetSize),
            MakeUintegerChecker<uint32_t>(16, 1472))

        .AddAttribute(
            "DataRate",
            "Intenzitet generisanog saobracaja.",
            DataRateValue(DataRate("1Mbps")),
            MakeDataRateAccessor(&AirborneClient::m_dataRate),
            MakeDataRateChecker())

        .AddAttribute(
            "MaxPackets",
            "Maksimalni broj generisanih paketa. Nula oznacava bez ogranicenja.",
            UintegerValue(0),
            MakeUintegerAccessor(&AirborneClient::m_maxPackets),
            MakeUintegerChecker<uint32_t>())

        .AddTraceSource(
            "Tx",
            "Uspjesno poslani paketi.",
            MakeTraceSourceAccessor(&AirborneClient::m_txTrace),
            "ns3::Packet::TracedCallback");

    return tid;
}


// =====================================================
// Konstruktor i destruktor
// =====================================================

AirborneClient::AirborneClient()
    : m_socket(nullptr),
      m_running(false),
      m_generated(0),
      m_sent(0),
      m_seq(0),
      m_totalTxBytes(0)
{
    NS_LOG_FUNCTION(this);
}

AirborneClient::~AirborneClient()
{
    NS_LOG_FUNCTION(this);
}


// =====================================================
// Oslobadjanje resursa
// =====================================================

void
AirborneClient::DoDispose()
{
    NS_LOG_FUNCTION(this);

    StopApplication();

    m_socket = nullptr;

    Application::DoDispose();
}


// =====================================================
// Pokretanje aplikacije
// =====================================================

void
AirborneClient::StartApplication()
{
    NS_LOG_FUNCTION(this);

    NS_ABORT_MSG_IF(
        !Ipv4Address::IsMatchingType(m_peerAddress),
        "RemoteAddress mora biti IPv4 adresa");

    NS_ABORT_MSG_IF(
        m_dataRate.GetBitRate() == 0,
        "DataRate mora biti veci od nule");

    if (m_socket == nullptr)
    {
        m_socket = Socket::CreateSocket(
            GetNode(),
            UdpSocketFactory::GetTypeId());

        int bindResult = m_socket->Bind();

        NS_ABORT_MSG_IF(
            bindResult < 0,
            "Neuspjesno povezivanje lokalnog UDP socketa");

        InetSocketAddress remoteAddress(
            Ipv4Address::ConvertFrom(m_peerAddress),
            m_peerPort);

        int connectResult = m_socket->Connect(remoteAddress);

        NS_ABORT_MSG_IF(
            connectResult < 0,
            "Neuspjesna konfiguracija odredisnog UDP socketa");
    }

    m_running = true;

    if (m_maxPackets == 0 || m_generated < m_maxPackets)
    {
        SendPacket();
    }
}


// =====================================================
// Zaustavljanje aplikacije
// =====================================================

void
AirborneClient::StopApplication()
{
    NS_LOG_FUNCTION(this);

    m_running = false;

    Simulator::Cancel(m_sendEvent);

    if (m_socket != nullptr)
    {
        m_socket->Close();
        m_socket = nullptr;
    }
}


// =====================================================
// Generisanje i slanje paketa
// =====================================================

void
AirborneClient::SendPacket()
{
    NS_LOG_FUNCTION(this);

    if (!m_running)
    {
        return;
    }

    if (m_maxPackets != 0 &&
        m_generated >= m_maxPackets)
    {
        return;
    }

    // Kreiranje aplikacijskog zaglavlja
    AirborneHeader header;

    header.SetSourceId(GetNode()->GetId());
    header.SetSeq(m_seq);
    header.SetTs(Simulator::Now());

    // Velicina korisnih podataka
    uint32_t payloadSize =
        m_packetSize - header.GetSerializedSize();

    // Kreiranje paketa
    Ptr<Packet> packet = Create<Packet>(payloadSize);

    // Dodavanje zaglavlja
    packet->AddHeader(header);

    // Evidencija generisanih paketa
    m_generated++;
    m_seq++;

    // Slanje preko UDP socketa
    int result = m_socket->Send(packet);

    // Evidencija uspjesno poslanih paketa
    if (result == static_cast<int>(m_packetSize))
    {
        m_sent++;
        m_totalTxBytes += result;

        m_txTrace(packet);
    }
    else
    {
        NS_LOG_WARN("UDP socket nije prihvatio paket");
    }

    // Zakazivanje sljedeceg paketa
    ScheduleNextTx();
}


// =====================================================
// Zakazivanje sljedeceg paketa
// =====================================================

void
AirborneClient::ScheduleNextTx()
{
    NS_LOG_FUNCTION(this);

    if (!m_running)
    {
        return;
    }

    if (m_maxPackets != 0 &&
        m_generated >= m_maxPackets)
    {
        return;
    }

    Time interval = GetPacketInterval();

    NS_ABORT_MSG_IF(
        interval.IsZero(),
        "Interval generisanja paketa mora biti pozitivan");

    m_sendEvent = Simulator::Schedule(
        interval,
        &AirborneClient::SendPacket,
        this);
}


// =====================================================
// Racunanje intervala generisanja paketa
// =====================================================

Time
AirborneClient::GetPacketInterval() const
{
    return m_dataRate.CalculateBytesTxTime(m_packetSize);
}


// =====================================================
// Dohvatanje statistike
// =====================================================

uint32_t
AirborneClient::GetGeneratedPackets() const
{
    return m_generated;
}

uint32_t
AirborneClient::GetSentPackets() const
{
    return m_sent;
}

uint64_t
AirborneClient::GetTotalTxBytes() const
{
    return m_totalTxBytes;
}

}
