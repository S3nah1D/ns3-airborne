#include "ns3/core-module.h"
#include "ns3/airborne-module.h"

#include <iostream>

using namespace ns3;

int
main(int argc, char* argv[])
{
    CommandLine cmd;
    cmd.Parse(argc, argv);

    // Kreiranje pomocnog objekta
    AirborneHelper helper;

    // Konfiguracija parametara mreze
    helper.SetAttribute("A2ARange", DoubleValue(250000.0));
    helper.SetAttribute("A2GRange", DoubleValue(150000.0));
    helper.SetAttribute("MaxLinks", UintegerValue(4));

    helper.SetAttribute("LinkDataRate",
                        DataRateValue(DataRate("5Gbps")));

    helper.SetAttribute("Wavelength", DoubleValue(1550.0));

    helper.SetAttribute("UpdateInterval",
                        TimeValue(Seconds(0.5)));

    helper.SetAttribute("BitErrorRate", DoubleValue(1e-7));

    // Kreiranje konfiguracijskog objekta
    Ptr<Airborne> airborne = helper.Create();

    // Ispis konfiguracijskih parametara
    std::cout << "===== AIRBORNE HELPER TEST ====="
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

    Simulator::Destroy();

    return 0;
}
