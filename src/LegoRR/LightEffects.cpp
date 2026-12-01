// LightEffects.cpp : 
//

#include "../Gods98/Maths.h"
#include "../Gods98/Utils.h"

#include "Lego.h"

#include "LightEffects.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004eadd8>
__declspec(selectany) LightEffects_Globs lightGlobs = { 0 };
}


static bool _blinkEnabled = true;
static bool _fadeEnabled = true;
static bool _moveEnabled = true;

static Vector3F _initialSpotlightPos = { 0.0f, 0.0f, 0.0f };

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

#define LightEffects_ID(...) Config_ID(gameName, "LightEffects", __VA_ARGS__ )

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0044c710>

void __cdecl LegoRR::LightEffects_Initialise(Gods98::Container* rootSpotlight, Gods98::Container* rootLight,
											 real32 initialRed, real32 initialGreen, real32 initialBlue)
{
	lightGlobs.initialRGB.r = initialRed;
	lightGlobs.initialRGB.g = initialGreen;
	lightGlobs.initialRGB.b = initialBlue;
	lightGlobs.currentRGB.r = initialRed;
	lightGlobs.currentRGB.g = initialGreen;
	lightGlobs.currentRGB.b = initialBlue;
	lightGlobs.rootSpotlight = rootSpotlight;
	lightGlobs.rootLight = rootLight;
	LightEffects_ResetSpotlightColour();
}

// <LegoRR.exe @0044c760>

void __cdecl LegoRR::LightEffects_ResetSpotlightColour(void)
{
	Gods98::Container_SetColourAlpha(lightGlobs.rootSpotlight, lightGlobs.initialRGB.r,
									 lightGlobs.initialRGB.g, lightGlobs.initialRGB.b, 1.0f);
}

// <LegoRR.exe @0044c790>
void __cdecl LegoRR::LightEffects_SetDisabled(bool32 disabled)
{
	if (disabled) {
		lightGlobs.flags |= LIGHTFX_GLOB_FLAG_DISABLED;
		LightEffects_ResetSpotlightColour();
	}
	else {
		lightGlobs.flags &= ~LIGHTFX_GLOB_FLAG_DISABLED;
	}
}

// <LegoRR.exe @0044c7c0>

bool32 __cdecl LegoRR::LightEffects_Load(const Gods98::Config* config, const char* gameName)
{
	LightEffects_LoadBlink(config, gameName);
	LightEffects_LoadFade(config, gameName);
	return LightEffects_LoadMove(config, gameName);
}

// <LegoRR.exe @0044c7f0>

bool32 __cdecl LegoRR::LightEffects_LoadBlink(const Gods98::Config* config, const char* gameName)
{
	real32 redMax, greenMax, blueMax;
	char* stringParts[10];
	char* str;
	real32 maxChange;

	if (Gods98::Config_GetRGBValue(config, Gods98::Config_BuildStringID(gameName, "LightEffects", "BlinkRGBMax", 0), &redMax, &greenMax, &blueMax)) {
		if (0.0f != (maxChange = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "LightEffects", "MaxChangeAllowed", 0)) ?
									  Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "LightEffects", "MaxChangeAllowed", 0)) : "")))
			maxChange /= 255.0f;

		if (str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "LightEffects", "RandomRangeForTimeBetweenBlinks", 0))) {
			if (Gods98::Util_Tokenise(str, stringParts, ":") == 2) {
				real32 waitMin = (real32)std::atof(stringParts[0]) * STANDARD_FRAMERATE;
				real32 waitMax = (real32)std::atof(stringParts[1]) * STANDARD_FRAMERATE;
				Gods98::Mem_Free(str);
				LightEffects_SetBlink(redMax, greenMax, blueMax, maxChange, waitMin, waitMax);
				return true;
			}
			Gods98::Mem_Free(str);
		}
	}
	return false;
}

