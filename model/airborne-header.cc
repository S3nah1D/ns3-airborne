#include "airborne-header.h"

#include "ns3/log.h"
#include "ns3/simulator.h"

namespace ns3
{

NS_LOG_COMPONENT_DEFINE("AirborneHeader");

NS_OBJECT_ENSURE_REGISTERED(AirborneHeader);


// =====================================================
// Registracija klase
// =====================================================

TypeId
AirborneHeader::GetTypeId()
{
    static TypeId tid = TypeId("ns3::AirborneHeader")
        .SetParent<Header>()
        .SetGroupName("Airborne")
        .AddConstructor<AirborneHeader>();

    return tid;
}

TypeId
AirborneHeader::GetInstanceTypeId() const
{
    return GetTypeId();
}


// =====================================================
// Konstruktor
// =====================================================

AirborneHeader::AirborneHeader()
    : m_sourceId(0),
      m_seq(0),
      m_ts(Simulator::Now().GetNanoSeconds())
{
}


// =====================================================
// Identifikator izvornog aviona
// =====================================================

void
AirborneHeader::SetSourceId(uint32_t sourceId)
{
    m_sourceId = sourceId;
}

uint32_t
AirborneHeader::GetSourceId() const
{
    return m_sourceId;
}


// =====================================================
// Redni broj paketa
// =====================================================

void
AirborneHeader::SetSeq(uint32_t seq)
{
    m_seq = seq;
}

uint32_t
AirborneHeader::GetSeq() const
{
    return m_seq;
}


// =====================================================
// Vremenska oznaka
// =====================================================

void
AirborneHeader::SetTs(Time ts)
{
    m_ts = ts.GetNanoSeconds();
}

Time
AirborneHeader::GetTs() const
{
    return NanoSeconds(m_ts);
}


// =====================================================
// Ispis sadrzaja zaglavlja
// =====================================================

void
AirborneHeader::Print(std::ostream& os) const
{
    os << "SourceId=" << m_sourceId
       << ", Seq=" << m_seq
       << ", Timestamp=" << GetTs().GetSeconds()
       << " s";
}


// =====================================================
// Velicina zaglavlja
// =====================================================

uint32_t
AirborneHeader::GetSerializedSize() const
{
    return 16;
}


// =====================================================
// Serijalizacija zaglavlja
// =====================================================

void
AirborneHeader::Serialize(Buffer::Iterator start) const
{
    start.WriteHtonU32(m_sourceId);
    start.WriteHtonU32(m_seq);
    start.WriteHtonU64(m_ts);
}


// =====================================================
// Deserijalizacija zaglavlja
// =====================================================

uint32_t
AirborneHeader::Deserialize(Buffer::Iterator start)
{
    m_sourceId = start.ReadNtohU32();
    m_seq = start.ReadNtohU32();
    m_ts = start.ReadNtohU64();

    return GetSerializedSize();
}

}
