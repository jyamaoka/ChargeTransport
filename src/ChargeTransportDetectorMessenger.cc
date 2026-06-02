#include "ChargeTransportDetectorMessenger.hh"

#include "G4UIcmdWith3VectorAndUnit.hh"
#include "G4UIdirectory.hh"

#include "ChargeTransportDetectorConstruction.hh"

ChargeTransportDetectorMessenger::ChargeTransportDetectorMessenger(
    ChargeTransportDetectorConstruction* det)
    : fDetector(det) {
  fDetDir = new G4UIdirectory("/chargeTransport/detector/");
  fDetDir->SetGuidance("Si detector geometry commands");

  fSizeXYZCmd = new G4UIcmdWith3VectorAndUnit(
      "/chargeTransport/detector/setSizeXYZ", this);
  fSizeXYZCmd->SetGuidance("Set the full X Y Z dimensions of the Si detector");
  fSizeXYZCmd->SetParameterName("SizeX", "SizeY", "SizeZ", false);
  fSizeXYZCmd->SetUnitCategory("Length");
  fSizeXYZCmd->SetDefaultUnit("cm");
  fSizeXYZCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
}

ChargeTransportDetectorMessenger::~ChargeTransportDetectorMessenger() {
  delete fSizeXYZCmd;
  delete fDetDir;
}

void ChargeTransportDetectorMessenger::SetNewValue(G4UIcommand* cmd,
                                                   G4String val) {
  if (cmd == fSizeXYZCmd) {
    G4ThreeVector size = fSizeXYZCmd->GetNew3VectorValue(val);
    fDetector->SetDetectorSizeX(size.x());
    fDetector->SetDetectorSizeY(size.y());
    fDetector->SetDetectorSizeZ(size.z());
  }
}
