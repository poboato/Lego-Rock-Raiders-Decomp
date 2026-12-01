// 3DSound.cpp : 
//

#include "../platform/windows.h"
#include "../platform/d3drm.h"
#include "../platform/dsound.h"
#include <windowsx.h>
#include <mmsystem.h>

#include "Errors.h"
#include "Files.h"
#include "Maths.h"
#include "Memory.h"
#include "Containers.h"
#include "Sound.h"

#include "3DSound.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
//[0xFFFFD8F0, 0xFFFFEC78, 0xFFFFF254, 0xFFFFF830, 0xFFFFFA24, 0xFFFFFC18, 0xFFFFFD44, 0xFFFFFE70, 0xFFFFFF38, 0xFFFFFFB0, 0x0]
// { -10000, -5000, -3500, -2000, -1500, -1000, -700, -400, -200, -80, 0 }
// <LegoRR.exe @004aae30>
sint32 c_SetGlobalVolumePrescaled_realVol[11] = { -10000, -5000, -3500, -2000, -1500, -1000, -700, -400, -200, -80, 0 };
// <LegoRR.exe @005065b8>
__declspec(selectany) Sound3D_Globs sound3DGlobs = { 0 };
}

static sint32 _sound3DStreamVolume = 0;
static sint32 _sound3DLoopStreamVolume = 0;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// other info: <https://social.msdn.microsoft.com/Forums/vstudio/en-US/7332a58b-d25e-4205-bc7a-c0d3e0b3a7a9/directsound-unable-to-set-volume-level?forum=vcgeneral>
// other info: <https://www.dr-lex.be/info-stuff/volumecontrols.html>

// see: <https://stackoverflow.com/questions/36072054/get-the-inverse-of-a-function-millibels-to-percentage-percentage-to-millibels>

// <LegoRR.exe @0047a640>

bool32 __cdecl Gods98::Sound3D_Initialise(HWND hwndParent)
{
	typedef ULONG (__stdcall* ReleaseFn)(void*);
	struct {
		uint32 dwSize;
		uint32 dwFlags;
		uint32 dwBufferBytes;
		uint32 dwReserved;
		WAVEFORMATEX* lpwfxFormat;
	} dsbd;
	sint32 ret = IDRETRY;

	sound3DGlobs.intialised = false;
	sound3DGlobs.listenerFrame = nullptr;

	while( ret == IDRETRY )
	{
		if( ::DirectSoundCreate(nullptr, &sound3DGlobs.lpDSnd, nullptr) == DS_OK)
		{
			if( ((HRESULT (__stdcall*)(IDirectSound*, HWND, DWORD))(*(void***)lpDSnd())[6])(lpDSnd(), hwndParent, DSSCL_PRIORITY) == DS_OK )
			{
				std::memset( &dsbd, 0, sizeof(dsbd) );
				dsbd.dwSize = sizeof(dsbd);
				dsbd.dwFlags = DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRL3D | DSBCAPS_CTRLVOLUME;
				if( ((HRESULT (__stdcall*)(IDirectSound*, void*, LPDIRECTSOUNDBUFFER*, LPUNKNOWN))(*(void***)lpDSnd())[3])(lpDSnd(), &dsbd, &sound3DGlobs.lpDSBuff, nullptr) == DS_OK)
				{
					WAVEFORMATEX wfx;
					wfx.wFormatTag = WAVE_FORMAT_PCM;
					wfx.nChannels = 2;
					wfx.wBitsPerSample = 16;
					wfx.nSamplesPerSec = 22050;
					wfx.nBlockAlign = wfx.wBitsPerSample / 8 * wfx.nChannels;
					wfx.nAvgBytesPerSec = wfx.nSamplesPerSec * wfx.nBlockAlign;
					wfx.cbSize = 0;
					((HRESULT (__stdcall*)(IDirectSoundBuffer*, LPCWAVEFORMATEX))(*(void***)lpDSBuff())[14])(lpDSBuff(), &wfx);

					if( ((HRESULT (__stdcall*)(IDirectSoundBuffer*, REFIID, void**))(*(void***)lpDSBuff())[0])(lpDSBuff(), IID_IDirectSound3DListener, (void**) &sound3DGlobs.lp3DListenerInfo) == DS_OK)
						((HRESULT (__stdcall*)(IDirectSound3DListener*, D3DVALUE, DWORD))(*(void***)sound3DGlobs.lp3DListenerInfo)[12])(sound3DGlobs.lp3DListenerInfo, D3DVAL(100.0), DS3D_IMMEDIATE );
					else
					{
						((ReleaseFn)(*(void***)lpDSBuff())[2])(lpDSBuff());
						((ReleaseFn)(*(void***)lpDSnd())[2])(lpDSnd());
						sound3DGlobs.lpDSnd = nullptr;
					}
				}
				else
				{
					((ReleaseFn)(*(void***)lpDSnd())[2])(lpDSnd());
					sound3DGlobs.lpDSnd = nullptr;
				}
			}
			else
			{
				((ReleaseFn)(*(void***)lpDSnd())[2])(lpDSnd());
				sound3DGlobs.lpDSnd = nullptr;
			}
		}

		if( !lpDSnd() )
		{
			ret = IDIGNORE;
		}
		else
		{
			ret = IDOK;

			sound3DGlobs.intialised = true;
		}
	}

	if( Sound3D_Initialised() )
	{
		((HRESULT (__stdcall*)(IDirectSoundBuffer*, DWORD, DWORD, DWORD))(*(void***)lpDSBuff())[12])(lpDSBuff(), 0, 0, DSBPLAY_LOOPING );

		((HRESULT (__stdcall*)(IDirectSound3DListener*, D3DVALUE, DWORD))(*(void***)lp3DListenerInfo())[15])(lp3DListenerInfo(), 1, DS3D_DEFERRED );
		((HRESULT (__stdcall*)(IDirectSound3DListener*, D3DVALUE, DWORD))(*(void***)lp3DListenerInfo())[12])(lp3DListenerInfo(), 0, DS3D_DEFERRED );

		((HRESULT (__stdcall*)(IDirectSound3DListener*))(*(void***)lp3DListenerInfo())[17])(lp3DListenerInfo());

		sound3DGlobs.minDistanceForAttentuation = 1;
		sound3DGlobs.maxDistance = 800;

		((HRESULT (__stdcall*)(IDirectSoundBuffer*, LPLONG))(*(void***)lpDSBuff())[6])(lpDSBuff(), (LONG*)&sound3DGlobs.windowsVolume );

		Sound3D_SetVolumeToDefault();
	}

	return true;
}

// <LegoRR.exe @0047a800>

void __cdecl Gods98::Sound3D_ShutDown(void)
{
	if (sound3DGlobs.intialised != 0) {
		Sound3D_SetGlobalVolume(sound3DGlobs.windowsVolume);
		(sound3DGlobs.lpDSBuff)->Stop();
		(sound3DGlobs.lpDSBuff)->Release();
		(sound3DGlobs.lpDSnd)->Release();
		sound3DGlobs.lpDSnd = (IDirectSound *)0x0;
		sound3DGlobs.intialised = 0;
	}
}

