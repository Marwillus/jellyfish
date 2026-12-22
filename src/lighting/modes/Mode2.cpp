#include "Mode2.h"
#include "../../config.h"
void Mode2::update(uint32_t now) { _ocean.update(now); }
ModePalette Mode2::palette() const
{
    return {{10, 235, 130, 0}, {0, 35, 255, 0}, {0, 0, 0, 100}};
}
AnimationColor Mode2::headBaseColor(LampState state) const
{
    return {Config::HLED_BASE_COLOR.r, Config::HLED_BASE_COLOR.g, Config::HLED_BASE_COLOR.b,
            state == LampState::On ? (uint8_t)0 : Config::HLED_BASE_COLOR.w};
}
void Mode2::renderColumnOn(Adafruit_NeoPixel &column, uint8_t ledLimit, uint32_t now) { _aurora.render(column, ledLimit, now, palette()); }
AnimationColor Mode2::headPatch(uint16_t pixel, float baseScale, const ModePalette &palette) const { return _ocean.headPatch(pixel, baseScale, palette); }
