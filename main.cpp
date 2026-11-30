#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class MagneticCoilArray {
private:
    int toroidalCoilsCount;
    double fieldStrengthTesla;

public:
    MagneticCoilArray(int coils, double tesla)
        : toroidalCoilsCount(coils), fieldStrengthTesla(tesla) {}

    void displayFieldMetrics() const {
        cout << "Toroidal Coil Array (" << toroidalCoilsCount << " coils) locked at "
             << fieldStrengthTesla << " Tesla." << endl;
    }
};

class FusionAsset {
protected:
    string coreID;
    bool plasmaIgnited;

public:
    static int activeCores;

    FusionAsset(string id) : coreID(id), plasmaIgnited(true) {
        activeCores++;
    }

    virtual ~FusionAsset() {
        activeCores--;
    }

    virtual void runPlasmaDiagnostics() = 0;

    friend class ReactorSafetySupervisor;

    friend ostream& operator<<(ostream& out, const FusionAsset& asset) {
        out << "[Core: " << asset.coreID << " | Plasma: " << (asset.plasmaIgnited ? "CONFINED" : "QUENCHED") << "]";
        return out;
    }
};

int FusionAsset::activeCores = 0;

class PlasmaHeatingModule : virtual public FusionAsset {
protected:
    double coreTempMillionKelvin;

public:
    PlasmaHeatingModule(string id, double temp) : FusionAsset(id), coreTempMillionKelvin(temp) {}

    void checkPlasmaThermal() {
        cout << "RF Heating [" << coreID << "] plasma temperature: " << coreTempMillionKelvin << " MK." << endl;
    }
};

class TritiumBreedingModule : virtual public FusionAsset {
protected:
    double blanketPressureBar;

public:
    TritiumBreedingModule(string id, double pressure) : FusionAsset(id), blanketPressureBar(pressure) {}

    void checkBlanketLoop() {
        cout << "Lithium blanket [" << coreID << "] loop pressure: " << blanketPressureBar << " bar." << endl;
    }
};

class TokamakReactorUnit : public PlasmaHeatingModule, public TritiumBreedingModule {
private:
    MagneticCoilArray coilSystem;
    double fusionGainFactorQ;

public:
    TokamakReactorUnit(string id, double temp, double pressure, int coils, double tesla, double qFactor)
        : FusionAsset(id),
          PlasmaHeatingModule(id, temp),
          TritiumBreedingModule(id, pressure),
          coilSystem(coils, tesla),
          fusionGainFactorQ(qFactor) {}

    ~TokamakReactorUnit() {
        cout << "Tokamak core " << coreID << " plasma quenched and magnets de-energized." << endl;
    }

    bool operator>(const TokamakReactorUnit& other) const {
        return this->fusionGainFactorQ > other.fusionGainFactorQ;
    }

    void runPlasmaDiagnostics() override {
        cout << "\n--- Fusion Tokamak Telemetry: " << *this << " ---" << endl;
        coilSystem.displayFieldMetrics();
        checkPlasmaThermal();
        checkBlanketLoop();
        cout << "Net Energy Gain Factor (Q): " << fixed << setprecision(2) << fusionGainFactorQ << endl;
    }
};

class ReactorSafetySupervisor {
public:
    void triggerEmergencyQuench(FusionAsset& asset) {
        asset.plasmaIgnited = false;
        cout << "Safety Supervisor Override -> Magnetic quench triggered on " << asset.coreID << endl;
    }
};

int main() {
    TokamakReactorUnit* iterAlpha = new TokamakReactorUnit("ITER-CORE-01", 150.0, 42.5, 18, 11.8, 10.50);
    TokamakReactorUnit* iterBeta = new TokamakReactorUnit("ITER-CORE-02", 142.0, 40.0, 18, 11.2, 8.75);

    FusionAsset* grid[2] = { iterAlpha, iterBeta };

    for (int i = 0; i < 2; i++) {
        grid[i]->runPlasmaDiagnostics();
    }

    if (*iterAlpha > *iterBeta) {
        cout << "\nEfficiency Analysis: ITER-CORE-01 achieved higher Q-factor plasma gain." << endl;
    }

    ReactorSafetySupervisor supervisor;
    supervisor.triggerEmergencyQuench(*iterBeta);

    cout << "\nActive Fusion Cores: " << FusionAsset::activeCores << endl;

    for (int i = 0; i < 2; i++) {
        delete grid[i];
    }

    cout << "Active Cores After Shutdown: " << FusionAsset::activeCores << endl;

    return 0;
}
