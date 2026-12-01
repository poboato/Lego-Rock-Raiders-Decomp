// Camera.cpp : 
//

#include "../Gods98/Errors.h"
#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Containers.h"
#include "../Gods98/Viewports.h"

#include "LegoObject.h"
#include "Lego.h"

#include "Map3D.h"

#include "LegoCamera.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @005560a0>
__declspec(selectany) Camera_Globs cameraGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

namespace LegoRR {
void* __cdecl Mem_AllocStock(uint32 size);
void __cdecl free2(void* ptr);
}

// <LegoRR.exe @00435b20>
LegoRR::LegoCamera* __cdecl LegoRR::Camera_Create(Gods98::Container* contRoot, LegoCamera_Type camType)
{
	LegoCamera* cam = (LegoCamera*)LegoRR::Mem_AllocStock(sizeof(LegoCamera));
	if (cam != nullptr) {
		cam->type = camType;
		cam->trackObj = nullptr;
		cam->trackRadarZoom = 0.0f;
		cam->trackRadarZoomSpeed = 0.0f;
		*(uint8*)&cam->flags = 0;
		cam->rotation = 0.0f;
		cam->tilt = 0.0f;
		cam->zoom = 200.0f;
		cam->trackFPCameraFrame = 0;
		cam->moveVector.x = 0.0f;
		cam->moveVector.y = 0.0f;
		cam->moveVector.z = 0.0f;
		cam->moveSpeed = 0.0f;
		cam->shakeTimer = 0.0f;
		cam->shakeDuration = 0.0f;
		cam->shakeIntensity = 0.0f;
		cam->shakeVector.z = 0.0f;
		cam->shakeVector.y = 0.0f;
		cam->shakeVector.x = 0.0f;

		if ((cam->contCam = Gods98::Container_Create(nullptr)) != nullptr) {
			Gods98::Container_SetPosition(cam->contCam, nullptr, 0.0f, 0.0f, -cam->zoom);
			Gods98::Container_SetOrientation(cam->contCam, nullptr, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);

			if (camType != LegoCamera_Type::LegoCamera_FP) {
				if ((cam->cont2 = Gods98::Container_Create(contRoot)) != nullptr) {
					if ((cam->cont3 = Gods98::Container_Create(contRoot)) != nullptr) {
						if ((cam->cont4 = Gods98::Container_Create(cam->cont2)) != nullptr) {

							if (camType == LegoCamera_Type::LegoCamera_Top) {

								if ((cam->contListener = Gods98::Container_Create(cam->cont4)) != nullptr) {
									Gods98::Container_SetPosition(cam->contListener, nullptr, 0.0f, 0.0f, -80.0f);
								}
							}

							Gods98::Container_SetParent(cam->contCam, cam->cont4);
							return cam;
						}
						Gods98::Container_Remove(cam->cont3);
					}
					Gods98::Container_Remove(cam->cont2);
				}
				Gods98::Container_Remove(cam->contCam);
			} else {
				Gods98::Container_SetParent(cam->contCam, contRoot);
				return cam;
			}
		}
		LegoRR::free2(cam);
	}
	return nullptr;
}

// NO LONGER USED FOR INTEROP HOOK.
// <LegoRR.exe @00435d91>

#pragma optimize("", off)
void __cdecl LegoRR::Camera_EnableFreeMovement(LegoCamera* cam, bool32 on)
{
	if (on) {
		*(uint8*)&cam->flags |= (uint8)CameraFlags::CAMERA_FLAG_FREEMOVEMENT;
	}
	else {
		*(uint8*)&cam->flags &= (uint8)~CameraFlags::CAMERA_FLAG_FREEMOVEMENT;
	}
}
#pragma optimize("", on)

// <LegoRR.exe @00435dc8>
void __cdecl LegoRR::Camera_Free(LegoCamera* cam)
{
	Gods98::Container_Remove(cam->contCam);
	if (cam->type != LegoCamera_Type::LegoCamera_FP) {
		Gods98::Container_Remove(cam->cont2);
		Gods98::Container_Remove(cam->cont4);

		// I think cam->cont3 and cam->contListener don't need to be removed,
		// since they're always parented to one of the containers removed above(?)
	}
	LegoRR::free2(cam);
}

