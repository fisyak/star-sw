#ifndef STAR_UNIX_SYSTEM_H
#define STAR_UNIX_SYSTEM_H

#include "RVersion.h"

#if !defined(WIN32) && ROOT_VERSION_CODE >= ROOT_VERSION(6,0,0)
#include "TROOT.h"
#include "TString.h"
#include "TUnixSystem.h"
#include <dlfcn.h>
#include <map>
#include <sys/stat.h>
#include <utility>

// Prevents repeat gSystem->Load() calls on symlinked ($STAR_LIB/*.so -> obj/)
// or aliased (Foo.so / libFoo.so) STAR libraries from triggering Cling .L/.U
// transaction rollbacks in ROOT 6.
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

inline void InstallStarUnixSystem() {
  (void)gROOT;
  delete gSystem;
  gSystem = new StarUnixSystem();
  gSystem->Init();
}
#else
inline void InstallStarUnixSystem() {}
#endif

#endif // STAR_UNIX_SYSTEM_H