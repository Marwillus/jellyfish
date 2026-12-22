#include "Mode1.h"
#include "../../config.h"
void Mode1::update(uint32_t) {}
ModePalette Mode1::palette() const { return {Config::ANIMATION_COLOR, Config::ANIMATION_COLOR, Config::ANIMATION_COLOR}; }
AnimationColor Mode1::headBaseColor(LampState) const { return Config::HLED_BASE_COLOR; }
void Mode1::renderColumnOn(Adafruit_NeoPixel& column,uint8_t ledLimit,uint32_t now) { _onEffect.renderColumn(column,ledLimit,now); }
AnimationColor Mode1::headPatch(uint16_t,float,const ModePalette&) const { return {0,0,0,0}; }
