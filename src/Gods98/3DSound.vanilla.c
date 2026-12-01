/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"
#include <stdio.h>

/* vcmatch-c @0047b030 */
// <LegoRR.exe @0047ad70>
sint32 __cdecl Sound3D_Play2(sint32 play, void* frame, sint32 soundTableIndex, bool32 loop, const void* wPos)
{
	/* Gods98 is C: every COM call goes through lpVtbl, reloaded before each call. */
	#define P2_VT(p) (*(void***)(p))
	struct P2_Vector3F { real32 x; real32 y; real32 z; };
	struct P2_SoundData { char fName[0x104]; uint32 size; uint32 avgBytesPerSec; uint32 freq; sint32 volume; uint32 offset; void* data; void* pwf;
		void* lpDsb3D[3]; uint32 voice; uint32 flags; };
	struct P2_Globs { char _pad0[8]; void* lp3DListenerInfo; char _pad1[0xd4 - 0xc]; real32 minDistanceForAttentuation; real32 maxDistance;
		char _pad2[0xe0 - 0xdc]; struct P2_SoundData soundTable[600]; bool32 intialised; };
	extern struct P2_Globs sound3DGlobs;
	extern const unsigned char IID_IDirectSound3DBuffer[16];
	extern const char* __cdecl File_VerifyFilename(const char* filename);
	extern bool32 __cdecl File_GetCDFilePath(char* path, const char* fname);
	extern bool32 __cdecl Sound3D_Stream_Play(const char* fName, bool32 loop, sint32 volume);
	extern bool32 __cdecl Sound3D_CheckAlreadyExists(void* frame, void* sound3DBuff);
	extern void __cdecl Sound3D_AttachSound(void* frame, void* sound3DBuff);
	extern void __cdecl Sound3D_AddSoundRecord(void* frame, void* soundBuff, void* sound3DBuff);
	extern void __cdecl Sound3D_SetWorldPos(void* sound3DBuff, const void* wPos, const void* vel);
	void* soundBuff;
	void* sound3DBuff;
	void* root;
	struct P2_Vector3F cPos;
	struct P2_SoundData* sound;

	if (sound3DGlobs.intialised && soundTableIndex != -1) {
		sound = &sound3DGlobs.soundTable[soundTableIndex];

		if (sound->flags & 0x2) {
			if (sound->flags & 0x8) {
				const char* hdFileName = File_VerifyFilename(sound->fName);
				const char* useFile = NULL;
				char cdFileName[0x104];
				FILE* mfp;
				if (mfp = fopen(hdFileName, "r")) {
					useFile = hdFileName;
					fclose(mfp);
				}
				else if (File_GetCDFilePath(cdFileName, sound->fName)) {
					useFile = cdFileName;
				}
				if (useFile) {
					Sound3D_Stream_Play(useFile, loop, sound->volume);
					return (soundTableIndex * 3);
				}
				else return -1;
			}

			if (sound->flags & 0x4) {
				if (++sound->voice >= 3)
					sound->voice = 0;
				soundBuff = sound->lpDsb3D[sound->voice];
			}
			else
				soundBuff = sound->lpDsb3D[0];

			((long (__stdcall*)(void*, const void*, void**))P2_VT(soundBuff)[0])(soundBuff, IID_IDirectSound3DBuffer, &sound3DBuff);

			{
				sint32 volume = sound->volume;
				if (play == 2) volume -= 800;
				((long (__stdcall*)(void*, long))P2_VT(soundBuff)[15])(soundBuff, volume);
			}

			((long (__stdcall*)(void*, real32, uint32))P2_VT(sound3DBuff)[17])(sound3DBuff, sound3DGlobs.minDistanceForAttentuation, 1);
			((long (__stdcall*)(void*, real32, uint32))P2_VT(sound3DBuff)[16])(sound3DBuff, sound3DGlobs.maxDistance, 1);

			if (0 == play) {
				((long (__stdcall*)(void*, uint32, uint32))P2_VT(sound3DBuff)[18])(sound3DBuff, 0, 1);
				((long (__stdcall*)(void*, void**))P2_VT(frame)[26])(frame, &root);
				Sound3D_CheckAlreadyExists(frame, sound3DBuff);
				Sound3D_AttachSound(frame, sound3DBuff);
				Sound3D_AddSoundRecord(frame, soundBuff, sound3DBuff);
				((long (__stdcall*)(void*, void*, struct P2_Vector3F*))P2_VT(frame)[24])(frame, root, &cPos);
				((long (__stdcall*)(void*, real32, real32, real32, uint32))P2_VT(sound3DBuff)[19])(sound3DBuff, cPos.x, cPos.y, cPos.z, 1);
				((unsigned long (__stdcall*)(void*))P2_VT(root)[2])(root);
			}
			else if (1 == play) {
				((long (__stdcall*)(void*, uint32, uint32))P2_VT(sound3DBuff)[18])(sound3DBuff, 0, 1);
				Sound3D_SetWorldPos(sound3DBuff, wPos, NULL);
				Sound3D_CheckAlreadyExists(NULL, sound3DBuff);
				Sound3D_AddSoundRecord(NULL, soundBuff, sound3DBuff);
			}
			else if (2 == play) {
				((long (__stdcall*)(void*, uint32, uint32))P2_VT(sound3DBuff)[18])(sound3DBuff, 2, 1);
				Sound3D_CheckAlreadyExists(NULL, sound3DBuff);
				Sound3D_AddSoundRecord(NULL, soundBuff, sound3DBuff);
			}

			((long (__stdcall*)(void*))P2_VT(sound3DGlobs.lp3DListenerInfo)[17])(sound3DGlobs.lp3DListenerInfo);

			((long (__stdcall*)(void*, uint32))P2_VT(soundBuff)[13])(soundBuff, 0);
			if (loop)
				((long (__stdcall*)(void*, uint32, uint32, uint32))P2_VT(soundBuff)[12])(soundBuff, 0, 0, 1);
			else
				((long (__stdcall*)(void*, uint32, uint32, uint32))P2_VT(soundBuff)[12])(soundBuff, 0, 0, 0);

			return ((soundTableIndex * 3) + sound->voice);
		}
	}
	#undef P2_VT
	return -1;
}
/* end @0047b030 */
