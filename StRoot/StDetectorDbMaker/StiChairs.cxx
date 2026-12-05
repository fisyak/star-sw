#include "Stiostream.h"
#include "TMath.h"
#include "StarChairDefs.h"
#include "St_db_Maker/St_db_Maker.h"
#include "StDetectorDbMaker/StiHitErrorCalculator.h"
ClassImp(StiHitErrorCalculator);
//________________________________________________________________________________
void StiHitErrorCalculator::calculateError(Double_t _z,  Double_t _eta, Double_t _tanl, Double_t &ecross, Double_t &edip, Double_t fudgeCactor) const {
  static const Double_t tenMicrons = 1e-3;
  static const Double_t min2Err = tenMicrons*tenMicrons;
  static const Double_t max2Err = 1.;
  static const Double_t scale = 1.;
  const Double_t *Coeff = ((StiHitErrorCalculator *) this)->coeff();
#if 0
  Double_t dz = (200.-TMath::Abs(_z+100))/100.; // Local z
#else
  Double_t dz = (200.-TMath::Abs(_z))/100.; // Global z
#endif
  if (dz < 0) dz = 0;
#if 0
  Int_t sec  = TMath::Nint(_eta*TMath::RadToDeg()/30);
  Double_t Phi = _eta - TMath::DegToRad()*30*sec;
#else
  Double_t Phi = _eta;
#endif
  Double_t cosCA = TMath::Cos(Phi);
  Double_t sinCA = TMath::Sin(Phi);
  if (TMath::Abs(cosCA)<0.01) cosCA=0.01;
  Double_t tanCA = sinCA/cosCA;
  ecross=scale*fudgeCactor*fudgeCactor*(Coeff[0]+Coeff[1]*dz/(cosCA*cosCA) +Coeff[2]*tanCA*tanCA);
  if (ecross< min2Err) ecross = min2Err;
  if (ecross> max2Err) ecross = max2Err;
  Double_t tanDip=_tanl;
  Double_t cosDipInv2=1+tanDip*tanDip;
  edip=scale*fudgeCactor*fudgeCactor*(Coeff[3]+Coeff[4]*dz*cosDipInv2+Coeff[5]*tanDip*tanDip);
  if (edip< min2Err) edip = min2Err;
  if (edip> max2Err) edip = max2Err;
//	Temporary hack for Gene. Increase prompt hit errors
//  if (fabs(_z) >200) {ecross*=10; edip*=10;}


}
//________________________________________________________________________________
#include "StiTrackingParameters.h"
ClassImp(StiTrackingParameters)
#include "StiDefaultTrackingParameters.h"
MakeChairInstance2(TrackingParameters,StiDefaultTrackingParameters,Calibrations/tracker/DefaultTrackingParameters);
#include "StiLocalTrackSeedFinderParameters.h"
MakeChairInstance2(LocalTrackSeedFinder,StiLocalTrackSeedFinderParameters,Calibrations/tracker/LocalTrackSeedFinder);
#include "StiKalmanTrackFitterParameters.h"
MakeChairInstance2(KalmanTrackFitterParameters,StiKalmanTrackFitterParameters,Calibrations/tracker/KalmanTrackFitterParameters);
#include "StiKalmanTrackFinderParameters.h"
MakeChairInstance2(KalmanTrackFinderParameters,StiKalmanTrackFinderParameters,Calibrations/tracker/KalmanTrackFinderParameters);
#include "StiTpcHitErrorMDF4.h"
#include "StiTpcPullMDF4.h"
#include "StDetectorDbMaker/St_beamInfoC.h"
//________________________________________________________________________________
void StiTpcMDF4::convert(Double_t _z,  Double_t _eta, Double_t _tanl, Double_t AdcL) const {
  if (!MDF()->ConvType()) {// old conversion
    fxx[0] = 1. - TMath::Abs(_z)/207.707; // Z
    Double_t y = TMath::Tan(_eta);
    fxx[1] = y*y; // tanP**2
    fxx[2] = _tanl*_tanl; // tanL**2
    fxx[3] = AdcL;  // AdcL
  } else {
    fxx[0] = _z;
    fxx[1] = TMath::Tan(_eta);;  // tanP
    fxx[2] = _tanl;              // tanL
    fxx[3] = AdcL;               // AdcL
  }
}
//________________________________________________________________________________
void StiTpcHitErrorMDF4::calculateError(Double_t _z,  Double_t _eta, Double_t _tanl, 
					Double_t &ecross, Double_t &edip, 
					Double_t fudgeFactor, Double_t AdcL, 
					Double_t *dZ, Double_t *dX) const {
  static const Double_t hundredMicrons = 1e-2;
  static const Double_t min2Err = hundredMicrons*hundredMicrons;
  static const Double_t max2Err = 1.;
  static const Double_t scale = 1.;
  static Double_t timeP = -1;
  static Double_t padP  = -1;
  timeP = timePitch();
  padP  = padPitch();
  convert(_z, _eta, _tanl, AdcL);
  Double_t dPadSigmaSQ  = Eval(4*Field() +   0, fxx);
  Double_t dTimeSigmaSQ = Eval(4*Field() +   2, fxx);
  ecross = scale*padP *padP *dPadSigmaSQ ;
  edip   = scale*timeP*timeP*dTimeSigmaSQ;
  if (!MDF()->ConvType()) {// old conversion, sigle table for Inner and Outer
    if (StiTpcPullMDF4::instance()->nrows() == 8) {
      Double_t pulldYSQ = StiTpcPullMDF4::instance()->Eval(4*IO() + 0, _z, _eta, _tanl, AdcL);
      Double_t pulldZSQ = StiTpcPullMDF4::instance()->Eval(4*IO() + 2, _z, _eta, _tanl, AdcL);
      ecross *= pulldYSQ;
      edip   *= pulldZSQ;
    }
  } else if (pullChair()) {
      Double_t pulldYSQ = pullChair()->Eval(4*Field() +   0, fxx);
      Double_t pulldZSQ = pullChair()->Eval(4*Field() +   2, fxx);
      if (pulldYSQ > 0.5 && pulldZSQ > 0.5) {
	ecross *= pulldYSQ;
	edip   *= pulldZSQ;
      }
  }
  Int_t fail = 0;
  if (ecross< min2Err) {ecross = min2Err; fail++;}
  if (ecross> max2Err) {ecross = max2Err; fail++;}
  if (edip< min2Err)   {edip   = min2Err; fail++;} 
  if (edip> max2Err)   {edip   = max2Err; fail++;}
  if (dZ) {
    if (fail) *dZ = 0;
    else {
      Double_t dTime        = Eval(4*Field() +  3, fxx);
      if (! MDF()->ConvType()) {
	*dZ = - timeP*dTime * TMath::Sign(1., _z);
      } else {
	*dZ = - timeP*dTime;
      }
    }
  }
  if (dX) {
    if (fail) *dX = 0;
    else {
      Double_t dPad         = Eval(4*Field() +  1, fxx);
      *dX = - padP*dPad;
    }
  }
  if (fudgeFactor > 1.0) {
    ecross *= fudgeFactor;
    edip   *= fudgeFactor;
  }
  static Int_t _debug = 0;
  if (_debug) {
    cout << "z = " << _z << " eta = " << _eta << " tanl = " << _tanl << " AdcL = " << AdcL << " fudgeFactor = " << fudgeFactor
	 << ": ecross = " << ecross << " edip = " << edip;
    if (dZ) cout << " dZ = " << *dZ;
    if (dX) cout << " dX = " << *dX;
    cout << endl;
    _debug++;
  }
}
MakeChairInstance2(MDFCorrection4,StiTpcInnerHitErrorMDF4,Calibrations/tracker/TpcInnerHitErrorMDF4);
MakeChairInstance2(MDFCorrection4,StiTpcOuterHitErrorMDF4,Calibrations/tracker/TpcOuterHitErrorMDF4);
//________________________________________________________________________________
StiTpcPullMDF4 *StiTpcPullMDF4::fgInstance = 0;
//________________________________________________________________________________
StiTpcPullMDF4 *StiTpcPullMDF4::instance() {
  if (fgInstance) return fgInstance;	
  const Char_t *Pathes[2] {"Calibrations/tracker/TpcPullMDF4COL", "Calibrations/tracker/TpcPullMDF4FXT"};
  Int_t i = 0;
  if (St_beamInfoC::instance()->IsFixedTarget()) i = 1;
  St_MDFCorrection4 *table = (St_MDFCorrection4 *) StMaker::GetChain()->GetDataBase(Pathes[i]);
  assert(table);	  DEBUGTABLE(MDFCorrection4);
  fgInstance = new StiTpcPullMDF4(table);
  return fgInstance;
}
//________________________________________________________________________________
void StiTpcPullMDF4::convert(Double_t _z,  Double_t _eta, Double_t _tanl, Double_t AdcL) const {
  if (!MDF()->ConvType()) {// old conversion
    fxx[0] = 1. - TMath::Abs(_z)/207.707; // Z
    Double_t y = TMath::Tan(_eta);
    fxx[1] = y*y; // tanP**2
    fxx[2] = _tanl*_tanl; // tanL**2
    fxx[3] = AdcL;  // AdcL
  } else {
    fxx[0] = _z;
    fxx[1] = TMath::Tan(_eta);;  // tanP
    fxx[2] = _tanl;              // tanL
    fxx[3] = AdcL;               // AdcL
  }
}
//________________________________________________________________________________
void StiTpcPullMDF4::calculatePull(Double_t _z,  Double_t _eta, Double_t _tanl, Int_t io, 
				   Double_t &dYPullSQ, Double_t &dZPullSQ, Double_t AdcL) const {
  static const Double_t min2Pull = 0.25;
  static const Double_t max2Pull = 25.0;
  convert(_z, _eta, _tanl, AdcL);
  dYPullSQ = Eval(  0, fxx);
  dZPullSQ = Eval(  1, fxx);
  Int_t fail = 0;
  if (dYPullSQ< min2Pull) {dYPullSQ = min2Pull; fail++;}
  if (dYPullSQ> max2Pull) {dYPullSQ = max2Pull; fail++;}
  if (dZPullSQ< min2Pull) {dZPullSQ = min2Pull; fail++;} 
  if (dZPullSQ> max2Pull) {dZPullSQ = max2Pull; fail++;}
  static Int_t _debug = 0;
  if (_debug) {
    cout << "z = " << _z << " eta = " << _eta << " tanl = " << _tanl << " AdcL = " << AdcL 
	 << ": dYPullSQ = " << dYPullSQ << " dZPullSQ = " << dZPullSQ;
    cout << endl;
    _debug++;
  }
}
//--------------------------------------------------------------------------------
MakeChairInstance2(MDFCorrection4,StiTpcInnerPullMDF4,Calibrations/tracker/TpcInnerPullMDF4);
MakeChairInstance2(MDFCorrection4,StiTpcOuterPullMDF4,Calibrations/tracker/TpcOuterPullMDF4);