// <LegoRR.exe @0044c970>
void __cdecl LegoRR::LightEffects_SetBlink(real32 redMax, real32 greenMax, real32 blueMax,
										   real32 changeMax, real32 waitMin, real32 waitMax)
{
	lightGlobs.blinkRGBMax.r = redMax;
	lightGlobs.blinkRGBMax.g = greenMax;
	lightGlobs.blinkRGBMax.b = blueMax;
	lightGlobs.blinkChangeMax = changeMax;
	lightGlobs.blinkWaitRange.min = waitMin;
	lightGlobs.blinkWaitRange.max = waitMax;
	lightGlobs.flags |= LIGHTFX_GLOB_FLAG_HASBLINK;
}

// <LegoRR.exe @0044c9c0>

bool32 __cdecl LegoRR::LightEffects_LoadFade(const Gods98::Config* config, const char* gameName)
{
	real32 redMin, greenMin, blueMin;
	real32 redMax, greenMax, blueMax;
	real32 minTime, maxTime, minFade, maxFade;
	char* stringParts[10];
	char* str;

	if (Gods98::Config_GetRGBValue(config, Gods98::Config_BuildStringID(gameName, "LightEffects", "FadeRGBMin", 0), &redMin, &greenMin, &blueMin)) {
		if (Gods98::Config_GetRGBValue(config, Gods98::Config_BuildStringID(gameName, "LightEffects", "FadeRGBMax", 0), &redMax, &greenMax, &blueMax)) {
			if (str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "LightEffects", "RandomRangeForTimeBetweenFades", 0))) {
				if (Gods98::Util_Tokenise(str, stringParts, ":") == 2) {
					minTime = (real32)std::atof(stringParts[0]) * STANDARD_FRAMERATE;
					maxTime = (real32)std::atof(stringParts[1]) * STANDARD_FRAMERATE;
					Gods98::Mem_Free(str);
					if (str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "LightEffects", "RandomRangeForFadeTimeFade", 0))) {
						if (Gods98::Util_Tokenise(str, stringParts, ":") == 2) {
							minFade = (real32)std::atof(stringParts[0]) * STANDARD_FRAMERATE;
							maxFade = (real32)std::atof(stringParts[1]) * STANDARD_FRAMERATE;
							Gods98::Mem_Free(str);
							if (str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "LightEffects", "RandomRangeForHoldTimeOfFade", 0))) {
								if (Gods98::Util_Tokenise(str, stringParts, ":") == 2) {
									real32 minHold = (real32)std::atof(stringParts[0]) * STANDARD_FRAMERATE;
									real32 maxHold = (real32)std::atof(stringParts[1]) * STANDARD_FRAMERATE;
									Gods98::Mem_Free(str);
									LightEffects_SetFade(redMin, greenMin, blueMin, redMax, greenMax, blueMax,
														 minTime, maxTime, minFade, maxFade, minHold, maxHold);
									return true;
								}
								Gods98::Mem_Free(str);
							}
							return false;
						}
						Gods98::Mem_Free(str);
					}
					return false;
				}
				Gods98::Mem_Free(str);
			}
		}
	}
	return false;
}

// <LegoRR.exe @0044cc10>
void __cdecl LegoRR::LightEffects_SetFade(real32 redMin, real32 greenMin, real32 blueMin, real32 redMax, real32 greenMax, real32 blueMax,
										  real32 waitMin, real32 waitMax, real32 speedMin, real32 speedMax, real32 holdMin, real32 holdMax)
{
	lightGlobs.fadeRGBMin.r = redMin;
	lightGlobs.fadeRGBMin.g = greenMin;
	lightGlobs.fadeRGBMin.b = blueMin;
	lightGlobs.fadeRGBMax.r = redMax;
	lightGlobs.fadeRGBMax.g = greenMax;
	lightGlobs.fadeRGBMax.b = blueMax;
	lightGlobs.fadeWaitRange.min = waitMin;
	lightGlobs.fadeWaitRange.max = waitMax;
	lightGlobs.fadeSpeedRange.min = speedMin;
	lightGlobs.fadeSpeedRange.max = speedMax;
	lightGlobs.fadeHoldRange.min = holdMin;
	lightGlobs.fadeHoldRange.max = holdMax;
	lightGlobs.flags |= LIGHTFX_GLOB_FLAG_HASFADE;
}

