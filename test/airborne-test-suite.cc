#include "ns3/airborne.h"
#include "ns3/airborne-helper.h"
#include "ns3/test.h"
#include "ns3/double.h"
#include "ns3/uinteger.h"
#include "ns3/airborne-header.h"
#include "ns3/packet.h"
#include "ns3/simulator.h"

namespace ns3
{

// =====================================================
// TEST 1: Provjera podrazumijevanih vrijednosti atributa
// =====================================================

class AirborneDefaultTestCase : public TestCase
{
public:

    AirborneDefaultTestCase();

private:

    void DoRun() override;
};

AirborneDefaultTestCase::AirborneDefaultTestCase()
    : TestCase("Provjera podrazumijevanih Airborne atributa")
{
}

void
AirborneDefaultTestCase::DoRun()
{
    Ptr<Airborne> airborne = CreateObject<Airborne>();

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetA2ARange(),
        200000.0,
        "Neispravan podrazumijevani A2A domet");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetA2GRange(),
        100000.0,
        "Neispravan podrazumijevani A2G domet");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetMaxLinks(),
        3,
        "Neispravan maksimalni broj veza");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetLinkDataRate().GetBitRate(),
        DataRate("10Gbps").GetBitRate(),
        "Neispravan kapacitet linka");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetWavelength(),
        1550.0,
        "Neispravna talasna duzina");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetUpdateInterval(),
        Seconds(1.0),
        "Neispravan interval azuriranja");

    NS_TEST_ASSERT_MSG_EQ_TOL(
        airborne->GetBitErrorRate(),
        1e-6,
        1e-12,
        "Neispravna vrijednost BER-a");
}


// =====================================================
// TEST 2: Provjera promjene vrijednosti atributa
// =====================================================

class AirborneAttributeTestCase : public TestCase
{
public:

    AirborneAttributeTestCase();

private:

    void DoRun() override;
};

AirborneAttributeTestCase::AirborneAttributeTestCase()
    : TestCase("Provjera promjene Airborne atributa")
{
}

void
AirborneAttributeTestCase::DoRun()
{
    Ptr<Airborne> airborne = CreateObject<Airborne>();

    // Promjena konfiguracijskih parametara
    airborne->SetAttribute("A2ARange",
                           DoubleValue(250000.0));

    airborne->SetAttribute("A2GRange",
                           DoubleValue(150000.0));

    airborne->SetAttribute("MaxLinks",
                           UintegerValue(4));

    airborne->SetAttribute("LinkDataRate",
                           DataRateValue(DataRate("5Gbps")));

    airborne->SetAttribute("Wavelength",
                           DoubleValue(1310.0));

    airborne->SetAttribute("UpdateInterval",
                           TimeValue(Seconds(0.5)));

    airborne->SetAttribute("BitErrorRate",
                           DoubleValue(1e-5));

    // Provjera novih vrijednosti
    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetA2ARange(),
        250000.0,
        "A2A domet nije uspjesno promijenjen");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetA2GRange(),
        150000.0,
        "A2G domet nije uspjesno promijenjen");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetMaxLinks(),
        4,
        "Maksimalni broj veza nije promijenjen");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetLinkDataRate().GetBitRate(),
        DataRate("5Gbps").GetBitRate(),
        "Kapacitet linka nije promijenjen");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetWavelength(),
        1310.0,
        "Talasna duzina nije promijenjena");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetUpdateInterval(),
        Seconds(0.5),
        "Interval azuriranja nije promijenjen");

    NS_TEST_ASSERT_MSG_EQ_TOL(
        airborne->GetBitErrorRate(),
        1e-5,
        1e-12,
        "BER nije uspjesno promijenjen");
}


// =====================================================
// TEST 3: Provjera pomocne klase AirborneHelper
// =====================================================

class AirborneHelperTestCase : public TestCase
{
public:

    AirborneHelperTestCase();

private:

    void DoRun() override;
};

AirborneHelperTestCase::AirborneHelperTestCase()
    : TestCase("Provjera klase AirborneHelper")
{
}