// <LegoRR.exe @0047a850>
bool32 __cdecl Gods98::Sound3D_CheckVolumeLimits(sint32 vol)
{
	if( (vol > DSBVOLUME_MAX) || (vol < DSBVOLUME_MIN) )
	{
		Error_Warn( true, "Invalid volume specified." );

		return false;
	}

	return true;
}

// <LegoRR.exe @0047a870>
sint32 __cdecl Gods98::Sound3D_Load(const char* fName, bool32 stream, bool32 simultaneous, sint32 volume)
{
	bool32 okay = false;
	char buffer[MAX_PATH];
	FILE *file;
	uint32 freeSoundIndex;

	if (Sound3D_Initialised()) {

		if (Sound3D_GetFreeSoundIndex(&freeSoundIndex)) {

			sound3DGlobs.soundTable[freeSoundIndex].flags = Sound3DFlags::SOUND3D_FLAG_NONE;
			std::sprintf(buffer, "%s.wav", fName);

			if (stream) {

				const char* hdFileName = File_VerifyFilename(buffer);
				const char* useFile = nullptr;
				char cdFileName[FILE_MAXPATH];
				FILE *mfp;

				if (mfp = std::fopen(hdFileName, "r")) {
					useFile = hdFileName;
					std::fclose(mfp);
				} else {
					if (File_GetCDFilePath(cdFileName, buffer)) {
						useFile = cdFileName;
					}
				}

				if (useFile) {

					Error_Fatal(simultaneous, "Cannot have a multi streaming sound!");

					//NEED TO FIND THE SIZE OF THE FILE FOR 'Sound3D_GetSamplePlayTime'
					if (file = std::fopen(useFile, "r")) {

						std::fseek(file, 0, SEEK_END);

						sound3DGlobs.soundTable[freeSoundIndex].size = std::ftell(file);
						sound3DGlobs.soundTable[freeSoundIndex].avgBytesPerSec = GetWaveAvgBytesPerSec(useFile);
						sound3DGlobs.soundTable[freeSoundIndex].flags |= Sound3DFlags::SOUND3D_FLAG_STREAM;

						std::fclose(file);
						
						okay = true;
					}
				}
			}
			else if( Sound3D_LoadSample(&sound3DGlobs.soundTable[freeSoundIndex], buffer, simultaneous) )
			{
				sound3DGlobs.soundTable[freeSoundIndex].flags &= ~Sound3DFlags::SOUND3D_FLAG_STREAM;
				if( simultaneous )
					sound3DGlobs.soundTable[freeSoundIndex].flags |= Sound3DFlags::SOUND3D_FLAG_MULTI;
				
				okay = true;
			}
			
			if( okay )
			{
				std::strcpy( sound3DGlobs.soundTable[freeSoundIndex].fName, buffer );
				
				if( Sound3D_CheckVolumeLimits(volume) )
					sound3DGlobs.soundTable[freeSoundIndex].volume = volume;
				else
					sound3DGlobs.soundTable[freeSoundIndex].volume = DSBVOLUME_MAX;
				
				sound3DGlobs.soundTable[freeSoundIndex].flags |= Sound3DFlags::SOUND3D_FLAG_ACTIVE;
				sound3DGlobs.soundTable[freeSoundIndex].flags |= Sound3DFlags::SOUND3D_FLAG_USED;

				return freeSoundIndex;
			}
		}
		else
			Error_Warn(true, "Could not get free sound.");

		Error_WarnF(true, "Cannot load sound \"%s\".", fName);
	}

	return -1;
}

// <LegoRR.exe @0047aad0>
bool32 __cdecl Gods98::Sound3D_GetFreeSoundIndex(OUT uint32* soundTableIndex)
{

	for( uint32 loopSound = 0; loopSound < SOUND3D_MAXSAMPLES; loopSound++ )
	{
		if( !(sound3DGlobs.soundTable[loopSound].flags & Sound3DFlags::SOUND3D_FLAG_USED) )
		{
			*soundTableIndex = loopSound;

			return true;
		}
	}

	Error_Fatal(true, "Run out of samples - SOUND3D_MAXSAMPLES too small." );

	return false;
}

// <LegoRR.exe @0047ab00>
bool32 __cdecl Gods98::Sound3D_Remove(sint32 soundTableIndex)
{

	if( Sound3D_Initialised() && (soundTableIndex != -1) )
	{
		Sound3D_SoundData* soundData = &sound3DGlobs.soundTable[soundTableIndex];

		soundData->flags &= ~Sound3DFlags::SOUND3D_FLAG_USED;

		if( soundData->pwf )
		{
			::GlobalFree( soundData->pwf );
			soundData->pwf = nullptr;
		}

		for( uint32 loopBuffer = 0; loopBuffer < SOUND3D_MAXSIMULTANEOUS; loopBuffer++ )
		{
			if( soundData->lpDsb3D[loopBuffer] )
			{
				soundData->lpDsb3D[loopBuffer]->Release();
				soundData->lpDsb3D[loopBuffer] = nullptr;
			}
		}

		return true;
	}

	return false;
}

// <LegoRR.exe @0047ab80>
void __cdecl Gods98::Sound3D_MakeListener(IDirect3DRMFrame3* frame)
{

	if( Sound3D_Initialised() )
	{
		//if( sound3DGlobs.listenerFrame )
		//	sound3DGlobs.listenerFrame->DeleteMoveCallback( Sound3D_ListenerCallback, nullptr );
		
		//frame->AddMoveCallback( Sound3D_ListenerCallback, nullptr, D3DRMCALLBACK_PREORDER );

		sound3DGlobs.listenerFrame = frame;
	}
}

// <LegoRR.exe @0047aba0>
void __cdecl Gods98::Sound3D_UpdateListener(void)
{

	if( Sound3D_Initialised() && sound3DGlobs.listenerFrame )
		Sound3D_ListenerCallback( sound3DGlobs.listenerFrame, nullptr, 0.0f );
}

// <LegoRR.exe @0047abc0>