// <LegoRR.exe @0044cca0>

bool32 __cdecl LegoRR::LightEffects_LoadMove(const Gods98::Config* config, const char* gameName)
{
	real32 minTime, maxTime, minSpeed, maxSpeed, minDist, maxDist;
	real32 limitX;
	char* stringParts[10];
	char* str;

	if (str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "LightEffects", "RandomRangeForTimeBetweenMoves", 0))) {
		if (Gods98::Util_Tokenise(str, stringParts, ":") == 2) {
			minTime = (real32)std::atof(stringParts[0]) * STANDARD_FRAMERATE;
			maxTime = (real32)std::atof(stringParts[1]) * STANDARD_FRAMERATE;
			Gods98::Mem_Free(str);
			if (str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "LightEffects", "RandomRangeForSpeedOfMove", 0))) {
				if (Gods98::Util_Tokenise(str, stringParts, ":") == 2) {
					minSpeed = (real32)std::atof(stringParts[0]) * STANDARD_FRAMERATE;
					maxSpeed = (real32)std::atof(stringParts[1]) * STANDARD_FRAMERATE;
					Gods98::Mem_Free(str);
					if (str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "LightEffects", "RandomRangeForDistOfMove", 0))) {
						if (Gods98::Util_Tokenise(str, stringParts, ":") == 2) {
							minDist = (real32)std::atof(stringParts[0]);
							maxDist = (real32)std::atof(stringParts[1]);
							Gods98::Mem_Free(str);
							if (str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "LightEffects", "MoveLimit", 0))) {
								if (Gods98::Util_Tokenise(str, stringParts, ":") == 3) {
									limitX = (real32)std::atof(stringParts[0]);
									real32 limitY = (real32)std::atof(stringParts[1]);
									real32 limitZ = (real32)std::atof(stringParts[2]);
									Gods98::Mem_Free(str);
									LightEffects_SetMove(minTime, maxTime, minSpeed, maxSpeed, minDist, maxDist, limitX, limitY, limitZ);
									return true;
								}
								Gods98::Mem_Free(str);
							}
							return false;
						}
						Gods98::Mem_Free(str);
					}
					return false;
				}
				Gods98::Mem_Free(str);
			}
			return false;
		}
		Gods98::Mem_Free(str);
	}
	return false;
}

// <LegoRR.exe @0044cef0>
void __cdecl LegoRR::LightEffects_SetMove(real32 waitMin, real32 waitMax, real32 speedMin, real32 speedMax,
										  real32 distMin, real32 distMax, real32 limitX, real32 limitY, real32 limitZ)
{
	lightGlobs.moveWaitRange.min = waitMin;
	lightGlobs.moveWaitRange.max = waitMax;
	lightGlobs.moveSpeedRange.min = speedMin;
	lightGlobs.moveSpeedRange.max = speedMax;
	lightGlobs.moveDistRange.min = distMin;
	lightGlobs.moveDistRange.max = distMax;
	Gods98::Container_GetPosition(lightGlobs.rootSpotlight, lightGlobs.rootLight, &lightGlobs.movePosition);
	lightGlobs.moveLimit.x = limitX;
	lightGlobs.moveLimit.y = limitY;
	lightGlobs.moveLimit.z = limitZ;
	lightGlobs.flags |= LIGHTFX_GLOB_FLAG_HASMOVE;
}

// <LegoRR.exe @0044cf70>

void __cdecl LegoRR::LightEffects_InvalidatePosition(void)
{
	Gods98::Container_GetPosition(lightGlobs.rootSpotlight, lightGlobs.rootLight, &lightGlobs.movePosition);
	lightGlobs.flags &= ~LIGHTFX_GLOB_FLAG_MOVING;
}

