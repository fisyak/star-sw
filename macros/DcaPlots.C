//  root.exe 8p65GeV_fixedTarget_2026.TFG26m.dEdx2.root DcaPlots.C+
#if !defined(__CINT__) || defined(__MAKECINT__)
#include <assert.h>
#include "Riostream.h"
#include <stdio.h>
#include "TSystem.h"
#include "TMath.h"
#include "TH1.h"
#include "TH2.h"
#include "TH3.h"
#include "TStyle.h"
#include "TF1.h"
#include "TCanvas.h"
#include "TLegend.h"
#include "TDirectory.h"
#include "TObjArray.h"
#endif
//________________________________________________________________________________
void PlotXYZ() {
  TH3F *dXYZ = (TH3F *) gDirectory->Get("dXYZ");
  TH1F *x    = (TH1F *) gDirectory->Get("/Particles/KFParticlesFinder/PrimaryVertexQA/x");
  TH1F *y    = (TH1F *) gDirectory->Get("/Particles/KFParticlesFinder/PrimaryVertexQA/y");
  TH1F *z    = (TH1F *) gDirectory->Get("/Particles/KFParticlesFinder/PrimaryVertexQA/z");
  TH1F *X    = (TH1F *) gDirectory->Get("/PrimaryVertices/X");
  TH1F *Y    = (TH1F *) gDirectory->Get("/PrimaryVertices/Y");
  TH1F *Z    = (TH1F *) gDirectory->Get("/PrimaryVertices/Z");
  TH1 *hist[3][3] = {0};
  if (x) hist[0][0] = x;
  if (y) hist[0][1] = y;
  if (z) hist[0][2] = z;
  if (X) hist[1][0] = X;
  if (Y) hist[1][1] = Y;
  if (Z) hist[1][2] = Z;
  if (dXYZ) {
    hist[2][0] = dXYZ->Project3D("x");
    hist[2][1] = dXYZ->Project3D("y");
    hist[2][2] = dXYZ->Project3D("z");
  }
  TCanvas *cxyz = new TCanvas("cxyz","Primary vertex");
  cxyz->Divide(3,3);
  for (Int_t i = 0; i < 3; i++) 
    for (Int_t j = 0; j < 3; j++) {
      Int_t k = j + 1 + 3*i;
      cxyz->cd(k);
      if (hist[i][j]) hist[i][j]->Draw();
    }
}
//________________________________________________________________________________
void DcaPlot(const Char_t *dca = "DCAxy", const Char_t *var = "Phi", const Char_t *opt = "QNRg1s") {
  const Char_t *charge[2] = {"P", "N"};
  const Char_t *dir[2] = {"/DCAQA", "/DCAQA_ReFitted"};
  TString name = dca; name += var;
  TCanvas *c1 = new TCanvas(name,name);
  TObjArray *arr = new TObjArray(4);
  TLegend *l = new TLegend(0.2,0.74,0.5,0.9);
  TString sames("");
  for (Int_t i = 0; i < 2; i++) {
    gDirectory->cd(dir[i]);
    for (Int_t j = 0; j < 2; j++) {
      TString histName(dir[i]);
      histName += "/" + name;
      histName += charge[j];
      TH2 *h2 = (TH2 *) gDirectory->Get(histName);
      if (! h2) continue;
      h2->FitSlicesY(0, 0, -1, 0, opt, arr);
      TH1D *mu = (TH1D*) (*arr)[1];
      mu->SetMarkerColor(j+2*i+1);
      l->AddEntry(mu, histName);
      mu->Draw(sames);
      sames = "sames";
    }
  }
  l->Draw();
}
//________________________________________________________________________________
void DcaPlots() {
  PlotXYZ();
}