// <LegoRR.exe @00435e0e>
void __cdecl LegoRR::Camera_InitCameraMovements(real32 maxSpeed, real32 deceleration, real32 acceleration, sint32 mouseScrollIndent)
{
	cameraGlobs.maxSpeed = maxSpeed;
	cameraGlobs.deceleration = deceleration;
	cameraGlobs.acceleration = acceleration;
	cameraGlobs.mouseScrollIndent = mouseScrollIndent;
}

// <LegoRR.exe @00435e35>
void __cdecl LegoRR::Camera_CopyFPPositionOrientation(LegoCamera* dstCamera, LegoCamera* srcCamera)
{
	if (dstCamera->type == LegoCamera_Type::LegoCamera_FP) {
		Vector3F vectors[3]; // pos, dir, up
		Gods98::Container_GetPosition(srcCamera->contCam, nullptr, &vectors[0]);
		Gods98::Container_GetOrientation(srcCamera->contCam, nullptr, &vectors[1], &vectors[2]);

		Gods98::Container_SetPosition(dstCamera->contCam, nullptr, vectors[0].x, vectors[0].y, vectors[0].z);
		Gods98::Container_SetOrientation(dstCamera->contCam, nullptr, vectors[1].x, vectors[1].y, vectors[1].z, vectors[2].x, vectors[2].y, vectors[2].z);
	}
}

// <LegoRR.exe @00435ebb>
void __cdecl LegoRR::Camera_TrackObject(LegoCamera* cam, LegoObject* liveObj, real32 trackZoomSpeed, real32 trackZoom, real32 trackTilt, real32 trackRotationSpeed)
{
	cam->trackObj = liveObj;
	cam->trackRadarZoomSpeed = trackZoomSpeed;
	cam->trackRadarZoom = trackZoom;
	Camera_SetTilt(cam, trackTilt);
	cam->trackRadarRotationSpeed = trackRotationSpeed;
}

// <LegoRR.exe @00435ef4>
void __cdecl LegoRR::Camera_SetFPObject(LegoCamera* cam, LegoObject* liveObj, sint32 cameraFrame)
{
	cam->trackObj = liveObj;
	cam->trackFPCameraFrame = cameraFrame;
}

// <LegoRR.exe @00435f0b>
sint32 __cdecl LegoRR::Camera_GetFPCameraFrame(LegoCamera* cam)
{
	return cam->trackFPCameraFrame;
}

// <LegoRR.exe @00435f16>
void __cdecl LegoRR::Camera_StopMovement(LegoCamera* cam)
{
	cam->moveSpeed = 0.0f;
}

// <LegoRR.exe @00435f28>
sint32 __cdecl LegoRR::Camera_GetMouseScrollIndent(void)
{
	return cameraGlobs.mouseScrollIndent;
}

// <LegoRR.exe @00435f32>
void __cdecl LegoRR::Camera_Shake(LegoCamera* cam, real32 intensity, real32 duration)
{
	cam->shakeIntensity = intensity;
	cam->shakeDuration = duration;
	cam->shakeTimer = 0.0f;
}

// <LegoRR.exe: address not established>



namespace Gods98 {
real32 __cdecl noinline(Maths_Vector3DModulus)(const Vector3F* v);
real32 __cdecl noinline(Maths_Vector3DDistance)(const Vector3F* a, const Vector3F* b);
real32 __cdecl noinline(Maths_Vector3DDotProduct)(const Vector3F* a, const Vector3F* b);
}