void __cdecl Gods98::Sound3D_ListenerCallback(IDirect3DRMFrame3* obj, void* arg, real32 delta)
{
	IDirect3DRMFrame3* frame = obj;
	Vector3F rlvCameraInfo, rlvCameraUp;
	bool32 change = false;

	((HRESULT (__stdcall*)(IDirect3DRMFrame3*, IDirect3DRMFrame3**))(*(void***)frame)[26])(frame, &obj);

	((HRESULT (__stdcall*)(IDirect3DRMFrame3*, IDirect3DRMFrame3*, D3DVECTOR*))(*(void***)frame)[24])(frame, obj, reinterpret_cast<D3DVECTOR*>(&rlvCameraInfo));
	if (!Sound3D_D3DVectorEqual(&rlvCameraInfo, &sound3DGlobs.s_ListenerCallback_oldPos)) {
		((HRESULT (__stdcall*)(IDirectSound3DListener*, D3DVALUE, D3DVALUE, D3DVALUE, DWORD))(*(void***)lp3DListenerInfo())[14])(lp3DListenerInfo(), rlvCameraInfo.x, rlvCameraInfo.y, rlvCameraInfo.z, DS3D_DEFERRED);

		sound3DGlobs.s_ListenerCallback_oldPos = rlvCameraInfo;
		change = true;
	}

	((HRESULT (__stdcall*)(IDirect3DRMFrame3*, IDirect3DRMFrame3*, D3DVECTOR*, D3DVECTOR*))(*(void***)frame)[31])(frame, obj, reinterpret_cast<D3DVECTOR*>(&rlvCameraInfo), reinterpret_cast<D3DVECTOR*>(&rlvCameraUp));
	if (!Sound3D_D3DVectorEqual(&rlvCameraInfo, &sound3DGlobs.s_ListenerCallback_oldOrien) ||
		!Sound3D_D3DVectorEqual(&rlvCameraUp, &sound3DGlobs.s_ListenerCallback_oldOrienUp))
	{
		((HRESULT (__stdcall*)(IDirectSound3DListener*, D3DVALUE, D3DVALUE, D3DVALUE, D3DVALUE, D3DVALUE, D3DVALUE, DWORD))(*(void***)lp3DListenerInfo())[13])(lp3DListenerInfo(), rlvCameraInfo.x, rlvCameraInfo.y, rlvCameraInfo.z,
										   rlvCameraUp.x, rlvCameraUp.y, rlvCameraUp.z, DS3D_DEFERRED);

		sound3DGlobs.s_ListenerCallback_oldOrien = rlvCameraInfo;
		sound3DGlobs.s_ListenerCallback_oldOrienUp = rlvCameraUp;
		change = true;
	}

	if (change) {
		((HRESULT (__stdcall*)(IDirectSound3DListener*))(*(void***)lp3DListenerInfo())[17])(lp3DListenerInfo());
	}

	((ULONG (__stdcall*)(IDirect3DRMFrame3*))(*(void***)obj)[2])(obj);
}

// <LegoRR.exe @0047ad10>
void __cdecl Gods98::Sound3D_SetWorldPos(IDirectSound3DBuffer* sound3DBuff, const Vector3F* wPos, const Vector3F* vel)
{

	sound3DBuff->SetPosition(  wPos->x, wPos->y, wPos->z, DS3D_IMMEDIATE );
}

// <LegoRR.exe @0047ad30>
bool32 __cdecl Gods98::Sound3D_CheckAlreadyExists(IDirect3DRMFrame3* frame, IDirectSound3DBuffer* sound3DBuff)
{

	Sound3D_SoundRecord* check = sound3DGlobs.soundRecord;
	
	while( check )
	{
		if( sound3DBuff == check->sound3DBuff )
		{
			//REMOVE THE SOUND BECAUSE IT WILL BE USED ELSEWHERE
			Sound3D_RemoveSound( check->frame, check->sound3DBuff );

			return true;
		}

		check = check->next;
	}

	return false;
}

// <LegoRR.exe @0047b020>

// <LegoRR.exe @0047b020>
void __cdecl Gods98::Sound3D_AddSoundRecord(IDirect3DRMFrame3* frame, IDirectSoundBuffer* soundBuff, IDirectSound3DBuffer* sound3DBuff)
{

	Sound3D_SoundRecord* temp = (Sound3D_SoundRecord*)Mem_Alloc( sizeof(Sound3D_SoundRecord) );
	temp->next = sound3DGlobs.soundRecord;
	temp->frame = frame;
	temp->sound3DBuff = sound3DBuff;
	temp->soundBuff = soundBuff;
	sound3DGlobs.soundRecord = temp;
	// Set default values for this sound
//	temp->sound3DBuff->SetMode(DS3DMODE_HEADRELATIVE, DS3D_IMMEDIATE);
//	temp->sound3DBuff->SetMinDistance(80, DS3D_IMMEDIATE);
//	temp->sound3DBuff->SetMaxDistance(800, DS3D_IMMEDIATE);
//	temp->sound3DBuff->SetConeAngles(360, 360, DS3D_IMMEDIATE);
}

// <LegoRR.exe @0047b050>

void __cdecl Gods98::Sound3D_SetBufferVolume(sint32 handle, sint32 newvolume)
{
	Sound3D_SoundData* sound = &sound3DGlobs.soundTable[handle];
	BOOL valid = Sound3D_CheckVolumeLimits(newvolume);
	sint32 volume;
	if (valid) {
		volume = newvolume;
	} else {
		volume = 0;
	}
	sound->volume = volume;
	
	Sound3DFlags flags = sound->flags;
	if ((flags & 0x4) != 0) {
		IDirectSoundBuffer** pBuffer = sound->lpDsb3D;
		sint32 count = 3;
		do {
			IDirectSoundBuffer* buffer = *pBuffer;
			if (buffer != NULL) {
				buffer->SetVolume(sound->volume);
			}
			pBuffer++;
			count--;
		} while (count != 0);
		return;
	}
	
	IDirectSoundBuffer* buffer = sound->lpDsb3D[0];
	if (buffer != NULL) {
		buffer->SetVolume(volume);
	}
}

// <LegoRR.exe: no separate copy>
sint32 __cdecl Gods98::Sound3D_GetBufferVolume(sint32 handle)
{

	const Sound3D_SoundData* sound = &sound3DGlobs.soundTable[handle];
	return sound->volume;
}

// <LegoRR.exe @0047b0f0>
IDirectSoundBuffer* __cdecl Gods98::Sound3D_GetSoundBuffer(sint32 soundHandle)
{

	if (soundHandle == -1)
		return nullptr;

	uint32 remainder = soundHandle % SOUND3D_MAXSIMULTANEOUS /*3*/;

	return sound3DGlobs.soundTable[(soundHandle - remainder) / SOUND3D_MAXSIMULTANEOUS].lpDsb3D[remainder];
}

// <LegoRR.exe @0047b130>
void __cdecl Gods98::Sound3D_StopSound(sint32 soundHandle)
{

	IDirectSoundBuffer* soundBuff = Sound3D_GetSoundBuffer(soundHandle);

	if (Sound3D_Initialised() && (soundHandle != -1))
	{
		if (soundBuff)
			soundBuff->Stop();
	}
}

// <LegoRR.exe @0047b160>
void __cdecl Gods98::Sound3D_StopAllSounds(void)
{

	Sound3D_SoundRecord* temp = sound3DGlobs.soundRecord;

	while (temp) {
		temp->soundBuff->Stop();
		temp = temp->next;
	}

	Sound3D_Stream_Stop(false);
	Sound3D_Stream_Stop(true);
}


// <LegoRR.exe @0047b1a0>

