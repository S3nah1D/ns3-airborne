#ifndef AIRBORNE_H
#define AIRBORNE_H

#include "ns3/object.h"
#include "ns3/nstime.h"
#include "ns3/data-rate.h"

namespace ns3
{

/**
 * \defgroup airborne Airborne Wireless Networks
 */

/**
 * \ingroup airborne
 * Klasa za konfiguraciju parametara Airborne Wireless mreze.
 */
class Airborne : public Object
{
public:

    static TypeId GetTypeId();

    Airborne();
    ~Airborne() override;

    // Metode za pristup parametrima mreze
    double GetA2ARange() const;
    double GetA2GRange() const;
    uint32_t GetMaxLinks() const;
    DataRate GetLinkDataRate() const;
    double GetWavelength() const;
    Time GetUpdateInterval() const;
    double GetBitErrorRate() const;

private:

    double m_a2aRange;       // Maksimalni A2A domet [m]
    double m_a2gRange;       // Maksimalni A2G domet [m]
    uint32_t m_maxLinks;     // Maksimalni broj veza po avionu
    DataRate m_linkDataRate; // Kapacitet linka
    double m_wavelength;    // Talasna duzina [nm]
    Time m_updateInterval;  // Interval azuriranja topologije
    double m_bitErrorRate;   // Vjerovatnoca greske po bitu
};

}

#endif /* AIRBORNE_H */
