#ifndef AIRBORNE_HELPER_H
#define AIRBORNE_HELPER_H

#include "ns3/airborne.h"
#include "ns3/object-factory.h"
#include "ns3/attribute.h"

#include <string>

namespace ns3
{

/**
 * \ingroup airborne
 * Pomocna klasa za konfiguraciju i kreiranje
 * objekta Airborne Wireless mreze.
 */
class AirborneHelper
{
public:

    AirborneHelper();

    // Postavljanje konfiguracijskih atributa
    void SetAttribute(std::string name,
                      const AttributeValue& value);

    // Kreiranje konfiguracijskog objekta mreze
    Ptr<Airborne> Create() const;

private:

    // Fabrika objekata klase Airborne
    ObjectFactory m_factory;
};

}

#endif /* AIRBORNE_HELPER_H */
