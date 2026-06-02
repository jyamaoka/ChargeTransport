#include "ChargeTransportRunMessenger.hh"

#include "G4UIcmdWithAString.hh"
#include "G4UIdirectory.hh"

#include "ChargeTransportRunAction.hh"

ChargeTransportRunMessenger::ChargeTransportRunMessenger(
    ChargeTransportRunAction* run)
    : fRunAction(run) {
  fRunDir = new G4UIdirectory("/chargeTransport/run/");
  fRunDir->SetGuidance("Run-level output commands");

  fFileNameCmd =
      new G4UIcmdWithAString("/chargeTransport/run/setFilename", this);
  fFileNameCmd->SetGuidance(
      "Set the base name of the output ROOT file (no extension)");
  fFileNameCmd->SetParameterName("Filename", false);
  fFileNameCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
}

ChargeTransportRunMessenger::~ChargeTransportRunMessenger() {
  delete fFileNameCmd;
  delete fRunDir;
}

void ChargeTransportRunMessenger::SetNewValue(G4UIcommand* cmd, G4String val) {
  if (cmd == fFileNameCmd) fRunAction->SetFilename(val);
}
