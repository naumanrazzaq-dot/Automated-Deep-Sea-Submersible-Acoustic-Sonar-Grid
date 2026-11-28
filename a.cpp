#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class MarineVehicle {
protected:
    string hullID;
    bool submerged;

public:
    static int activeSubmersibles;

    MarineVehicle(string id) : hullID(id), submerged(true) {
        activeSubmersibles++;
    }

    virtual ~MarineVehicle() {
        activeSubmersibles--;
    }

    virtual void transmitSonarLog() = 0;

    friend class MissionController;

    friend ostream& operator<<(ostream& out, const MarineVehicle& vehicle) {
        out << "[Hull: " << vehicle.hullID << " | Mode: " << (vehicle.submerged ? "SUBMERGED" : "SURFACED") << "]";
        return out;
    }
};

int MarineVehicle::activeSubmersibles = 0;

class SonarArrayModule : virtual public MarineVehicle {
protected:
    double pingFrequencyKHz;

public:
    SonarArrayModule(string id, double frequency) : MarineVehicle(id), pingFrequencyKHz(frequency) {}

    void runSonarScan() {
        cout << "Multibeam sonar [" << hullID << "] scanning at " << pingFrequencyKHz << " kHz." << endl;
    }
};

class BallastControlModule : virtual public MarineVehicle {
protected:
    double hullPressureMPa;

public:
    BallastControlModule(string id, double pressure) : MarineVehicle(id), hullPressureMPa(pressure) {}

    void checkBallastPressure() {
        cout << "Titanium hull [" << hullID << "] external pressure: " << hullPressureMPa << " MPa." << endl;
    }
};

class AbyssalExplorerROV : public SonarArrayModule, public BallastControlModule {
private:
    double currentDepthMeters;

public:
    AbyssalExplorerROV(string id, double frequency, double pressure, double depth)
        : MarineVehicle(id),
          SonarArrayModule(id, frequency),
          BallastControlModule(id, pressure),
          currentDepthMeters(depth) {}

    ~AbyssalExplorerROV() {
        cout << "ROV " << hullID << " recovered on deck and systems powered down." << endl;
    }

    bool operator==(const AbyssalExplorerROV& other) const {
        return this->currentDepthMeters == other.currentDepthMeters;
    }

    void transmitSonarLog() override {
        cout << "\n--- Abyssal Explorer ROV Telemetry: " << *this << " ---" << endl;
        runSonarScan();
        checkBallastPressure();
        cout << "Operating Depth: " << fixed << setprecision(1) << currentDepthMeters << " meters" << endl;
    }
};

class MissionController {
public:
    void overrideSurfaceCommand(MarineVehicle& vehicle) {
        vehicle.submerged = false;
        cout << "Mission Control Override -> Forced surface protocol on " << vehicle.hullID << endl;
    }
};

int main() {
    AbyssalExplorerROV* rovAlpha = new AbyssalExplorerROV("ROV-TRENCH-01", 240.0, 48.2, 4800.0);
    AbyssalExplorerROV* rovBeta = new AbyssalExplorerROV("ROV-TRENCH-02", 240.0, 48.2, 4800.0);

    MarineVehicle* fleet[2] = { rovAlpha, rovBeta };

    for (int i = 0; i < 2; i++) {
        fleet[i]->transmitSonarLog();
    }

    if (*rovAlpha == *rovBeta) {
        cout << "\nDepth Sync Verified: Both ROVs operating at identical depth." << endl;
    }

    MissionController control;
    control.overrideSurfaceCommand(*rovAlpha);

    cout << "\nActive Deep-Sea Vehicles: " << MarineVehicle::activeSubmersibles << endl;

    for (int i = 0; i < 2; i++) {
        delete fleet[i];
    }

    cout << "Active Vehicles After Recovery: " << MarineVehicle::activeSubmersibles << endl;

    return 0;
}
