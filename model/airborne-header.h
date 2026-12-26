#ifndef AIRBORNE_HEADER_H
#define AIRBORNE_HEADER_H

#include "ns3/header.h"
#include "ns3/nstime.h"

namespace ns3
{

class AirborneHeader : public Header
{
public:

    AirborneHeader();

    // Identifikator izvornog aviona
    void SetSourceId(uint32_t sourceId);
    uint32_t GetSourceId() const;

    // Redni broj paketa
    void SetSeq(uint32_t seq);
    uint32_t GetSeq() const;

    // Vremenska oznaka
    void SetTs(Time ts);
    Time GetTs() const;

    // Registracija klase
    static TypeId GetTypeId();
    TypeId GetInstanceTypeId() const override;

    // Metode naslijedjene iz klase Header
    void Print(std::ostream& os) const override;
    uint32_t GetSerializedSize() const override;
    void Serialize(Buffer::Iterator start) const override;
    uint32_t Deserialize(Buffer::Iterator start) override;

private:

    uint32_t m_sourceId;
    uint32_t m_seq;
    uint64_t m_ts;
};

}

#endif /* AIRBORNE_HEADER_H */