// <LegoRR.exe @0044cfa0>
void __cdecl LegoRR::LightEffects_Update(real32 elapsed)
{
	if (!(lightGlobs.flags & LIGHTFX_GLOB_FLAG_DISABLED) && lightGlobs.rootSpotlight != nullptr) {
		LightEffects_UpdateBlink(elapsed);
		LightEffects_UpdateFade(elapsed);
		LightEffects_UpdateMove(elapsed);
		LightEffects_UpdateDimmer(elapsed);
		LightEffects_UpdateSpotlightColour();
	}
}

// <LegoRR.exe @0044cff0>

void __cdecl LegoRR::LightEffects_UpdateSpotlightColour(void)
{
	real32 r = lightGlobs.currentRGB.r;
	real32 g = lightGlobs.currentRGB.g;
	real32 b = lightGlobs.currentRGB.b;

	if (r < 0.0f) r = 0.0f;
	if (r > 1.0f) r = 1.0f;
	if (g < 0.0f) g = 0.0f;
	if (g > 1.0f) g = 1.0f;
	if (b < 0.0f) b = 0.0f;
	if (b > 1.0f) b = 1.0f;

	Gods98::Container_SetColourAlpha(lightGlobs.rootSpotlight, r, g, b, 1.0f);
}

// <LegoRR.exe @0044d0d0>

void __cdecl LegoRR::LightEffects_UpdateBlink(real32 elapsed)
{
	bool32 ok = false;
	real32 newChange;
	real32 r, g, b;

	if (!(lightGlobs.flags & LIGHTFX_GLOB_FLAG_HASBLINK))
		return;

	lightGlobs.blinkWait -= elapsed;
	if (lightGlobs.blinkWait > 0.0f)
		return;

	lightGlobs.blinkWait = Gods98::Maths_RandRange(lightGlobs.blinkWaitRange.min,
												   lightGlobs.blinkWaitRange.max);

	real32 value = ((sint32)Gods98::Maths_Rand() % 1000) * 0.001f;

	r = (lightGlobs.blinkRGBMax.r + lightGlobs.blinkRGBMax.r) * value - lightGlobs.blinkRGBMax.r;
	g = (lightGlobs.blinkRGBMax.g + lightGlobs.blinkRGBMax.g) * value - lightGlobs.blinkRGBMax.g;
	newChange = r + lightGlobs.blinkChange;
	b = (lightGlobs.blinkRGBMax.b + lightGlobs.blinkRGBMax.b) * value - lightGlobs.blinkRGBMax.b;

	real32 absChange = (real32)fabs(newChange);
	if (absChange >= lightGlobs.blinkChangeMax) {
		LightEffects_FlipSign(&r);
		LightEffects_FlipSign(&g);
		LightEffects_FlipSign(&b);
		newChange = r + lightGlobs.blinkChange;
		real32 absChange2 = (real32)fabs(newChange);
		if (absChange2 >= lightGlobs.blinkChangeMax)
			goto done;
	}
	ok = true;
done:
	if (!ok)
		return;

	lightGlobs.currentRGB.r = r + lightGlobs.currentRGB.r;
	lightGlobs.blinkChange = newChange;
	lightGlobs.currentRGB.g = g + lightGlobs.currentRGB.g;
	lightGlobs.currentRGB.b = b + lightGlobs.currentRGB.b;
}

// <LegoRR.exe @0044d250>
void __cdecl LegoRR::LightEffects_FlipSign(IN OUT real32* value)
{

	if (*value < 0.0f) {
		*value = *value * -1.0f;
		return;
	}
	*value = -*value;

}