void
AirborneHelperTestCase::DoRun()
{
    AirborneHelper helper;

    helper.SetAttribute("A2ARange",
                        DoubleValue(300000.0));

    helper.SetAttribute("A2GRange",
                        DoubleValue(120000.0));

    helper.SetAttribute("MaxLinks",
                        UintegerValue(5));

    helper.SetAttribute("LinkDataRate",
                        DataRateValue(DataRate("2Gbps")));

    helper.SetAttribute("Wavelength",
                        DoubleValue(1310.0));

    helper.SetAttribute("UpdateInterval",
                        TimeValue(Seconds(2.0)));

    helper.SetAttribute("BitErrorRate",
                        DoubleValue(1e-7));

    Ptr<Airborne> airborne = helper.Create();

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetA2ARange(),
        300000.0,
        "Helper nije ispravno postavio A2A domet");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetA2GRange(),
        120000.0,
        "Helper nije ispravno postavio A2G domet");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetMaxLinks(),
        5,
        "Helper nije ispravno postavio broj veza");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetLinkDataRate().GetBitRate(),
        DataRate("2Gbps").GetBitRate(),
        "Helper nije ispravno postavio kapacitet");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetWavelength(),
        1310.0,
        "Helper nije ispravno postavio talasnu duzinu");

    NS_TEST_ASSERT_MSG_EQ(
        airborne->GetUpdateInterval(),
        Seconds(2.0),
        "Helper nije ispravno postavio interval");

    NS_TEST_ASSERT_MSG_EQ_TOL(
        airborne->GetBitErrorRate(),
        1e-7,
        1e-12,
        "Helper nije ispravno postavio BER");
}


// =====================================================
// TEST 4: Provjera nedozvoljenih vrijednosti atributa
// =====================================================

class AirborneInvalidAttributeTestCase : public TestCase
{
public:

    AirborneInvalidAttributeTestCase();

private:

    void DoRun() override;
};

AirborneInvalidAttributeTestCase::AirborneInvalidAttributeTestCase()
    : TestCase("Provjera nedozvoljenih vrijednosti atributa")
{
}

void
AirborneInvalidAttributeTestCase::DoRun()
{
    Ptr<Airborne> airborne = CreateObject<Airborne>();

    // Negativan A2A domet
    bool result = airborne->SetAttributeFailSafe(
        "A2ARange", DoubleValue(-100.0));

    NS_TEST_ASSERT_MSG_EQ(
        result,
        false,
        "Negativan A2A domet ne smije biti dozvoljen");

    // Negativan A2G domet
    result = airborne->SetAttributeFailSafe(
        "A2GRange", DoubleValue(-100.0));

    NS_TEST_ASSERT_MSG_EQ(
        result,
        false,
        "Negativan A2G domet ne smije biti dozvoljen");

    // Nula aktivnih veza
    result = airborne->SetAttributeFailSafe(
        "MaxLinks", UintegerValue(0));

    NS_TEST_ASSERT_MSG_EQ(
        result,
        false,
        "MaxLinks mora biti najmanje 1");

    // Negativna talasna duzina
    result = airborne->SetAttributeFailSafe(
        "Wavelength", DoubleValue(-1550.0));

    NS_TEST_ASSERT_MSG_EQ(
        result,
        false,
        "Negativna talasna duzina nije dozvoljena");

    // BER manji od nule
    result = airborne->SetAttributeFailSafe(
        "BitErrorRate", DoubleValue(-0.1));

    NS_TEST_ASSERT_MSG_EQ(
        result,
        false,
        "BER ne smije biti negativan");

    // BER veci od jedan
    result = airborne->SetAttributeFailSafe(
        "BitErrorRate", DoubleValue(1.5));

    NS_TEST_ASSERT_MSG_EQ(
        result,
        false,
        "BER ne smije biti veci od 1");

    // Interval azuriranja jednak nuli
    result = airborne->SetAttributeFailSafe(
        "UpdateInterval", TimeValue(Seconds(0)));

    NS_TEST_ASSERT_MSG_EQ(
        result,
        false,
        "Interval azuriranja mora biti pozitivan");

    // Provjera da odbijeni atribut nije promijenio BER
    NS_TEST_ASSERT_MSG_EQ_TOL(
        airborne->GetBitErrorRate(),
        1e-6,
        1e-12,
        "Neispravna konfiguracija promijenila je BER");
}

