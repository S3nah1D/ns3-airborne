#include "airborne.h"

#include "ns3/log.h"
#include "ns3/double.h"
#include "ns3/uinteger.h"

namespace ns3
{

NS_LOG_COMPONENT_DEFINE("Airborne");

NS_OBJECT_ENSURE_REGISTERED(Airborne);

TypeId
Airborne::GetTypeId()
{
    static TypeId tid = TypeId("ns3::Airborne")
        .SetParent<Object>()
        .SetGroupName("Airborne")
        .AddConstructor<Airborne>()

        .AddAttribute("A2ARange",
                      "Maksimalni domet izmedju aviona u metrima.",
                      DoubleValue(200000.0),
                      MakeDoubleAccessor(&Airborne::m_a2aRange),
                      MakeDoubleChecker<double>(0.0))

        .AddAttribute("A2GRange",
                      "Maksimalni domet izmedju aviona i zemaljske stanice.",
                      DoubleValue(100000.0),
                      MakeDoubleAccessor(&Airborne::m_a2gRange),
                      MakeDoubleChecker<double>(0.0))

        .AddAttribute("MaxLinks",
                      "Maksimalni broj aktivnih veza po avionu.",
                      UintegerValue(3),
                      MakeUintegerAccessor(&Airborne::m_maxLinks),
                      MakeUintegerChecker<uint32_t>(1))

        .AddAttribute("LinkDataRate",
                      "Kapacitet FSO komunikacijskog linka.",
                      DataRateValue(DataRate("10Gbps")),
                      MakeDataRateAccessor(&Airborne::m_linkDataRate),
                      MakeDataRateChecker())

        .AddAttribute("Wavelength",
                      "Talasna duzina optickog signala u nanometrima.",
                      DoubleValue(1550.0),
                      MakeDoubleAccessor(&Airborne::m_wavelength),
                      MakeDoubleChecker<double>(0.0))

        .AddAttribute("UpdateInterval",
                      "Interval azuriranja mrezne topologije.",
                      TimeValue(Seconds(1.0)),
                      MakeTimeAccessor(&Airborne::m_updateInterval),
                      MakeTimeChecker(NanoSeconds(1)))

        .AddAttribute("BitErrorRate",
                      "Vjerovatnoca greske po bitu.",
                      DoubleValue(1e-6),
                      MakeDoubleAccessor(&Airborne::m_bitErrorRate),
                      MakeDoubleChecker<double>(0.0, 1.0));

    return tid;
}

Airborne::Airborne()
{
    NS_LOG_FUNCTION(this);
}

Airborne::~Airborne()
{
    NS_LOG_FUNCTION(this);
}

double
Airborne::GetA2ARange() const
{
    return m_a2aRange;
}

double
Airborne::GetA2GRange() const
{
    return m_a2gRange;
}

uint32_t
Airborne::GetMaxLinks() const
{
    return m_maxLinks;
}

DataRate
Airborne::GetLinkDataRate() const
{
    return m_linkDataRate;
}

double
Airborne::GetWavelength() const
{
    return m_wavelength;
}

Time
Airborne::GetUpdateInterval() const
{
    return m_updateInterval;
}

double
Airborne::GetBitErrorRate() const
{
    return m_bitErrorRate;
}

}
