#pragma once
#include "../LampMode.h"
#include "../effects/AuroraEffect.h"
#include "../effects/OceanPatchEffect.h"
class Mode2 : public LampMode {
public:
 void update(uint32_t now) override;
 void renderColumnOn(Adafruit_NeoPixel& column,uint8_t ledLimit,uint32_t now) override;
 AnimationColor headPatch(uint16_t pixel,float baseScale,const LampLifecycle& lifecycle) const override;
private:
 AuroraEffect _aurora;
 OceanPatchEffect _ocean;
};
