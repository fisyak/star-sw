/*
  root.exe 'bfc.C(-1)'  Geometry.y2025z.root TGeoVolumeAverage.C+
 */
#include "TGeoManager.h"
#include "TDirectory.h"
#include "TString.h"
#include "Sti/StiVMCToolKit.h"
void TGeoVolumeAverage(const Char_t *vol1 = "FSCT", const Char_t *vol2 = "FSCL") {
  gDirectory->Get("Geometry");
  TGeoVolume *v1 = gGeoManager->GetVolume(vol1);  v1->Print();
  TGeoVolume *v2 = gGeoManager->GetVolume(vol2);  v2->Print();
  Double_t Volume = v1->Capacity() + v2->Capacity();
  Double_t WeightT = v1->Weight() + v2->Weight();
  vector<MaterialMap_t> materials;
  StiVMCToolKit::instance()->MakeListOfMaterials(v1, materials);
  StiVMCToolKit::instance()->MakeListOfMaterials(v2, materials);
  Double_t weightT = 0;
  TString newmatName;
  for (auto m : materials) {
    if (weightT > 0.0) newmatName += "+";
    newmatName += m.mat->GetName();
    weightT += m.weight;
  }
  Double_t density = 1e3*weightT/Volume; // gm/cm^3
  cout  << "StiVMCToolKit::LoopOverNodes\t"
	<< "Weight before " << WeightT << "[kg]  and after " << weightT << "[kg]"
	<< "\tDensity  " << density << " [g/cm^3]" << endl;
  Int_t imat  = gGeoManager->GetListOfMedia()->GetEntries();
  TGeoMixture *newmat = new TGeoMixture(newmatName,0); newmat->SetUniqueID(imat);
  for (auto m : materials) {
    m.Print();
    newmat->AddElement((TGeoMaterial *)m.mat,m.weight/weightT);
  }
  newmat->SetDensity(density);
  newmat->Print();
}