void __cdecl Gods98::Sound3D_AttachSound(IDirect3DRMFrame3* frame, IDirectSound3DBuffer* sound3DBuff)
{
	Container_AppData *appData;
	Sound3D_SoundFrameRecord *soundRecord;
	uint32 i;

	appData = (Container_AppData *)frame->GetAppData();
	soundRecord = (Sound3D_SoundFrameRecord *)Mem_Alloc(0x14);
	if (appData != (Container_AppData *)0x0) {
		soundRecord->next = appData->soundList;
	}
	else {
		soundRecord->next = (Sound3D_SoundFrameRecord *)0x0;
	}
	soundRecord->sound3DBuff = sound3DBuff;
	soundRecord->pos.x = 0.0f;
	soundRecord->pos.y = 0.0f;
	soundRecord->pos.z = 0.0f;
	Container_Frame_SetAppData
		(frame, (Container *)0x0, (AnimClone *)0x0, (char *)0x0, (uint *)0x0, (char *)0x0,
		 (float *)0x0, (float *)0x0, (char *)0x0, soundRecord, (uint *)0x0);
	for (i = 0; i < 20; i++) {
		if (sound3DGlobs.updateFrameList[i] == (IDirect3DRMFrame3 *)0x0) {
			sound3DGlobs.updateFrameList[i] = frame;
			return;
		}
	}
}


// <LegoRR.exe @0047b220>

void __cdecl Gods98::Sound3D_RemoveSound(IDirect3DRMFrame3* frame, IDirectSound3DBuffer* sound3DBuff)
{
	Sound3D_SoundFrameRecord* buffer;
	Container_AppData* appData;
	IDirect3DRMFrame3** updateFrame;

	((ULONG (__stdcall*)(IDirectSound3DBuffer*))(*(void***)sound3DBuff)[2])(sound3DBuff);

	if (frame == nullptr) {
		Sound3D_RemoveSoundRecord(nullptr, sound3DBuff);
		return;
	}

	appData = (Container_AppData*)((DWORD (__stdcall*)(IDirect3DRMFrame3*))(*(void***)frame)[7])(frame);

	if (Sound3D_RecurseRemoveSound(frame, sound3DBuff, appData->soundList)) {
		Sound3D_RemoveSoundRecord(frame, sound3DBuff);
		buffer = appData->soundList;
		appData->soundList = buffer->next;
		Mem_Free(buffer);
	}

	updateFrame = (IDirect3DRMFrame3**)&sound3DGlobs.updateFrameList;
	do {
		if (frame == *updateFrame) {
			*updateFrame = nullptr;
		}
		updateFrame = updateFrame + 1;
	} while (updateFrame < (IDirect3DRMFrame3**)&sound3DGlobs.reserved1);
}

// <LegoRR.exe @0047b2a0>
void __cdecl Gods98::Sound3D_RemoveSoundRecord(IDirect3DRMFrame3* frame, IDirectSound3DBuffer* sound3DBuff)
{

	Sound3D_SoundRecord* temp;
	
	if( Sound3D_RecurseRemoveSoundRecord(frame, sound3DBuff, sound3DGlobs.soundRecord) )
	{
		temp = sound3DGlobs.soundRecord;
		sound3DGlobs.soundRecord = sound3DGlobs.soundRecord->next;
		Mem_Free( temp );
	}
}

// <LegoRR.exe @0047b2e0>
bool32 __cdecl Gods98::Sound3D_RecurseRemoveSoundRecord(IDirect3DRMFrame3* owner, IDirectSound3DBuffer* sound3DBuff, Sound3D_SoundRecord* record)
{

	Sound3D_SoundRecord* temp;
	
	if( record == nullptr )
		return false;

	if( Sound3D_RecurseRemoveSoundRecord(owner, sound3DBuff, record->next) )
	{	
		temp = record->next;
		record->next = temp->next;
		Mem_Free( temp );
	}

	//if( (owner == record->frame) && (sound3DBuff == record->sound3DBuff) )
	if( sound3DBuff == record->sound3DBuff )
		return true;

	return false;
}

// <LegoRR.exe @0047b330>
bool32 __cdecl Gods98::Sound3D_RecurseRemoveSound(IDirect3DRMFrame3* owner, IDirectSound3DBuffer* sound3DBuff, Sound3D_SoundFrameRecord* record)
{

	Sound3D_SoundFrameRecord* temp;
	
	if( !record )
		return false;

	if( Sound3D_RecurseRemoveSound(owner, sound3DBuff, record->next) )
	{	
		Sound3D_RemoveSoundRecord( owner, sound3DBuff );

		temp = record->next;
		record->next = temp->next;
		Mem_Free( temp );
	}

	if( sound3DBuff == record->sound3DBuff )
		return true;

	return false;
}


// <LegoRR.exe @0047b390>

void __cdecl Gods98::Sound3D_Update(void)
{
	Sound3D_SoundRecord *cur;
	Sound3D_SoundRecord *next;
	IDirect3DRMFrame3 **lpSndBufFrame;
	DWORD bufferStatus;
	
	cur = sound3DGlobs.soundRecord;
	lpSndBufFrame = sound3DGlobs.updateFrameList;
	do {
		if (*lpSndBufFrame != (IDirect3DRMFrame3 *)0x0) {
			Sound3D_SoundCallback(*lpSndBufFrame,(void *)0x0,0.0);
		}
		lpSndBufFrame = lpSndBufFrame + 1;
	} while (lpSndBufFrame < (IDirect3DRMFrame3 **)&sound3DGlobs.reserved1);
	
	while (cur != (Sound3D_SoundRecord *)0x0) {
		next = cur->next;
		cur->soundBuff->GetStatus(&bufferStatus);
		if ((bufferStatus & 1) == 0) {
			Sound3D_RemoveSound(cur->frame,cur->sound3DBuff);
		}
		cur = next;
	}
	Sound3D_Stream_CheckPosition(FALSE);
	Sound3D_Stream_CheckPosition(TRUE);
	return;
}

// <LegoRR.exe @0047b410>

void __cdecl Gods98::Sound3D_SoundCallback(IDirect3DRMFrame3* tFrame, void* arg, real32 delay)
{
	IDirect3DRMFrame3* frame = tFrame;
	Container_AppData* data = (Container_AppData*)((DWORD (__stdcall*)(IDirect3DRMFrame3*))(*(void***)frame)[7])(frame);
	Vector3F rlvVisualInfo;
	Sound3D_SoundFrameRecord* temp = data->soundList;

	((HRESULT (__stdcall*)(IDirect3DRMFrame3*, IDirect3DRMFrame3**))(*(void***)frame)[26])(frame, &tFrame);

	while (temp != nullptr) {
		((HRESULT (__stdcall*)(IDirect3DRMFrame3*, IDirect3DRMFrame3*, D3DVECTOR*))(*(void***)frame)[24])(frame, tFrame, reinterpret_cast<D3DVECTOR*>(&rlvVisualInfo));
		if (!Sound3D_D3DVectorEqual(&rlvVisualInfo, &temp->pos)) {
			((HRESULT (__stdcall*)(IDirectSound3DBuffer*, D3DVALUE, D3DVALUE, D3DVALUE, DWORD))(*(void***)temp->sound3DBuff)[19])(temp->sound3DBuff, rlvVisualInfo.x, rlvVisualInfo.y, rlvVisualInfo.z, DS3D_IMMEDIATE);
			temp->pos = rlvVisualInfo;
		}
		temp = temp->next;
	}

	((ULONG (__stdcall*)(IDirect3DRMFrame3*))(*(void***)tFrame)[2])(tFrame);
}