void __cdecl LegoRR::Camera_Update(LegoCamera* cam, Lego_Level* level, real32 elapsedAbs, real32 elapsedGame)
{
	// VC5 (/Od) lays locals out in name-hash order, scope by scope.
	real32 top_zDist;
	real32 top_zTerrain;
	Vector3F top_camPos;
	Vector3F top_dir;
	Vector3F top_axisUp;
	uint32 gridY;
	uint32 gridX;
	{
	Vector3F fp_vecObjPosition;
	Vector3F fp_vecObjDirection;
	real32 fp_dotProduct;
	Vector3F fp_vecCont1Pos;
	Vector3F fp_vecCont1Dir;
	real32 fp_distPos;
	real32 fp_moveScale;
	{
	real32 shake_force;
	real32 shake_random;
	real32 radar_totalDist;
	real32 radar_prevZoom;
	Vector3F radar_nowCamPos;
	Vector3F radar_vecForward;
	Vector3F radar_vecAway;
	real32 radar_zoomTravel;
	Vector3F radar_vecPivotPos;
	Vector3F radar_vecObjDir;
	Vector3F radar_vecCont1Pos;
	real32 radar_remaining;
	real32 radar_ratio;
	real32 radar_deltaDist;
	real32 radar_moveSpeed;
	Vector3F radar_vecObjectPos;
	Gods98::Container* radar_cont;
	// Remove current shake translation
	Gods98::Container_AddTranslation(cam->contCam, Gods98::Container_Combine::Before, -cam->shakeVector.x, -cam->shakeVector.y, -cam->shakeVector.z);

	if (cam->type == LegoCamera_Type::LegoCamera_Top) {
		Gods98::noinline(Maths_Vector3DScale)(&cam->moveVector, &cam->moveVector, cameraGlobs.deceleration);

		Gods98::Container_AddTranslation(cam->cont2, Gods98::Container_Combine::After, cam->moveVector.x, cam->moveVector.y, cam->moveVector.z);
		Gods98::Container_GetPosition(cam->cont2, nullptr, &top_camPos);
		Gods98::Container_GetOrientation(cam->cont2, nullptr, &top_dir, &top_axisUp);

		if (Map3D_WorldToBlockPos_NoZ(level->map, top_camPos.x, top_camPos.y, (sint32*)&gridX, (sint32*)&gridY)) {
			if ((gridX < (uint32)cameraGlobs.mouseScrollIndent) ||
				(gridX >= (uint32)(level->map->blockWidth - cameraGlobs.mouseScrollIndent)))
			{
				Gods98::Container_AddTranslation(cam->cont2, Gods98::Container_Combine::After, -cam->moveVector.x, 0.0f, 0.0f);
			}
			if ((gridY < (uint32)cameraGlobs.mouseScrollIndent) ||
				(gridY >= (uint32)(level->map->blockHeight - cameraGlobs.mouseScrollIndent)))
			{
				Gods98::Container_AddTranslation(cam->cont2, Gods98::Container_Combine::After, 0.0f, -cam->moveVector.y, 0.0f);
			}
			Gods98::Container_SetPosition(cam->cont3, nullptr, top_camPos.x, top_camPos.y, (real32)(Map3D_GetWorldZ(level->map, top_camPos.x, top_camPos.y)));
			Gods98::Container_SetOrientation(cam->cont3, nullptr, top_axisUp.x, top_axisUp.y, 0.0f, 0.0f, 0.0f, -1.0f);

			top_zTerrain = -Map3D_GetWorldZ_RawHeight(noinline(Lego_GetMap)(), top_camPos.x, top_camPos.y);
			top_zDist = cam->zoom + top_zTerrain;
			Gods98::Container_SetPosition(cam->contCam, cam->cont4, 0.0f, 0.0f, -top_zDist);
		}
		else {
			Gods98::Container_AddTranslation(cam->cont2, Gods98::Container_Combine::After, -cam->moveVector.x, -cam->moveVector.y, -cam->moveVector.z);
		}
	}
	else if (cam->type == LegoCamera_Type::LegoCamera_FP) {
		if (cam->trackObj != nullptr && elapsedAbs != 0.0f) {
			Gods98::Container_GetPosition(cam->contCam, nullptr, &fp_vecCont1Pos);
			Gods98::Container_GetOrientation(cam->contCam, nullptr, &fp_vecCont1Dir, &fp_vecObjDirection);

			LegoObject_FP_GetPositionAndHeading(cam->trackObj, cam->trackFPCameraFrame, &fp_vecObjPosition, &fp_vecObjDirection);

			// The original tests and sets the flag as a byte.
			if (!(*(uint8*)&cam->flags & 0x10) ||
				(fp_distPos = Gods98::noinline(Maths_Vector3DDistance)(&fp_vecObjPosition, &fp_vecCont1Pos)) > 100.0f ||
				(fp_dotProduct = Gods98::noinline(Maths_Vector3DDotProduct)(&fp_vecObjDirection, &fp_vecCont1Dir)) < 0.0f)
			{
				fp_vecCont1Pos = fp_vecObjPosition;
				fp_vecCont1Dir = fp_vecObjDirection;
			}

			fp_moveScale = (1.0f / elapsedAbs) * 4.0f;

			Gods98::noinline(Maths_Vector3DNormalize)(&fp_vecCont1Dir);
			Gods98::noinline(Maths_Vector3DNormalize)(&fp_vecObjDirection);
			Gods98::noinline(Maths_Vector3DScale)(&fp_vecCont1Dir, &fp_vecCont1Dir, fp_moveScale);
			Gods98::noinline(Maths_Vector3DAdd)(&fp_vecObjDirection, &fp_vecObjDirection, &fp_vecCont1Dir);
			Gods98::noinline(Maths_Vector3DScale)(&fp_vecCont1Pos, &fp_vecCont1Pos, fp_moveScale);
			Gods98::noinline(Maths_Vector3DAdd)(&fp_vecObjPosition, &fp_vecObjPosition, &fp_vecCont1Pos);
			Gods98::noinline(Maths_Vector3DScale)(&fp_vecObjPosition, &fp_vecObjPosition, 1.0f / (1.0f + fp_moveScale));

			if (fp_distPos > 0.01) {
				Gods98::Container_SetPosition(cam->contCam, nullptr, fp_vecObjPosition.x, fp_vecObjPosition.y, fp_vecObjPosition.z);
			}
			if (fp_dotProduct < 0.99999) {
				Gods98::Container_SetOrientation(cam->contCam, nullptr, fp_vecObjDirection.x, fp_vecObjDirection.y, fp_vecObjDirection.z, 0.0f, 0.0f, -1.0f);
			}

			*(uint8*)&cam->flags |= 0x10; // CAMERA_FLAG_FPSETUP
		}
	}
	else if (cam->type == LegoCamera_Type::LegoCamera_Radar) {
		if (cam->trackObj != nullptr) {
			radar_cont = LegoObject_GetActivityContainer(cam->trackObj);
			if (radar_cont != nullptr) {
				radar_moveSpeed = cam->trackRadarZoomSpeed * elapsedGame;
				Lego_SetRadarNoTrackObject(false);

				Gods98::Container_GetPosition(cam->contCam, nullptr, &radar_vecCont1Pos);
				Gods98::Container_GetPosition(radar_cont, nullptr, &radar_vecObjectPos);

				radar_vecObjectPos.z -= cam->trackRadarZoom / 10.0f;
				radar_prevZoom = cam->zoom;
				cam->zoom = cam->trackRadarZoom;

				Gods98::Container_SetPosition(cam->contCam, cam->cont4, 0.0f, 0.0f, -cam->zoom);

				Gods98::Container_GetPosition(cam->cont2, nullptr, &radar_vecPivotPos);
				Gods98::Container_SetPosition(cam->cont2, nullptr, radar_vecObjectPos.x, radar_vecObjectPos.y, radar_vecObjectPos.z);

				Gods98::Container_GetPosition(cam->contCam, nullptr, &radar_nowCamPos);

				Gods98::noinline(Maths_Vector3DSubtract)(&radar_vecAway, &radar_nowCamPos, &radar_vecCont1Pos);

				if ((radar_deltaDist = Gods98::noinline(Maths_Vector3DModulus)(&radar_vecAway)) > radar_moveSpeed &&
					radar_deltaDist < 120.0f)
				{
					radar_ratio = radar_deltaDist / radar_moveSpeed;
					Gods98::Container_GetOrientation(radar_cont, nullptr, &radar_vecObjDir, nullptr);

					Gods98::noinline(Maths_Vector3DScale)(&radar_vecForward, &radar_vecObjDir, radar_ratio);
					Gods98::noinline(Maths_Vector3DAdd)(&radar_vecObjectPos, &radar_vecObjectPos, &radar_vecForward);

					Gods98::noinline(Maths_Vector3DSubtract)(&radar_vecAway, &radar_vecObjectPos, &radar_vecPivotPos);
					radar_remaining = Gods98::noinline(Maths_Vector3DModulus)(&radar_vecAway);

					radar_zoomTravel = (real32)std::fabs(cam->trackRadarZoom - radar_prevZoom);
					radar_totalDist = radar_remaining + radar_zoomTravel;

					Gods98::noinline(Maths_Vector3DNormalize)(&radar_vecAway);
					Gods98::noinline(Maths_Vector3DScale)(&radar_vecAway, &radar_vecAway, (radar_remaining / radar_totalDist) * radar_moveSpeed);
					Gods98::noinline(Maths_Vector3DAdd)(&radar_vecPivotPos, &radar_vecPivotPos, &radar_vecAway);

					Gods98::Container_SetPosition(cam->cont2, nullptr, radar_vecPivotPos.x, radar_vecPivotPos.y, radar_vecPivotPos.z);

					if (radar_prevZoom > cam->trackRadarZoom) {
						cam->zoom = radar_prevZoom - (radar_zoomTravel / radar_totalDist) * radar_moveSpeed;
					}
					else if (radar_prevZoom != cam->trackRadarZoom) {
						cam->zoom = radar_prevZoom + (radar_zoomTravel / radar_totalDist) * radar_moveSpeed;
					}
					Gods98::Container_SetPosition(cam->contCam, cam->cont4, 0.0f, 0.0f, -cam->zoom);
				}

				Camera_AddRotation(cam, cam->trackRadarRotationSpeed * elapsedAbs);
			}
		}
		else {
			Lego_SetRadarNoTrackObject(true);
		}
	}

	if (cam->shakeTimer < cam->shakeDuration) {
		shake_force = ((cam->shakeDuration - cam->shakeTimer) / cam->shakeDuration) * cam->shakeIntensity;
		shake_random = Gods98::Maths_RandRange(0.0f, 1.0f);
		Gods98::Maths_Vector3DRandom(&cam->shakeVector);
		Gods98::noinline(Maths_Vector3DScale)(&cam->shakeVector, &cam->shakeVector, shake_force * shake_random);

		cam->shakeTimer += elapsedGame;

		Gods98::Container_AddTranslation(cam->contCam, Gods98::Container_Combine::Before, -cam->shakeVector.x, -cam->shakeVector.y, -cam->shakeVector.z);
	}
	else {
		cam->shakeVector.z = 0.0f;
		cam->shakeVector.y = 0.0f;
		cam->shakeVector.x = 0.0f;
	}
	}
	}
}