// <LegoRR.exe @0044d280>
void __cdecl LegoRR::LightEffects_UpdateFade(real32 elapsed)
{

	// Stock body: Maths helpers expanded per channel (sibling of the matched UpdateBlink
	// vanilla body); fading states are tested before the start state.
	if (!(lightGlobs.flags & LIGHTFX_GLOB_FLAG_HASFADE))
		return;

	if (lightGlobs.flags & LIGHTFX_GLOB_FLAG_FADING) {
		if (lightGlobs.flags & LIGHTFX_GLOB_FLAG_FADE_FORWARD) {
			real32 r = elapsed * lightGlobs.fadeSpeedRGB.r;
			real32 g = elapsed * lightGlobs.fadeSpeedRGB.g;
			real32 b = elapsed * lightGlobs.fadeSpeedRGB.b;
			lightGlobs.currentRGB.r += r;
			lightGlobs.currentRGB.g += g;
			lightGlobs.currentRGB.b += b;
			lightGlobs.fadePosRGB.r += r;
			lightGlobs.fadePosRGB.g += g;
			lightGlobs.fadePosRGB.b += b;
			if (r >= 0.0f) {
				if (lightGlobs.fadePosRGB.r >= lightGlobs.fadeDestRGB.r) {
					lightGlobs.currentRGB.r -= lightGlobs.fadePosRGB.r - lightGlobs.fadeDestRGB.r;
					lightGlobs.currentRGB.g -= lightGlobs.fadePosRGB.g - lightGlobs.fadeDestRGB.g;
					lightGlobs.currentRGB.b -= lightGlobs.fadePosRGB.b - lightGlobs.fadeDestRGB.b;
					lightGlobs.flags &= ~LIGHTFX_GLOB_FLAG_FADE_FORWARD;
				}
			}
			else {
				if (lightGlobs.fadePosRGB.r <= lightGlobs.fadeDestRGB.r) {
					lightGlobs.currentRGB.r += lightGlobs.fadeDestRGB.r - lightGlobs.fadePosRGB.r;
					lightGlobs.currentRGB.g += lightGlobs.fadeDestRGB.g - lightGlobs.fadePosRGB.g;
					lightGlobs.currentRGB.b += lightGlobs.fadeDestRGB.b - lightGlobs.fadePosRGB.b;
					lightGlobs.flags &= ~LIGHTFX_GLOB_FLAG_FADE_FORWARD;
				}
			}
		}
		else if (lightGlobs.flags & LIGHTFX_GLOB_FLAG_FADE_REVERSE) {
			real32 r = elapsed * lightGlobs.fadeSpeedRGB.r;
			real32 g = elapsed * lightGlobs.fadeSpeedRGB.g;
			real32 b = elapsed * lightGlobs.fadeSpeedRGB.b;
			lightGlobs.currentRGB.r -= r;
			lightGlobs.currentRGB.g -= g;
			lightGlobs.currentRGB.b -= b;
			lightGlobs.fadePosRGB.r -= r;
			lightGlobs.fadePosRGB.g -= g;
			lightGlobs.fadePosRGB.b -= b;
			if (r >= 0.0f) {
				if (lightGlobs.fadePosRGB.r <= 0.0f) {
					lightGlobs.currentRGB.r -= lightGlobs.fadePosRGB.r;
					lightGlobs.currentRGB.g -= lightGlobs.fadePosRGB.g;
					lightGlobs.currentRGB.b -= lightGlobs.fadePosRGB.b;
					lightGlobs.flags &= ~(LIGHTFX_GLOB_FLAG_FADE_REVERSE|LIGHTFX_GLOB_FLAG_FADING);
				}
			}
			else {
				if (lightGlobs.fadePosRGB.r >= 0.0f) {
					lightGlobs.currentRGB.r -= lightGlobs.fadePosRGB.r;
					lightGlobs.currentRGB.g -= lightGlobs.fadePosRGB.g;
					lightGlobs.currentRGB.b -= lightGlobs.fadePosRGB.b;
					lightGlobs.flags &= ~(LIGHTFX_GLOB_FLAG_FADE_REVERSE|LIGHTFX_GLOB_FLAG_FADING);
				}
			}
		}
		else {
			lightGlobs.fadeHold -= elapsed;
			if (lightGlobs.fadeHold > 0.0f)
				return;
			LightEffects_RandomizeFadeSpeedRGB();
			lightGlobs.fadePosRGB = lightGlobs.fadeDestRGB;
			lightGlobs.flags |= LIGHTFX_GLOB_FLAG_FADE_REVERSE;
		}
	}
	else {
		lightGlobs.fadeWait -= elapsed;
		if (lightGlobs.fadeWait > 0.0f)
			return;

		lightGlobs.fadeWait = Gods98::Maths_RandRange(lightGlobs.fadeWaitRange.min, lightGlobs.fadeWaitRange.max);
		lightGlobs.fadeHold = Gods98::Maths_RandRange(lightGlobs.fadeHoldRange.min, lightGlobs.fadeHoldRange.max);

		real32 value = ((sint32)Gods98::Maths_Rand() % 1000) * 0.001f;

		lightGlobs.fadePosRGB.r = 0.0f;
		lightGlobs.fadePosRGB.g = 0.0f;
		lightGlobs.fadePosRGB.b = 0.0f;

		real32 dr = (real32)fabs(lightGlobs.fadeRGBMax.r - lightGlobs.fadeRGBMin.r) * value;
		real32 dg = (real32)fabs(lightGlobs.fadeRGBMax.g - lightGlobs.fadeRGBMin.g) * value;
		real32 db = (real32)fabs(lightGlobs.fadeRGBMax.b - lightGlobs.fadeRGBMin.b) * value;
		lightGlobs.fadeDestRGB.r = dr + lightGlobs.fadeRGBMin.r;
		lightGlobs.fadeDestRGB.g = dg + lightGlobs.fadeRGBMin.g;
		lightGlobs.fadeDestRGB.b = db + lightGlobs.fadeRGBMin.b;

		LightEffects_RandomizeFadeSpeedRGB();
		lightGlobs.flags |= (LIGHTFX_GLOB_FLAG_FADE_FORWARD|LIGHTFX_GLOB_FLAG_FADING);
	}

}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::LightEffects_RandomizeFadeSpeedRGB(void)
{
	real32 value = Gods98::Maths_RandRange(lightGlobs.fadeSpeedRange.min,
										   lightGlobs.fadeSpeedRange.max);

	lightGlobs.fadeSpeedRGB.r = lightGlobs.fadeDestRGB.r / value;
	lightGlobs.fadeSpeedRGB.g = lightGlobs.fadeDestRGB.g / value;
	lightGlobs.fadeSpeedRGB.b = lightGlobs.fadeDestRGB.b / value;

}