// <LegoRR.exe @0047b4a0>
void __cdecl Gods98::Sound3D_SetMinDistForAtten(real32 dist)
{

	Sound3D_SoundRecord* temp = sound3DGlobs.soundRecord;
	
	sound3DGlobs.minDistanceForAttentuation = dist;

	while( temp )
	{	
		temp->sound3DBuff->SetMinDistance( dist, DS3D_IMMEDIATE );
		
		temp = temp->next;
	}
}

// <LegoRR.exe @0047b4d0>
void __cdecl Gods98::Sound3D_SetMaxDist(real32 dist)
{

	Sound3D_SoundRecord* temp = sound3DGlobs.soundRecord;
	
	sound3DGlobs.maxDistance = dist;

	while( temp )
	{	
		temp->sound3DBuff->SetMaxDistance( dist, DS3D_IMMEDIATE );
		
		temp = temp->next;
	}
}

// <LegoRR.exe @0047b500>

void __cdecl Gods98::Sound3D_SetGlobalVolume(sint32 vol)
{
	if( sound3DGlobs.intialised )
	{
		if( Sound3D_CheckVolumeLimits(vol) )
		{
			sound3DGlobs.volume = vol;
			((HRESULT (__stdcall*)(IDirectSoundBuffer*, LONG))(*(void***)lpDSBuff())[15])(lpDSBuff(), vol);
		}
	}
}

// <LegoRR.exe @0047b530>
void __cdecl Gods98::Sound3D_SetGlobalVolumePrescaled(sint32 vol)
{

	//static sint32 realVol[11] = {
	//	-10000, -5000, -3500, -2000, -1500, -1000, -700, -400, -200, -80, 0
	//};

	if (vol < 0 || vol > 10) return;

	Sound3D_SetGlobalVolume(c_SetGlobalVolumePrescaled_realVol[vol]);
	//Sound3D_SetGlobalVolumeReal((real32)vol / 10.0f);
}

// <LegoRR.exe @0047b550>

void __cdecl Gods98::Sound3D_SetVolumeToDefault(void)
{
	if( Sound3D_Initialised() )
	{
		static_assert(SOUND3D_DEFAULTSOUNDVOLUME == -300, "SOUND3D_DEFAULTSOUNDVOLUME does not match that of LegoRR");

		sound3DGlobs.volume = SOUND3D_DEFAULTSOUNDVOLUME;

		((HRESULT (__stdcall*)(IDirectSoundBuffer*, LONG))(*(void***)lpDSBuff())[15])(lpDSBuff(), SOUND3D_DEFAULTSOUNDVOLUME);
	}
}

// <LegoRR.exe @0047b580>
bool32 __cdecl Gods98::Sound3D_LoadSample(OUT Sound3D_SoundData* sound, const char* fName, bool32 simultaneous)
{

	HMMIO hmmioIn;        
	MMCKINFO ckInRiff, ckIn;
	sint32 nError;
	uint32 cbActualRead;
	void* fileData;
	uint32 fileSize;

	std::memset( sound, 0, sizeof(Sound3D_SoundData) );

	if( fileData = File_LoadBinary(fName, &fileSize) )
	{
		if( (nError = WaveOpenFile(fileData, fileSize, &hmmioIn, &sound->pwf, &ckInRiff)) != 0 )
			goto err;

		if( (nError = WaveStartDataRead(&hmmioIn, &ckIn, &ckInRiff)) != 0 )
			goto err;

		// Ok, size of wave data is in ckIn, allocate that buffer.
		if( (sound->data = (uint8 *)::GlobalAlloc(GMEM_FIXED, ckIn.cksize)) == nullptr )
		{	
			nError = ER_MEM;
			goto err;
		}

		if( (nError = WaveReadFile(hmmioIn, ckIn.cksize, sound->data, &ckIn, &cbActualRead)) != 0 )
			goto err;
		
		sound->size = cbActualRead;

		// Close the wave file. 
		if( hmmioIn != nullptr)
		{	::mmioClose( hmmioIn, 0 );
			hmmioIn = nullptr;
		}

		if( Sound3D_CreateSoundBuffer(sound, simultaneous) == false )
			goto err;
		if( Sound3D_SendSoundToBuffer(sound) == false )
			goto err;

		if( sound->data != nullptr)
		{	
			::GlobalFree(sound->data);
			sound->data = nullptr;
		}

		Mem_Free( fileData );

		return true;
	}

err:
	Error_Warn( true, "Error loading sample." );

	if( sound->data != nullptr)
	{	
		::GlobalFree( sound->data );
		sound->data = nullptr;
	}

	return false;
}

// <LegoRR.exe @0047b6c0>

bool32 __cdecl Gods98::Sound3D_CreateSoundBuffer(Sound3D_SoundData* sound, bool32 simultaneous)
{
	struct {
		uint32 dwSize;
		uint32 dwFlags;
		uint32 dwBufferBytes;
		uint32 dwReserved;
		WAVEFORMATEX* lpwfxFormat;
	} dsbuf;
	uint32 soundNum;

	std::memset(&dsbuf, 0, sizeof(dsbuf));
	dsbuf.dwSize = sizeof(dsbuf);
	dsbuf.dwFlags = DSBCAPS_CTRLPAN | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRL3D |
					DSBCAPS_STATIC | DSBCAPS_MUTE3DATMAXDISTANCE;
	dsbuf.dwBufferBytes = sound->size;
	dsbuf.lpwfxFormat = sound->pwf;

	if( ((HRESULT (__stdcall*)(IDirectSound*, void*, LPDIRECTSOUNDBUFFER*, LPUNKNOWN))(*(void***)lpDSnd())[3])(lpDSnd(), &dsbuf, &sound->lpDsb3D[0], nullptr) != DS_OK )
		return false;

	sound->voice = 0;

	if( simultaneous )
	{
		for( soundNum = 1; soundNum < SOUND3D_MAXSIMULTANEOUS; soundNum++ )
		{
			if( ((HRESULT (__stdcall*)(IDirectSound*, LPDIRECTSOUNDBUFFER, LPDIRECTSOUNDBUFFER*))(*(void***)lpDSnd())[5])(lpDSnd(), sound->lpDsb3D[0], &sound->lpDsb3D[ soundNum ]) != DS_OK )
				return false;
		}
	}

	return true;
}

