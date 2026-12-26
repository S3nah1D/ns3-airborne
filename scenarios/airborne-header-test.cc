#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/airborne-module.h"

#include <iostream>

using namespace ns3;

int
main(int argc, char* argv[])
{
    CommandLine cmd;
    cmd.Parse(argc, argv);

    // =================================================
    // 1. Kreiranje paketa sa 496 B korisnih podataka
    // =================================================

    Ptr<Packet> packet = Create<Packet>(496);

    std::cout << "===== KREIRANJE PAKETA ====="
              << std::endl;

    std::cout << "Pocetna velicina paketa: "
              << packet->GetSize()
              << " B" << std::endl;


    // =================================================
    // 2. Kreiranje i konfiguracija zaglavlja
    // =================================================

    AirborneHeader txHeader;

    txHeader.SetSourceId(3);
    txHeader.SetSeq(100);
    txHeader.SetTs(Seconds(1.5));

    std::cout << "\n===== POSLANO ZAGLAVLJE ====="
              << std::endl;

    txHeader.Print(std::cout);

    std::cout << std::endl;

    std::cout << "Velicina zaglavlja: "
              << txHeader.GetSerializedSize()
              << " B" << std::endl;


    // =================================================
    // 3. Dodavanje zaglavlja u paket
    // =================================================

    packet->AddHeader(txHeader);

    std::cout << "\n===== NAKON DODAVANJA ZAGLAVLJA ====="
              << std::endl;

    std::cout << "Velicina paketa: "
              << packet->GetSize()
              << " B" << std::endl;


    // =================================================
    // 4. Uklanjanje zaglavlja iz paketa
    // =================================================

    AirborneHeader rxHeader;

    uint32_t removedBytes = packet->RemoveHeader(rxHeader);

    std::cout << "\n===== PRIMLJENO ZAGLAVLJE ====="
              << std::endl;

    std::cout << "Identifikator aviona: "
              << rxHeader.GetSourceId()
              << std::endl;

    std::cout << "Redni broj paketa: "
              << rxHeader.GetSeq()
              << std::endl;

    std::cout << "Vremenska oznaka: "
              << rxHeader.GetTs().GetSeconds()
              << " s" << std::endl;

    std::cout << "Broj uklonjenih bajtova: "
              << removedBytes
              << " B" << std::endl;


    // =================================================
    // 5. Provjera preostalih korisnih podataka
    // =================================================

    std::cout << "\n===== NAKON UKLANJANJA ZAGLAVLJA ====="
              << std::endl;

    std::cout << "Velicina paketa: "
              << packet->GetSize()
              << " B" << std::endl;

    Simulator::Destroy();

    return 0;
}
