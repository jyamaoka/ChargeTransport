#ifndef ChargeTransportDetectorConstruction_hh
#define ChargeTransportDetectorConstruction_hh 1

#include "G4SystemOfUnits.hh"
#include "G4VUserDetectorConstruction.hh"

class G4CMPFieldManager;
class G4CMPSurfaceProperty;
class G4LatticeManager;
class G4LogicalVolume;
class G4Material;
class G4VPhysicalVolume;
class ChargeTransportDetectorMessenger;

class ChargeTransportDetectorConstruction : public G4VUserDetectorConstruction {
public:
  ChargeTransportDetectorConstruction();
  virtual ~ChargeTransportDetectorConstruction();

  virtual G4VPhysicalVolume* Construct();
  virtual void ConstructSDandField();

  void SetDetectorSizeX(G4double val);
  void SetDetectorSizeY(G4double val);
  void SetDetectorSizeZ(G4double val);
  void SetFieldVoltage(G4double val);

  G4double GetDetectorSizeX() const { return fDetSizeX; }
  G4double GetDetectorSizeY() const { return fDetSizeY; }
  G4double GetDetectorSizeZ() const { return fDetSizeZ; }
  G4double GetFieldVoltage() const { return fFieldVoltage; }

private:
  void DefineMaterials();
  void SetupGeometry();
  void AttachLattice(G4VPhysicalVolume* pv);

  ChargeTransportDetectorMessenger* fMessenger;
  G4CMPSurfaceProperty* fSurfProp;
  G4LatticeManager* fLatManager;
  G4Material* fSilicon;
  G4Material* fVacuum;
  G4VPhysicalVolume* fWorldPhys;
  G4LogicalVolume*
      fSiLogical;  // set in SetupGeometry, used in ConstructSDandField
  G4bool fConstructed;

  G4double fDetSizeX;
  G4double fDetSizeY;
  G4double fDetSizeZ;
  G4double fFieldVoltage;  // bias voltage in Geant4 internal units

  // Per-thread field manager (G4CMPFieldManager has mutable per-track state)
  static G4ThreadLocal G4CMPFieldManager* fFieldMgr;
};

#endif