// =====================================================
// TEST 5: Provjera zaglavlja AirborneHeader
// =====================================================

class AirborneHeaderTestCase : public TestCase
{
public:

    AirborneHeaderTestCase();

private:

    void DoRun() override;
};

AirborneHeaderTestCase::AirborneHeaderTestCase()
    : TestCase("Provjera zaglavlja AirborneHeader")
{
}

void
AirborneHeaderTestCase::DoRun()
{
    // =================================================
    // 1. Kreiranje zaglavlja
    // =================================================

    AirborneHeader txHeader;

    NS_TEST_ASSERT_MSG_EQ(
        txHeader.GetSourceId(),
        0,
        "Neispravan pocetni identifikator aviona");

    NS_TEST_ASSERT_MSG_EQ(
        txHeader.GetSeq(),
        0,
        "Neispravan pocetni redni broj paketa");

    NS_TEST_ASSERT_MSG_EQ(
        txHeader.GetTs(),
        Simulator::Now(),
        "Neispravna pocetna vremenska oznaka");

    NS_TEST_ASSERT_MSG_EQ(
        txHeader.GetSerializedSize(),
        16,
        "Velicina zaglavlja mora biti 16 B");


    // =================================================
    // 2. Postavljanje vrijednosti zaglavlja
    // =================================================

    txHeader.SetSourceId(3);
    txHeader.SetSeq(100);
    txHeader.SetTs(Seconds(1.5));


    // =================================================
    // 3. Kreiranje paketa
    // =================================================

    Ptr<Packet> packet = Create<Packet>(496);

    NS_TEST_ASSERT_MSG_EQ(
        packet->GetSize(),
        496,
        "Neispravna pocetna velicina paketa");


    // =================================================
    // 4. Dodavanje zaglavlja
    // =================================================

    packet->AddHeader(txHeader);

    NS_TEST_ASSERT_MSG_EQ(
        packet->GetSize(),
        512,
        "Velicina paketa sa zaglavljem mora biti 512 B");


    // =================================================
    // 5. Uklanjanje zaglavlja
    // =================================================

    AirborneHeader rxHeader;

    uint32_t removedBytes = packet->RemoveHeader(rxHeader);

    NS_TEST_ASSERT_MSG_EQ(
        removedBytes,
        16,
        "Broj uklonjenih bajtova mora biti 16");


    // =================================================
    // 6. Provjera primljenog zaglavlja
    // =================================================

    NS_TEST_ASSERT_MSG_EQ(
        rxHeader.GetSourceId(),
        3,
        "Neispravan identifikator izvornog aviona");

    NS_TEST_ASSERT_MSG_EQ(
        rxHeader.GetSeq(),
        100,
        "Neispravan redni broj paketa");

    NS_TEST_ASSERT_MSG_EQ(
        rxHeader.GetTs(),
        Seconds(1.5),
        "Neispravna vremenska oznaka");


    // =================================================
    // 7. Provjera preostalih korisnih podataka
    // =================================================

    NS_TEST_ASSERT_MSG_EQ(
        packet->GetSize(),
        496,
        "Neispravna velicina paketa nakon uklanjanja zaglavlja");
}

// =====================================================
// Objedinjavanje svih testova
// =====================================================

class AirborneTestSuite : public TestSuite
{
public:

    AirborneTestSuite();
};

AirborneTestSuite::AirborneTestSuite()
    : TestSuite("airborne", Type::UNIT)
{
    AddTestCase(
        new AirborneDefaultTestCase,
        TestCase::Duration::QUICK);

    AddTestCase(
        new AirborneAttributeTestCase,
        TestCase::Duration::QUICK);

    AddTestCase(
        new AirborneHelperTestCase,
        TestCase::Duration::QUICK);

    AddTestCase(
        new AirborneInvalidAttributeTestCase,
        TestCase::Duration::QUICK);
    AddTestCase(
    new AirborneHeaderTestCase,
    TestCase::Duration::QUICK);
}

// Registracija testnog skupa
static AirborneTestSuite g_airborneTestSuite;

} // namespace ns3