// <LegoRR.exe @0047b790>
bool32 __cdecl Gods98::Sound3D_SendSoundToBuffer(Sound3D_SoundData* sound)
{
	log_firstcall();

	typedef HRESULT (__stdcall *LockFn)(IDirectSoundBuffer*, DWORD, DWORD, void**, DWORD*, void**, DWORD*, DWORD);

	void*	lpvPtr1;
	DWORD	dwBytes1=0;
	void*	lpvPtr2;
	DWORD	dwBytes2=0;
	HRESULT hr;

	hr = ((LockFn)(*(void***)sound->lpDsb3D[0])[0x2c / 4])( sound->lpDsb3D[0], sound->offset, sound->size, &lpvPtr1,

		&dwBytes1, &lpvPtr2, &dwBytes2, 0);

	if( hr == DSERR_BUFFERLOST )
	{	
		sound->lpDsb3D[0]->Restore();
		hr = sound->lpDsb3D[0]->Lock( sound->offset, sound->size, &lpvPtr1,
			&dwBytes1, &lpvPtr2, &dwBytes2, 0 );
	}
	else if( hr != DS_OK)
	{	
		Error_Warn(true, "Error locking sound buffer." );

		return false;
	}

	CopyMemory( lpvPtr1, sound->data , dwBytes1 );

	if( lpvPtr2 != nullptr )
		std::memcpy( lpvPtr2, sound->data+dwBytes1, dwBytes2 );
		//CopyMemory( lpvPtr2, sound->data+dwBytes1, dwBytes2 );
	
	if( sound->lpDsb3D[0]->Unlock(lpvPtr1, dwBytes1, lpvPtr2, dwBytes2) != DS_OK)
	{	
		Error_Warn(true, "Error unlocking sound buffer." );

		return false;
	}	

	if( sound->lpDsb3D[0]->GetFrequency((DWORD*)&sound->freq) != DS_OK)
	{	
		Error_Warn(true, "Error getting sound frequency buffer." );

		return false;
	}

	if( sound->lpDsb3D[0]->GetVolume((LONG*)&sound->volume) != DS_OK)
	{	
		Error_Warn(true, "Error getting sound volume buffer." );

		return false;
	}

	return true;
}

// <LegoRR.exe @0047b8e0>
real32 __cdecl Gods98::Sound3D_GetSamplePlayTime(sint32 handle)
{

	if( handle == -1 )
		return 0.0f;

	const Sound3D_SoundData* soundData = &sound3DGlobs.soundTable[handle];

	if( soundData->flags & Sound3DFlags::SOUND3D_FLAG_STREAM )
		return ( (real32)soundData->size / (real32)soundData->avgBytesPerSec );
	else
		return ( (real32)soundData->size / (real32)soundData->pwf->nAvgBytesPerSec );
}

// <LegoRR.exe @0047b970>

bool32 __cdecl Gods98::Sound3D_Stream_Play(const char* fName, bool32 loop, sint32 volume)
{
	typedef long (__stdcall *SetPosFn)(IDirectSoundBuffer*, unsigned long);
	typedef long (__stdcall *PlayFn)(IDirectSoundBuffer*, unsigned long, unsigned long, unsigned long);
	bool32 result;
	Sound3D_StreamData *streamState;

	streamState = &sound3DGlobs.loopStreamData;
	if (loop == 0) {
		streamState = &sound3DGlobs.streamData;
	}
	if ((streamState->playing != 0) || (streamState->fileOpen != 0)) {
		Sound3D_Stream_Stop(loop);
	}
	result = Sound3D_Stream_BufferSetup(fName, loop, volume);
	if (result != 0) {
		((SetPosFn)(*(void***)(loop ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff))[0x34 / 4])(
			(loop ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff), 0);
		((PlayFn)(*(void***)(loop ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff))[0x30 / 4])(
			(loop ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff), 0, 0, 1);
		streamState->playing = 1;
		return true;
	}
	streamState->playing = 0;
	return false;
}

// <LegoRR.exe @0047ba20>

bool32 __cdecl Gods98::Sound3D_Stream_Stop(bool32 looping)
{
	Sound3D_StreamData* streamData;

	if (looping) streamData = &sound3DGlobs.loopStreamData;
	else streamData = &sound3DGlobs.streamData;

	streamData->playing = false;

	if (streamData->fileOpen) {

		((HRESULT (__stdcall*)(IDirectSoundBuffer*))(*(void***)lpDSStreamBuff(looping))[18])(lpDSStreamBuff(looping));
		WaveCloseReadFile(&streamData->wiWave.hmmio, &streamData->wiWave.pwfx);
		((ULONG (__stdcall*)(IDirectSoundBuffer*))(*(void***)lpDSStreamBuff(looping))[2])(lpDSStreamBuff(looping));

		streamData->fileOpen = false;
	}

	return true;
}

// <LegoRR.exe @0047baa0>

bool32 __cdecl Gods98::Sound3D_Stream_BufferSetup(const char* waveFName, bool32 loop, sint32 volume)
{
	struct {
		uint32 dwSize;
		uint32 dwFlags;
		uint32 dwBufferBytes;
		uint32 dwReserved;
		WAVEFORMATEX* lpwfxFormat;
	} dsbd;
	sint32 nChkErr;
	sint32 nRem;
	Sound3D_StreamData* streamData;

	if (loop) streamData = &sound3DGlobs.loopStreamData;
	else streamData = &sound3DGlobs.streamData;

	if(( nChkErr = WaveOpenFile2( waveFName, &streamData->wiWave.hmmio, &streamData->wiWave.pwfx, &streamData->wiWave.mmckInRIFF )) != 0 )
	{
		return false;
	}

	if( streamData->wiWave.pwfx->wFormatTag != WAVE_FORMAT_PCM )
	{
		WaveCloseReadFile( &streamData->wiWave.hmmio, &streamData->wiWave.pwfx );
		return false;
	}

	if(( nChkErr = WaveStartDataRead( &streamData->wiWave.hmmio, &streamData->wiWave.mmck, &streamData->wiWave.mmckInRIFF )) != 0 )
	{
		WaveCloseReadFile( &streamData->wiWave.hmmio, &streamData->wiWave.pwfx );
		return false;
	}

	streamData->wiWave.dwNotifySize = streamData->wiWave.pwfx->nSamplesPerSec * 3 * (DWORD)streamData->wiWave.pwfx->nBlockAlign;
	streamData->wiWave.dwNotifySize = streamData->wiWave.dwNotifySize / SOUND3D_NUMOFPLAYNOTIFICATIONS;
	if ((nRem = streamData->wiWave.dwNotifySize % (DWORD)streamData->wiWave.pwfx->nBlockAlign) != 0)
		streamData->wiWave.dwNotifySize += (streamData->wiWave.pwfx->nBlockAlign - nRem);
	streamData->wiWave.dwBufferSize = streamData->wiWave.dwNotifySize * SOUND3D_NUMOFPLAYNOTIFICATIONS;

	std::memset( &dsbd, 0, sizeof( dsbd ));
	dsbd.dwSize = sizeof( dsbd );
	dsbd.dwFlags = DSBCAPS_CTRLPAN | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY | DSBCAPS_GETCURRENTPOSITION2;
	dsbd.dwBufferBytes = streamData->wiWave.dwBufferSize;
	dsbd.lpwfxFormat = streamData->wiWave.pwfx;

	{
		IDirectSoundBuffer* newBuffer;
		if (((HRESULT (__stdcall*)(IDirectSound*, void*, LPDIRECTSOUNDBUFFER*, LPUNKNOWN))(*(void***)lpDSnd())[3])(lpDSnd(), &dsbd, &newBuffer, nullptr) != DS_OK) {
			return false;
		}

		if (loop) sound3DGlobs.lpDSLoopStreamBuff = newBuffer;
		else sound3DGlobs.lpDSStreamBuff = newBuffer;
	}

	((HRESULT (__stdcall*)(IDirectSoundBuffer*, LONG))(*(void***)lpDSStreamBuff(loop))[15])(lpDSStreamBuff(loop), volume);

	streamData->wiWave.bFoundEnd = false;
	streamData->wiWave.dwNextWriteOffset = 0;
	streamData->wiWave.dwNextProgressCheck = streamData->wiWave.dwNotifySize * 2;
	streamData->wiWave.bLoopFile = loop;

	Sound3D_Stream_FillDataBuffer(loop);

	streamData->wiWave.bDonePlaying = false;
	streamData->fileOpen = true;

	return true;
}