// <LegoRR.exe @0044d760>

void __cdecl LegoRR::LightEffects_UpdateMove(real32 elapsed)
{
	bool32 ok = false;
	Vector3F newPos;
	Vector3F lastPos;

	if (!(lightGlobs.flags & LIGHTFX_GLOB_FLAG_HASMOVE))
		return;

	if (lightGlobs.flags & LIGHTFX_GLOB_FLAG_MOVING) {
		Gods98::Container_GetPosition(lightGlobs.rootSpotlight, lightGlobs.rootLight, &lastPos);
		Gods98::Maths_Vector3DAdd(&newPos, &lastPos, &lightGlobs.moveVector);
		if (LightEffects_CheckMoveLimit(&newPos)) {
			ok = true;
		}
		else {
			Gods98::Maths_Vector3DSubtract(&newPos, &lastPos, &lightGlobs.moveVector);
			if (LightEffects_CheckMoveLimit(&newPos)) ok = true;
		}

		if (ok) {
			Gods98::Container_SetPosition(lightGlobs.rootSpotlight, lightGlobs.rootLight, newPos.x, newPos.y, newPos.z);
			lightGlobs.moveDist -= lightGlobs.moveSpeed;
			if (lightGlobs.moveDist <= 0.0f) {
				lightGlobs.flags &= ~LIGHTFX_GLOB_FLAG_MOVING;
			}
		}
		else {
			lightGlobs.flags &= ~LIGHTFX_GLOB_FLAG_MOVING;
		}
	}
	else {
		lightGlobs.moveWait -= elapsed;
		if (lightGlobs.moveWait <= 0.0f) {
			lightGlobs.moveWait = Gods98::Maths_RandRange(lightGlobs.moveWaitRange.min, lightGlobs.moveWaitRange.max);
			lightGlobs.moveSpeed = Gods98::Maths_RandRange(lightGlobs.moveSpeedRange.min, lightGlobs.moveSpeedRange.max);
			lightGlobs.moveDist = Gods98::Maths_RandRange(lightGlobs.moveDistRange.min, lightGlobs.moveDistRange.max);
			Gods98::Maths_Vector3DRandom(&lightGlobs.moveVector);
			Gods98::Maths_Vector3DNormalize(&lightGlobs.moveVector);
			Gods98::Maths_Vector3DScale(&lightGlobs.moveVector, &lightGlobs.moveVector, lightGlobs.moveSpeed);
			lightGlobs.flags |= LIGHTFX_GLOB_FLAG_MOVING;
		}
	}
}

