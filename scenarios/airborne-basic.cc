#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/mobility-module.h"
#include "ns3/applications-module.h"
#include "ns3/airborne-module.h"

#include <iostream>
#include <iomanip>

using namespace ns3;

NS_LOG_COMPONENT_DEFINE("AirborneBasic");

int
main(int argc, char* argv[])
{
    // =================================================
    // 1. Konfiguracija simulacije
    // =================================================

    double simulationTime = 10.0;
    uint32_t packetSize = 512;
    double trafficRate = 1e6;

    const double c = 3e8;

    CommandLine cmd;
    cmd.Parse(argc, argv);

    // Kreiranje konfiguracijskog objekta mreze
    AirborneHelper helper;
    Ptr<Airborne> airborne = helper.Create();


    // =================================================
    // 2. Kreiranje mreznih cvorova
    // =================================================

    NodeContainer nodes;
    nodes.Create(4);

    NodeContainer nodes01(nodes.Get(0), nodes.Get(1));
    NodeContainer nodes12(nodes.Get(1), nodes.Get(2));
    NodeContainer nodes23(nodes.Get(2), nodes.Get(3));


    // =================================================
    // 3. Definisanje polozaja aviona i Gateway-a
    // =================================================

    MobilityHelper mobility;

    Ptr<ListPositionAllocator> positions =
        CreateObject<ListPositionAllocator>();

    // Avion 1
    positions->Add(Vector(0.0, 0.0, 10000.0));

    // Avion 2
    positions->Add(Vector(150000.0, 0.0, 10000.0));

    // Avion 3
    positions->Add(Vector(300000.0, 0.0, 10000.0));

    // Gateway
    positions->Add(Vector(380000.0, 0.0, 0.0));

    mobility.SetPositionAllocator(positions);

    mobility.SetMobilityModel(
        "ns3::ConstantPositionMobilityModel");

    mobility.Install(nodes);


    // =================================================
    // 4. Dohvatanje objekata mobilnosti
    // =================================================

    Ptr<MobilityModel> mobility0 =
        nodes.Get(0)->GetObject<MobilityModel>();

    Ptr<MobilityModel> mobility1 =
        nodes.Get(1)->GetObject<MobilityModel>();

    Ptr<MobilityModel> mobility2 =
        nodes.Get(2)->GetObject<MobilityModel>();

    Ptr<MobilityModel> mobility3 =
        nodes.Get(3)->GetObject<MobilityModel>();


    // =================================================
    // 5. Racunanje udaljenosti izmedju cvorova
    // =================================================

    double d01 = mobility0->GetDistanceFrom(mobility1);
    double d12 = mobility1->GetDistanceFrom(mobility2);
    double d23 = mobility2->GetDistanceFrom(mobility3);


    // =================================================
    // 6. Provjera dostupnosti komunikacijskih veza
    // =================================================

    bool link01 = d01 <= airborne->GetA2ARange();
    bool link12 = d12 <= airborne->GetA2ARange();
    bool link23 = d23 <= airborne->GetA2GRange();

    std::cout << std::fixed << std::setprecision(3);

    std::cout << "===== UDALJENOSTI IZMEDJU CVOROVA ====="
              << std::endl;

    std::cout << "n0 - n1: " << d01 / 1000.0
              << " km" << std::endl;

    std::cout << "n1 - n2: " << d12 / 1000.0
              << " km" << std::endl;

    std::cout << "n2 - n3: " << d23 / 1000.0
              << " km" << std::endl;

    std::cout << "\n===== DOSTUPNOST LINKOVA ====="
              << std::endl;

    std::cout << "Link n0 - n1: "
              << (link01 ? "DOSTUPAN" : "NEDOSTUPAN")
              << std::endl;

    std::cout << "Link n1 - n2: "
              << (link12 ? "DOSTUPAN" : "NEDOSTUPAN")
              << std::endl;

    std::cout << "Link n2 - n3: "
              << (link23 ? "DOSTUPAN" : "NEDOSTUPAN")
              << std::endl;

    // Prekid simulacije ako topologija nije povezana
    if (!link01 || !link12 || !link23)
    {
        std::cout << "Mrezna topologija nije povezana!"
                  << std::endl;

        Simulator::Destroy();
        return 1;
    }


    // =================================================
    // 7. Racunanje propagacijskog kasnjenja
    // =================================================

    double delay01 = d01 / c;
    double delay12 = d12 / c;
    double delay23 = d23 / c;

    std::cout << "\n===== PROPAGACIJSKA KASNJENJA ====="
              << std::endl;

    std::cout << "n0 - n1: " << delay01 * 1000.0
              << " ms" << std::endl;

    std::cout << "n1 - n2: " << delay12 * 1000.0
              << " ms" << std::endl;

    std::cout << "n2 - n3: " << delay23 * 1000.0
              << " ms" << std::endl;


    // =================================================
    // 8. Konfiguracija PointToPoint linkova
    // =================================================

    PointToPointHelper p2p;

    p2p.SetDeviceAttribute(
        "DataRate",
        DataRateValue(airborne->GetLinkDataRate()));

    // Link n0 - n1
    p2p.SetChannelAttribute(
        "Delay", TimeValue(Seconds(delay01)));

    NetDeviceContainer devices01 = p2p.Install(nodes01);

    // Link n1 - n2
    p2p.SetChannelAttribute(
        "Delay", TimeValue(Seconds(delay12)));

    NetDeviceContainer devices12 = p2p.Install(nodes12);

    // Link n2 - n3
    p2p.SetChannelAttribute(
        "Delay", TimeValue(Seconds(delay23)));

    NetDeviceContainer devices23 = p2p.Install(nodes23);


    // =================================================
    // 9. Instalacija Internet protokolskog steka
    // =================================================

    InternetStackHelper internet;
    internet.Install(nodes);


    // =================================================
    // 10. Dodjela IPv4 adresa
    // =================================================

    Ipv4AddressHelper address;

    address.SetBase("10.1.1.0", "255.255.255.252");

    Ipv4InterfaceContainer interfaces01 =
        address.Assign(devices01);

    address.SetBase("10.1.2.0", "255.255.255.252");

    Ipv4InterfaceContainer interfaces12 =
        address.Assign(devices12);

    address.SetBase("10.1.3.0", "255.255.255.252");

    Ipv4InterfaceContainer interfaces23 =
        address.Assign(devices23);


    // =================================================
    // 11. Formiranje tabela rutiranja
    // =================================================

    Ipv4GlobalRoutingHelper::PopulateRoutingTables();


    // =================================================
    // 12. Instalacija UDP servera na Gateway-u
    // =================================================

    uint16_t port = 9000;

    UdpServerHelper server(port);

    ApplicationContainer serverApp =
        server.Install(nodes.Get(3));

    serverApp.Start(Seconds(0.0));
    serverApp.Stop(Seconds(simulationTime));


    // =================================================
    // 13. Instalacija UDP klijenta na avionu n0
    // =================================================

    double interval = packetSize * 8.0 / trafficRate;

    UdpClientHelper client(
        interfaces23.GetAddress(1), port);

    client.SetAttribute(
        "MaxPackets", UintegerValue(1000000));

    client.SetAttribute(
        "Interval", TimeValue(Seconds(interval)));

    client.SetAttribute(
        "PacketSize", UintegerValue(packetSize));

    ApplicationContainer clientApp =
        client.Install(nodes.Get(0));

    clientApp.Start(Seconds(1.0));
    clientApp.Stop(Seconds(9.0));


    // =================================================
    // 14. Generisanje trace i PCAP datoteka
    // =================================================

    AsciiTraceHelper ascii;

    p2p.EnableAsciiAll(
        ascii.CreateFileStream("airborne-basic.tr"));

    p2p.EnablePcapAll("airborne-basic");


    // =================================================
    // 15. Pokretanje simulacije
    // =================================================

    Simulator::Stop(Seconds(simulationTime));

    Simulator::Run();


    // =================================================
    // 16. Prikaz rezultata
    // =================================================

    Ptr<UdpServer> udpServer =
        DynamicCast<UdpServer>(serverApp.Get(0));

    std::cout << "\n===== PARAMETRI SAOBRACAJA ====="
              << std::endl;

    std::cout << "Velicina paketa: "
              << packetSize << " B" << std::endl;

    std::cout << "Intenzitet saobracaja: "
              << trafficRate / 1e6 << " Mbps"
              << std::endl;

    std::cout << "Interval slanja: "
              << interval * 1000.0 << " ms"
              << std::endl;

    std::cout << "Frekvencija slanja: "
              << 1.0 / interval << " paketa/s"
              << std::endl;

    std::cout << "\n===== REZULTATI SIMULACIJE ====="
              << std::endl;

    std::cout << "Broj primljenih paketa: "
              << udpServer->GetReceived()
              << std::endl;

    std::cout << "Broj izgubljenih paketa (UDP server): "
              << udpServer->GetLost()
              << std::endl;

    Simulator::Destroy();

    return 0;
}
