#include "Mode1.h"
void Mode1::update(uint32_t) {}
void Mode1::renderColumnOn(Adafruit_NeoPixel& column,uint8_t ledLimit,uint32_t now) { _onEffect.renderColumn(column,ledLimit,now); }
AnimationColor Mode1::headPatch(uint16_t,float,const LampLifecycle&) const { return {0,0,0,0}; }
