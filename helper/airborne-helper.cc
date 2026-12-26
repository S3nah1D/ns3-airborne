#include "airborne-helper.h"

namespace ns3
{

AirborneHelper::AirborneHelper()
{
    // Definisanje tipa objekta koji ce se kreirati
    m_factory.SetTypeId(Airborne::GetTypeId());
}

void
AirborneHelper::SetAttribute(std::string name,
                             const AttributeValue& value)
{
    // Postavljanje atributa buduceg objekta
    m_factory.Set(name, value);
}

Ptr<Airborne>
AirborneHelper::Create() const
{
    // Kreiranje objekta sa definisanim atributima
    return m_factory.Create<Airborne>();
}

}