// <LegoRR.exe @0047bc30>

bool32 __cdecl Gods98::Sound3D_Stream_FillDataBuffer(bool32 looping)
{

	Sound3D_StreamData* streamData;
	uint8* lpWrite1;
	uint8* lpWrite2;
    DWORD	dwLen1, dwLen2;
    uint32	uActualBytesWritten;
    DWORD dwBytes;

	if (looping) streamData = &sound3DGlobs.loopStreamData;
	else streamData = &sound3DGlobs.streamData;

	dwBytes = streamData->wiWave.dwBufferSize;

	// This is the initial read. So we fill the entire buffer.
	// This will not wrap around so the 2nd pointers will be NULL.
    if (((HRESULT (__stdcall*)(IDirectSoundBuffer*, DWORD, DWORD, LPVOID*, LPDWORD, LPVOID*, LPDWORD, DWORD))(*(void***)lpDSStreamBuff(looping))[11])(lpDSStreamBuff(looping), 0, dwBytes, (void**)&lpWrite1, &dwLen1, (void**)&lpWrite2, &dwLen2, 0) != DS_OK) {
		return false;
	}

    WaveReadFile(streamData->wiWave.hmmio, (uint32)dwLen1, lpWrite1, &streamData->wiWave.mmck, &uActualBytesWritten);
	
	// if the number of bytes written is less than the 
	// amount we requested, we have a short file.
	if (uActualBytesWritten < dwLen1) {
		if (!streamData->wiWave.bLoopFile) {

			// we set the bFoundEnd flag if the length is less than
			// one notify period long which is when the first notification comes in.
			// The next notification will then call send a message to process a stop. 
			if (uActualBytesWritten < streamData->wiWave.dwNotifySize) streamData->wiWave.bFoundEnd = true;
			// Fill in silence for the rest of the buffer.
			//::FillMemory(lpWrite1+uActualBytesWritten, dwLen1-uActualBytesWritten, (uint8)(streamData->wiWave.pwfx->wBitsPerSample == 8 ? 128 : 0));
			std::memset(lpWrite1 + uActualBytesWritten, (uint8)(streamData->wiWave.pwfx->wBitsPerSample == 8 ? 128 : 0), dwLen1 - uActualBytesWritten);

		} else {

			// we are looping.
			uint32 uWritten = uActualBytesWritten;	// from previous call above.

			while (uWritten < dwLen1) {	

				// this will keep reading in until the buffer is full. For very short files.
				WaveStartDataRead(&streamData->wiWave.hmmio, &streamData->wiWave.mmck, &streamData->wiWave.mmckInRIFF);
				WaveReadFile(streamData->wiWave.hmmio, (uint32)dwLen1-uWritten, lpWrite1 + uWritten, &streamData->wiWave.mmck, &uActualBytesWritten);
				uWritten += uActualBytesWritten;
			}
		}
	}

	// now unlock the buffer.
	
	((HRESULT (__stdcall*)(IDirectSoundBuffer*, LPVOID, DWORD, LPVOID, DWORD))(*(void***)lpDSStreamBuff(looping))[19])(lpDSStreamBuff(looping), lpWrite1, dwLen1, nullptr, 0);
                                                                        
	{
		/// VANILLA: the original (C) falls off the end without a return value; eax then holds
		/// the compared offset, reproduced here.
		uint32 off;
		streamData->wiWave.dwNextWriteOffset += dwLen1;
		if ((off = streamData->wiWave.dwNextWriteOffset) >= streamData->wiWave.dwBufferSize)
			streamData->wiWave.dwNextWriteOffset -= (off = streamData->wiWave.dwBufferSize);

		streamData->wiWave.dwProgress = 0;
		streamData->wiWave.dwLastPos = 0;

		return off;
	}
}

// <LegoRR.exe @0047bdb0>

