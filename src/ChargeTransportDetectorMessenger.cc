#include "ChargeTransportDetectorMessenger.hh"

#include "G4UIcmdWith3VectorAndUnit.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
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

  fVoltageCmd = new G4UIcmdWithADoubleAndUnit(
      "/chargeTransport/detector/setVoltage", this);
  fVoltageCmd->SetGuidance(
      "Set the bias voltage across the Si detector (E = V / Z_thickness)");
  fVoltageCmd->SetParameterName("Voltage", false);
  fVoltageCmd->SetDefaultValue(0.);
  fVoltageCmd->SetUnitCategory("Electric potential");
  fVoltageCmd->SetDefaultUnit("volt");
  fVoltageCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
}

ChargeTransportDetectorMessenger::~ChargeTransportDetectorMessenger() {
  delete fSizeXYZCmd;
  delete fVoltageCmd;
  delete fDetDir;
}

void ChargeTransportDetectorMessenger::SetNewValue(G4UIcommand* cmd,
                                                   G4String val) {
  if (cmd == fSizeXYZCmd) {
    G4ThreeVector size = fSizeXYZCmd->GetNew3VectorValue(val);
    fDetector->SetDetectorSizeX(size.x());
    fDetector->SetDetectorSizeY(size.y());
    fDetector->SetDetectorSizeZ(size.z());
  } else if (cmd == fVoltageCmd) {
    fDetector->SetFieldVoltage(fVoltageCmd->GetNewDoubleValue(val));
  }
}
