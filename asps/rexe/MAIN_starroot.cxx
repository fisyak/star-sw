#include "TROOT.h"
#include "TRint.h"
#include "StarUnixSystem.h"

int main(int argc, char **argv)
{
   InstallStarUnixSystem();
   TRint theApp("Rint", &argc, argv);
   theApp.Run();
   return 0;
}