#ifndef ChargeTransportRunMessenger_hh
#define ChargeTransportRunMessenger_hh 1

#include "G4UImessenger.hh"

class ChargeTransportRunAction;
class G4UIdirectory;
class G4UIcmdWithAString;

class ChargeTransportRunMessenger : public G4UImessenger {
public:
  ChargeTransportRunMessenger(ChargeTransportRunAction* run);
  virtual ~ChargeTransportRunMessenger();

  virtual void SetNewValue(G4UIcommand* cmd, G4String val) override;

private:
  ChargeTransportRunAction* fRunAction;
  G4UIdirectory*        fRunDir;
  G4UIcmdWithAString*   fFileNameCmd;
};

#endif