// <LegoRR.exe @0044d9a0>
bool32 __cdecl LegoRR::LightEffects_CheckMoveLimit(const Vector3F* vector)
{

	Vector3F diff;
	Gods98::Maths_Vector3DSubtract(&diff, vector, &lightGlobs.movePosition);

	if ((real32)std::fabs(diff.x) > lightGlobs.moveLimit.x)
		return false;
	if ((real32)std::fabs(diff.y) > lightGlobs.moveLimit.y)
		return false;
	if ((real32)std::fabs(diff.z) > lightGlobs.moveLimit.z)
		return false;

	return true;

}

// <LegoRR.exe: no separate copy>

void __cdecl LegoRR::LightEffects_SetDimmerMode(bool32 isDimoutMode)
{
	if (isDimoutMode) {
		lightGlobs.flags &= ~LIGHTFX_GLOB_FLAG_DIMIN_DONE;
		lightGlobs.flags |= LIGHTFX_GLOB_FLAG_DIMOUT;
		return;
	}
	lightGlobs.flags &= ~LIGHTFX_GLOB_FLAG_DIMOUT;
	lightGlobs.flags &= ~LIGHTFX_GLOB_FLAG_DIMOUT_DONE;
}

// <LegoRR.exe @0044da50>

void __cdecl LegoRR::LightEffects_UpdateDimmer(real32 elapsed)
{
	if (lightGlobs.flags & LIGHTFX_GLOB_FLAG_DIMOUT) {
		// Dim-out mode.
		if (lightGlobs.flags & LIGHTFX_GLOB_FLAG_DIMOUT_DONE) {
			lightGlobs.currentRGB.r = 0.0f;
			lightGlobs.currentRGB.g = 0.0f;
			lightGlobs.currentRGB.b = 0.0f;
			return;
		}
		// Perform dimout calculation
				lightGlobs.currentRGB.r = lightGlobs.currentRGB.r - elapsed * 0.1f;
		lightGlobs.currentRGB.g = lightGlobs.currentRGB.g - elapsed * 0.1f;
		lightGlobs.currentRGB.b = lightGlobs.currentRGB.b - elapsed * 0.1f;

		if (lightGlobs.currentRGB.r <= 0.0f) {
			lightGlobs.currentRGB.r = 0.0f;

			lightGlobs.flags |= LIGHTFX_GLOB_FLAG_DIMOUT_DONE;
		}
		return;
	}
	// Dim-in mode.
	if (!(lightGlobs.flags & LIGHTFX_GLOB_FLAG_DIMIN_DONE)) {
		// Perform dimin calculation
		const real32 diminAmount = (elapsed * 0.1f);
		lightGlobs.currentRGB.r += diminAmount;
		lightGlobs.currentRGB.g += diminAmount;
		lightGlobs.currentRGB.b += diminAmount;

		if (lightGlobs.currentRGB.r >= lightGlobs.initialRGB.r) {
			lightGlobs.currentRGB.r = lightGlobs.initialRGB.b;

			lightGlobs.flags |= LIGHTFX_GLOB_FLAG_DIMIN_DONE;
		}
	}
}

#pragma endregion
