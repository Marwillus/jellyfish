#include "Mode2.h"
void Mode2::update(uint32_t now) { _ocean.update(now); }
void Mode2::renderColumnOn(Adafruit_NeoPixel& column,uint8_t ledLimit,uint32_t now) { _aurora.render(column,ledLimit,now); }
AnimationColor Mode2::headPatch(uint16_t pixel,float baseScale,const LampLifecycle& lifecycle) const { return _ocean.headPatch(pixel,baseScale,lifecycle); }
