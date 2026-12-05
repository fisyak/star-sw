#ifndef __StTrackSegment__
#define __StTrackSegment__
#include "Stiostream.h"
#include "AliHLTTPCCADef.h"
#ifdef CALC_DCA_ON
#include "AliHLTTPCCATrackParam.h"
class trackInSector {// Inner parameters for track segment reconstruceted in a sector;
 public:
  float                 x, y, z;  // dca
  int                   sector;
  float                 alpha;
  AliHLTTPCCATrackParam In;
  AliHLTTPCCATrackParam Out;
};
std::ostream&  operator<<(std::ostream& os, const trackInSector& v);
#endif /* CALC_DCA_ON */
#endif /* __StTrackSegment__ */
