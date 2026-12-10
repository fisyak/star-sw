class StBFChain;        
class StMessMgr;
#if defined(__CLING__)
#include "macros/bfc.C"
#endif
void lMuDst(Int_t Last = -2, const Char_t *input = "", const Char_t *copt = "StEvent,Stu,RMuDst,picoRead,mysql,tpcDb,detDb,TFGdbOpt,CorrZ,magF,nodefault",const Char_t *tfile =  0,const Char_t *ofile =  0) {
#if !defined(__CINT__) && !defined(__CLING__)
  std::cout << "This code cannot be compiled" << std::endl;
#else
  //  std::cout << "copt\t" <<  copt << std:::endl;
  TString Chain(copt);
  TString STAR_VERSION(gSystem->Getenv("STAR_VERSION"));
  if (STAR_VERSION == ".DEV2" || STAR_VERSION.Contains("TFG")) {
    Chain += ",quiet,TMVARank"; // ,RefMult";
    //    gSystem->AddIncludePath(" -D__TFG__VERSION__");
  }
#if !defined(__CLING__)
  gROOT->LoadMacro("bfc.C");
  bfc(Last,Chain,input,ofile,tfile); 
#else
  StBFChain* chain = bfc(Last,Chain,input,ofile,tfile); 
#endif
  if (Last < 0) return;
  gSystem->Load("libEG");
#ifndef __TFG__VERSION__
  gSystem->Load("libStdEdxY2Maker");
#endif
#if 0
  gSystem->Load("libKFParticlePerformance");
  gSystem->AddIncludePath(" -I$ROOTROOT/root/tmva/test");
#endif
#endif
}