void __cdecl Gods98::Sound3D_Stream_CheckPosition(bool32 looping)
{

	Sound3D_StreamData* streamData;
	HRESULT hr = DS_OK;
	//DWORD hRet = 0; // (unused)
	DWORD dwPlayPos, dwWritePos, dwPlayed;
	bool32 sameLoop;

	if (looping) streamData = &sound3DGlobs.loopStreamData;
	else streamData = &sound3DGlobs.streamData;

	if (streamData->playing && streamData->fileOpen) {

		((HRESULT (__stdcall*)(IDirectSoundBuffer*, LPDWORD, LPDWORD))(*(void***)(looping ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff))[4])((looping ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff), &dwPlayPos, &dwWritePos);

		if (dwPlayPos < streamData->wiWave.dwLastPos) dwPlayed = streamData->wiWave.dwBufferSize + dwPlayPos - streamData->wiWave.dwLastPos;
		else dwPlayed = dwPlayPos - streamData->wiWave.dwLastPos;
		
		streamData->wiWave.dwProgress += dwPlayed;
		streamData->wiWave.dwLastPos = dwPlayPos;	
		sameLoop = false;

		while (streamData->wiWave.dwProgress > streamData->wiWave.dwNextProgressCheck) {

			// A play notification has been received.
			uint8* lpWrite1;
			DWORD dwWrite1;
			uint32 cbActual = 0;
			
			//ON NEXT NOTIFICATION, IF DONE PLAYING IS SET STOP THE SOUND
			if (streamData->wiWave.bDonePlaying && !sameLoop) {
				Sound3D_Stream_Stop(looping);
				break;
			}

			sameLoop = true;

			// If the entire file has been read into the buffer, bFoundEnd will be TRUE.
			if (!streamData->wiWave.bFoundEnd) {	
				// read in more of the file.
				
				// Reduce useless debug messages:
				//Error_DebugF("Next write pos = %i\n", streamData->wiWave.dwNextWriteOffset);
				//Error_DebugF("Write size     = %i\n\n", streamData->wiWave.dwNotifySize);

				// Lock the buffer.
				if (DS_OK != ((HRESULT (__stdcall*)(IDirectSoundBuffer*, DWORD, DWORD, LPVOID*, LPDWORD, LPVOID*, LPDWORD, DWORD))(*(void***)(looping ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff))[11])((looping ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff), streamData->wiWave.dwNextWriteOffset, streamData->wiWave.dwNotifySize, (void**)&lpWrite1, &dwWrite1, NULL, NULL, 0)) {
					Error_Warn(true, "Cannot lock stream buffer." );
					return;
				}
				
				// now read the file. 
				WaveReadFile(streamData->wiWave.hmmio, dwWrite1, lpWrite1, &streamData->wiWave.mmck, &cbActual);

				//	if cbActual is less than the amount asked for, we may have
				//	reached end of file. If we are looping, we will simply read the 
				//	file in again until we have written dwWrite1 bytes into the buffer.
				//	If not looping we fill with silence.
				if ((DWORD)cbActual < dwWrite1) {
					if (!streamData->wiWave.bLoopFile) {

						streamData->wiWave.bFoundEnd = true;
						// fill up the rest of the buffer with silence.
						/// BEWARE: FillMemory swaps the last two arguments when compared to memset.
						//::FillMemory(lpWrite1 + cbActual, (uint32)dwWrite1 - cbActual, (uint8)(streamData->wiWave.pwfx->wBitsPerSample == 8 ? 128 : 0));
						std::memset(lpWrite1 + cbActual, (uint8)(streamData->wiWave.pwfx->wBitsPerSample == 8 ? 128 : 0), (uint32)dwWrite1 - cbActual);

					} else {
						
						// we're looping. Read in the file again.
						sint32 nChkErr = 0;
						uint32 cbWritten = cbActual;	// from previous call above.
						
						while (cbWritten < (uint32)dwWrite1) {	// write only one notification worth.

							// this will keep reading in until the buffer is full. For very short files.
							WaveStartDataRead( &streamData->wiWave.hmmio, &streamData->wiWave.mmck, &streamData->wiWave.mmckInRIFF );
							WaveReadFile( streamData->wiWave.hmmio, (uint32)dwWrite1-cbWritten,
													lpWrite1 + cbWritten, &streamData->wiWave.mmck, &cbActual );
							cbWritten += cbActual;
						}
					}
				}

				//unlock now
				((HRESULT (__stdcall*)(IDirectSoundBuffer*, LPVOID, DWORD, LPVOID, DWORD))(*(void***)(looping ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff))[19])((looping ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff), lpWrite1, dwWrite1, nullptr, 0);
				// setup the nextwrite offset.
				streamData->wiWave.dwNextWriteOffset += dwWrite1;
				//check += dwWrite1;
				streamData->wiWave.dwNextProgressCheck += dwWrite1;
				//if (check >= streamData->wiWave.dwBufferSize)
				//	lastCheckWrap = true;
				if (streamData->wiWave.dwNextWriteOffset >= streamData->wiWave.dwBufferSize) streamData->wiWave.dwNextWriteOffset -= streamData->wiWave.dwBufferSize;

			} else {

				// We have read in the whole file. We will keep filling in silence
				// in the buffer to allow the remaining sound bytes filled earlier 
				// to be played. 
				
				// Allow the rest of the bytes to be played and fill here
				// with silence. The next notification will quit the while loop.
				((HRESULT (__stdcall*)(IDirectSoundBuffer*, DWORD, DWORD, LPVOID*, LPDWORD, LPVOID*, LPDWORD, DWORD))(*(void***)(looping ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff))[11])((looping ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff), streamData->wiWave.dwNextWriteOffset, streamData->wiWave.dwNotifySize, (void**)&lpWrite1, &dwWrite1, nullptr, nullptr, 0);
				/// BEWARE: FillMemory swaps the last two arguments when compared to memset.
				//::FillMemory( lpWrite1, dwWrite1, (uint8)(streamData->wiWave.pwfx->wBitsPerSample == 8 ? 128 : 0) );
				std::memset( lpWrite1, (uint8)(streamData->wiWave.pwfx->wBitsPerSample == 8 ? 128 : 0), dwWrite1 );

				hr = ((HRESULT (__stdcall*)(IDirectSoundBuffer*, LPVOID, DWORD, LPVOID, DWORD))(*(void***)(looping ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff))[19])((looping ? sound3DGlobs.lpDSLoopStreamBuff : sound3DGlobs.lpDSStreamBuff), lpWrite1, dwWrite1, nullptr, 0);
				
				// We don't want to cut off the sound before it's done playing.
				//ON NEXT NOTIFICATION, IF DONE PLAYING IS SET STOP THE SOUND
				if (streamData->wiWave.mmckInRIFF.cksize > streamData->wiWave.dwNotifySize &&
					streamData->wiWave.dwProgress >= streamData->wiWave.mmckInRIFF.cksize - streamData->wiWave.dwNotifySize) {

					streamData->wiWave.bDonePlaying = true;

				} else if (streamData->wiWave.dwProgress >= streamData->wiWave.mmckInRIFF.cksize) {
					// for short files.
					streamData->wiWave.bDonePlaying = true;
				}
				
				streamData->wiWave.dwNextProgressCheck += dwWrite1;
			}
		}
	}
}

// <LegoRR.exe @0047c0c0>
bool32 __cdecl Gods98::Sound3D_D3DVectorEqual(const Vector3F* a, const Vector3F* b)
{
	if (a->x == b->x && a->y == b->y && a->z == b->z) {
		return 1;
	}
	return 0;
}

// <LegoRR.exe @0047c100>
real32 __cdecl Gods98::Sound3D_SetRollOffFactor(real32 rollOff)
{

	if (Sound3D_Initialised()) {

		if( rollOff < DS3D_MINROLLOFFFACTOR )
			rollOff = DS3D_MINROLLOFFFACTOR;

		if( rollOff > DS3D_MAXROLLOFFFACTOR )
			rollOff = DS3D_MAXROLLOFFFACTOR;
		
		lp3DListenerInfo()->SetRolloffFactor( rollOff, DS3D_IMMEDIATE );
	}

	return rollOff;
}

// <LegoRR.exe: no separate copy>
sint32 __cdecl Gods98::Sound3D_MinVolume(void)
{

	static_assert(DSBVOLUME_MIN == -10000, "DSBVOLUME_MIN does not match that of LegoRR");
	return DSBVOLUME_MIN;
}

#pragma endregion
