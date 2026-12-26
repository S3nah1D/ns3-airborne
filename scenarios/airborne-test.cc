#include "ns3/core-module.h"
#include "ns3/airborne-module.h"

#include <iostream>

using namespace ns3;

int
main(int argc, char* argv[])
{
    CommandLine cmd;
    cmd.Parse(argc, argv);

    // Kreiranje konfiguracijskog objekta Airborne mreze
    Ptr<Airborne> airborne = CreateObject<Airborne>();

    std::cout << "===== AIRBORNE WIRELESS NETWORK ====="
              << std::endl;

    std::cout << "A2A domet: "
              << airborne->GetA2ARange() / 1000.0
              << " km" << std::endl;

    std::cout << "A2G domet: "
              << airborne->GetA2GRange() / 1000.0
              << " km" << std::endl;

    std::cout << "Maksimalni broj veza: "
              << airborne->GetMaxLinks()
              << std::endl;

    std::cout << "Kapacitet linka: "
              << airborne->GetLinkDataRate().GetBitRate() / 1e9
              << " Gbps" << std::endl;

    std::cout << "Talasna duzina: "
              << airborne->GetWavelength()
              << " nm" << std::endl;

    std::cout << "Interval azuriranja: "
              << airborne->GetUpdateInterval().GetSeconds()
              << " s" << std::endl;

    std::cout << "BER: "
              << airborne->GetBitErrorRate()
              << std::endl;

    // Provjera promjene atributa
    airborne->SetAttribute("A2ARange", DoubleValue(250000.0));

    std::cout << "\n===== PROMJENA ATRIBUTA ====="
              << std::endl;

    std::cout << "Novi A2A domet: "
              << airborne->GetA2ARange() / 1000.0
              << " km" << std::endl;

    Simulator::Destroy();

    return 0;
}