// <LegoRR.exe @00436831>
void __cdecl LegoRR::Camera_SetTiltRange(LegoCamera* cam, real32 minTilt, real32 maxTilt)
{
	*(uint8*)&cam->flags |= (uint8)CameraFlags::CAMERA_FLAG_TILTRANGE;
	cam->tiltRange.min = minTilt;
	cam->tiltRange.max = maxTilt;
}

// <LegoRR.exe @00436860>
void __cdecl LegoRR::Camera_SetTilt(LegoCamera* cam, real32 tilt)
{

	if ((((uint8)cam->flags & 0x1) == 0) ||
	    (((uint8)cam->flags & 0x8) != 0) ||
	    ((tilt >= (cam->tiltRange).min) && (tilt <= (cam->tiltRange).max))) {

		cam->tilt = tilt;
		Gods98::Container_SetOrientation(cam->cont4, cam->cont2, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
		Gods98::Container_AddRotation(cam->cont4, Gods98::Container_Combine::Before, 1.0f, 0.0f, 0.0f, -tilt);
	}
}

// <LegoRR.exe @00436900>
void __cdecl LegoRR::Camera_AddTilt(LegoCamera* cam, real32 tiltAmount)
{
	tiltAmount = tiltAmount + cam->tilt;
	Camera_SetTilt(cam, tiltAmount);
}

// <LegoRR.exe @00436921>
void __cdecl LegoRR::Camera_SetRotationRange(LegoCamera* cam, real32 minRotation, real32 maxRotation)
{
	*(uint8*)&cam->flags |= (uint8)CameraFlags::CAMERA_FLAG_ROTATIONRANGE;
	cam->rotationRange.min = minRotation;
	cam->rotationRange.max = maxRotation;
}

// <LegoRR.exe @00436953>

void __cdecl LegoRR::Camera_SetRotation(LegoCamera* cam, real32 rotation)
{
	if ((((uint8)cam->flags & 0x2) == 0) ||
	    (((uint8)cam->flags & 0x8) != 0) ||
	    ((rotation >= (cam->rotationRange).min) && (rotation <= (cam->rotationRange).max))) {
		cam->rotation = rotation;
		Gods98::Container_SetOrientation(cam->cont2, (Gods98::Container *)0x0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
		Gods98::Container_AddRotation(cam->cont2, Gods98::Container_Combine::Before, 0.0f, 0.0f, 1.0f, -rotation);
	}
}

// <LegoRR.exe @004369f4>
void __cdecl LegoRR::Camera_AddRotation(LegoCamera* cam, real32 rotationAmount)
{
	rotationAmount = rotationAmount + cam->rotation;
	Camera_SetRotation(cam, rotationAmount);
}

// <LegoRR.exe @00436a18>
void __cdecl LegoRR::Camera_SetZoomRange(LegoCamera* cam, real32 minZoom, real32 maxZoom)
{
	*(uint8*)&cam->flags |= (uint8)CameraFlags::CAMERA_FLAG_ZOOMRANGE;
	cam->zoomRange.min = minZoom;
	cam->zoomRange.max = maxZoom;
}

// <LegoRR.exe @00436a4a>

void __cdecl LegoRR::Camera_SetZoom(LegoCamera* cam, real32 zoom)
{

	if ((((uint8)cam->flags & 0x4) == 0) ||
	    (((uint8)cam->flags & 0x8) != 0) ||
	    ((zoom >= (cam->zoomRange).min) && (zoom <= (cam->zoomRange).max))) {
		cam->zoom = zoom;
	}

}

// <LegoRR.exe @00436aa5>
void __cdecl LegoRR::Camera_AddZoom(LegoCamera* cam, real32 zoomAmount)
{
	zoomAmount += cam->zoom;
	Camera_SetZoom(cam, zoomAmount);
}

// <LegoRR.exe @00436ac9>
void __cdecl LegoRR::Camera_AddTranslation2D(LegoCamera* cam, real32 translateX, real32 translateY)
{
	Gods98::Container_AddTranslation(cam->cont2, Gods98::Container_Combine::Before, translateX, translateY, 0.0f);
}

// <LegoRR.exe @00436ae9>
void __cdecl LegoRR::Camera_GetTopdownPosition(LegoCamera* cam, OUT Vector3F* position)
{
	if (cam->type == LegoCamera_Type::LegoCamera_Top) {
		Gods98::Container_GetPosition(cam->cont2, nullptr, position);
	}
}

// <LegoRR.exe @00436b0b>
void __cdecl LegoRR::Camera_SetTopdownPosition(LegoCamera* cam, real32 xPos, real32 yPos)
{
	if (cam->type == LegoCamera_Type::LegoCamera_Top) {
		Gods98::Container_SetPosition(cam->cont2, nullptr, xPos, yPos, 0.0f);
	}
}

// <LegoRR.exe @00436b33>
bool32 __cdecl LegoRR::Camera_GetTopdownWorldPos(LegoCamera* cam, Map3D* map, OUT Vector3F* worldPos)
{
	if (cam->type == LegoCamera_Type::LegoCamera_Top) {
		Gods98::Container_GetPosition(cam->cont2, nullptr, worldPos);

		worldPos->z = Map3D_GetWorldZ(map, worldPos->x, worldPos->y);
	}
	return true;
}

// <LegoRR.exe @00436b79>
real32 __cdecl LegoRR::Camera_GetRotation(LegoCamera* cam)
{
	return cam->rotation;
}

// <LegoRR.exe: no separate copy>

void __cdecl LegoRR::Camera_Move(LegoCamera* cam, IN OUT Vector3F* dir, real32 elapsedAbs)
{
	// The disc exe (stock 0x00436b87) calls the out-of-line Maths helpers; the inlined maths that
	// used to be here matched another build, not the disc.
	Gods98::noinline(Maths_Vector3DNormalize)(dir);

	cam->moveSpeed = elapsedAbs * cameraGlobs.acceleration + cam->moveSpeed;

	if (cam->moveSpeed > cameraGlobs.maxSpeed)
		cam->moveSpeed = cameraGlobs.maxSpeed;

	Gods98::noinline(Maths_Vector3DScale)(dir, dir, cam->moveSpeed * elapsedAbs);
	Gods98::noinline(Maths_Vector3DAdd)(&cam->moveVector, &cam->moveVector, dir);
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @00556094>
__declspec(selectany) char unused_00556094[12] = { 0 };
// <LegoRR.exe @005560b0>
__declspec(selectany) char unused_005560b0[16] = { 0 };
}
