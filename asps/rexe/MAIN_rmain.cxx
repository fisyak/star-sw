#include "RVersion.h"
#include "TROOT.h"
#include "TRint.h"
#if !defined(WIN32) && ROOT_VERSION_CODE >= ROOT_VERSION(6,0,0)
#include "TUnixSystem.h"
#include <dlfcn.h>
#include <map>
#include <sys/stat.h>

class StarUnixSystem : public TUnixSystem {
  using FileKey = std::pair<dev_t, ino_t>;
  using MTime   = std::pair<time_t, long>;
  std::map<FileKey, MTime> fLoaded;

  bool FileInfo(const char *m, TString &p, FileKey &id, MTime &mt) {
    p = (m ? m : "");
    struct stat st;
    if (p.IsNull() || !FindDynamicLibrary(p, kTRUE) || ::stat(p.Data(), &st)) return false;
    id = {st.st_dev, st.st_ino};
    mt = {st.st_mtim.tv_sec, st.st_mtim.tv_nsec};
    return true;
  }
public:
  int Load(const char *m, const char *e = "", Bool_t s = kFALSE) override {
    TString p; FileKey id; MTime mt;
    bool ok = FileInfo(m, p, id, mt);
    if (ok) {
      auto it = fLoaded.find(id);
      if (it != fLoaded.end() && it->second == mt) {
        if (void *h = ::dlopen(p.Data(), RTLD_LAZY | RTLD_NOLOAD)) {
          ::dlclose(h);
          return 1;
        }
        fLoaded.erase(it);
      }
    }
    int rc = TUnixSystem::Load(m, e, s);
    if (ok && rc >= 0) fLoaded[id] = mt;
    return rc;
  }
  void Unload(const char *m) override {
    TString p; FileKey id; MTime mt;
    if (FileInfo(m, p, id, mt)) fLoaded.erase(id);
    TUnixSystem::Unload(m);
  }
};
#endif
/* different compilers use different symbols for GETARG: */
int       Margc=0;  char **       Margv=NULL;   // local
int       xargc=0;  char **       xargv=NULL;   // g77
int     f77argc=0;  char **     f77argv=NULL;   // For mips Fortran
int __argc_save=0;  char ** __argv_save=NULL;   // Pgf77
/* define a uniform GETARGF function for all compilers */
extern "C" {
  int iargcf_  ()        { return Margc; }
  int getargf_ (int *k, char *args, int n) { 
    int i=0;   if (*k<Margc) i=strlen(Margv[*k]);  if (i>n) i=n;
    strncpy(args,Margv[*k],i); memset (args+i,' ',n-i); return 0;
  }
}
//______________________________________________________________________________
int main(int argcp, char **argv)
{
  static int argc = argcp;
#ifndef WIN32
   char appname[] = "Rint";
#else
   char appname[] = "Root_Rint";
#endif 

#if !defined(WIN32) && ROOT_VERSION_CODE >= ROOT_VERSION(6,0,0)
   (void)gROOT;
   delete gSystem;
   gSystem = new StarUnixSystem();
   gSystem->Init();
#endif
   TRint *theApp = new TRint(appname, &argc, argv, 0, 0);

 __argc_save=argc; __argv_save= argv; 
       xargc=argc;      xargv = argv;
   f77argc = argc;    f77argv = argv;
   Margc   = argc;     Margv  = argv;

 
   // Init Intrinsics, build all windows, and enter event loop
   theApp->Run();
 
   delete theApp;
 
   return(0);
}
