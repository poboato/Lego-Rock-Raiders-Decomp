// Sound.cpp : 
//

#include "../platform/windows.h"
#include "../platform/d3drm.h"
#include "../platform/dsound.h"
#include "../platform/timeapi.h"
#include <windowsx.h>
#include <mmsystem.h>

#include "Errors.h"
#include "Main.h"
#include "3DSound.h"

#include "Sound.h"

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define SOUND_MUSICUPDATEDELAY	4000	// Wait 4 seconds before performing update checks.

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

//extern SND sndTbl[MAX_SAMPLES];

namespace Gods98 {
// <LegoRR.exe @00544868>
__declspec(selectany) Sound_Globs soundGlobs = { 0 };
// <LegoRR.exe @00576500>
__declspec(selectany) char mciReturn[MCI_RETURN_SIZE] = { 0 };
}

static bool _cdOpen     = false;  // The cdaudio device is currently assumed to be open.
static bool _cdError    = false;  // A cdaudio error was reported (set, but never read).
static bool _cdPlaying  = false;  // The cdaudio device is currently assumed to be playing (and open).
//static bool _cdMusicFix = false;  // The dll housing mciSendStringA is assigned to be the Musix Fix winmm.dll (which has some bugs).
static uint32 _cdTrackCount  = 0; // The number of tracks detected by the cdaudio device.
static uint32 _cdClosingTime = 0; // If non-zero, then the time at which the cdaudio device was stopped.
                                  // Wait a bit longer from this point then close the device.

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00488b50>

bool32 __cdecl Gods98::Sound_Initialise(bool32 nosound)
{
	soundGlobs.initialised = !nosound;
	soundGlobs.loopCDTrack = -1;
	
	if (nosound)
		return true;
	
	return Sound3D_Initialise(Main_hWnd()) ? 1 : 0;
}

// <LegoRR.exe @00488b90>
bool32 __cdecl Gods98::Sound_IsInitialised(void)
{

	return (soundGlobs.initialised && Sound3D_Initialised());
}

// <LegoRR.exe @00488bb0>

bool32 __cdecl Gods98::Sound_PlayCDTrack(uint32 track, SoundMode mode, SoundCDStopCallback StopCallback)
{

	bool32 result = soundGlobs.initialised; // == false on the early path, already in eax

	if (result) {
		if (mode == SoundMode::Loop) {
			soundGlobs.loopCDTrack = true;
		}
		soundGlobs.currTrack = track;
		soundGlobs.CDStopCallback = StopCallback;
		result = Play_CDTrack(track);
	}

	return result;

}

// <LegoRR.exe @00488bf0>

bool32 __cdecl Gods98::Sound_StopCD(void)
{
	// The original C function fell off the end when not initialised, returning eax (== 0) as is.
	bool32 result = soundGlobs.initialised;
	if (soundGlobs.initialised) {
		return Stop_CDTrack();
	}
	return result;
}

// <LegoRR.exe @00488c00>
void __cdecl Gods98::Sound_Update(bool32 cdtrack)
{
	log_firstcall();

	if (soundGlobs.initialised) {

		const uint32 time = ((uint32 (*)(void))*(void**)0x76e594)();

		if (time > (soundGlobs.s_Update_lastUpdate + SOUND_MUSICUPDATEDELAY)) {

			if (cdtrack) {
				if (!Status_CDTrack(soundGlobs.currTrack)) {
					if (soundGlobs.loopCDTrack) Restart_CDTrack(soundGlobs.currTrack);
					if (soundGlobs.CDStopCallback) soundGlobs.CDStopCallback();
				}
			}
			soundGlobs.s_Update_lastUpdate = time;
		}
	}
}

// <LegoRR.exe @00488c70>
sint32 __cdecl Gods98::WaveOpenFile(void* fileData, uint32 fileSize,
				OUT HMMIO* phmmioIn, OUT WAVEFORMATEX** ppwfxInfo, OUT MMCKINFO* pckInRIFF)
{
	MMCKINFO        ckIn;           // chunk info. for general use.
	PCMWAVEFORMAT   pcmWaveFormat;  // Temp PCM structure to load in.       
	uint16            cbExtraAlloc;   // Extra bytes for waveformatex
	MMIOINFO		mmioInfo;		// For loading from memory...

	// Initialization...
	*ppwfxInfo = nullptr;
	sint32 nError = 0; // Return value.
	HMMIO hmmioIn = nullptr;

	std::memset(&mmioInfo, 0, sizeof(MMIOINFO));
	mmioInfo.fccIOProc = FOURCC_MEM;
	mmioInfo.pchBuffer = (HPSTR)fileData;
	mmioInfo.cchBuffer = fileSize;
	
	//	if ((hmmioIn = ::mmioOpenA(pszFileName, nullptr, MMIO_ALLOCBUF | MMIO_READ)) == nullptr)
	if ((hmmioIn = ::mmioOpenA(nullptr, &mmioInfo, MMIO_ALLOCBUF | MMIO_READ)) == nullptr)
	{
		nError = ER_CANNOTOPEN;
		goto ERROR_READING_WAVE;
	}
	
	if ((nError = (sint32)::mmioDescend(hmmioIn, pckInRIFF, nullptr, 0)) != 0)
	{
		goto ERROR_READING_WAVE;
	}

	if ((pckInRIFF->ckid != FOURCC_RIFF) || (pckInRIFF->fccType != mmioFOURCC('W', 'A', 'V', 'E')))
	{
		nError = ER_NOTWAVEFILE;
		goto ERROR_READING_WAVE;
	}
	
	/* Search the input file for for the 'fmt ' chunk.     */
	ckIn.ckid = mmioFOURCC('f', 'm', 't', ' ');
	if ((nError = (sint32)::mmioDescend(hmmioIn, &ckIn, pckInRIFF, MMIO_FINDCHUNK)) != 0)
	{
		goto ERROR_READING_WAVE;                
	}
	
	/* Expect the 'fmt' chunk to be at least as large as <PCMWAVEFORMAT>;
	* if there are extra parameters at the end, we'll ignore them */
	
	if (ckIn.cksize < (sint32) sizeof(PCMWAVEFORMAT))
	{
		nError = ER_NOTWAVEFILE;
		goto ERROR_READING_WAVE;
	}
	
	/* Read the 'fmt ' chunk into <pcmWaveFormat>.*/     
	if (::mmioRead(hmmioIn, (HPSTR) &pcmWaveFormat, (sint32) sizeof(pcmWaveFormat)) != (sint32) sizeof(pcmWaveFormat))
	{
		nError = ER_CANNOTREAD;
		goto ERROR_READING_WAVE;
	}

	// Ok, allocate the waveformatex, but if its not pcm
	// format, read the next word, and thats how many extra
	// bytes to allocate.
	if (pcmWaveFormat.wf.wFormatTag == WAVE_FORMAT_PCM)
	{
		cbExtraAlloc = 0;
	}
	else
	{
		// Read in length of extra bytes.
		if (::mmioRead(hmmioIn, (LPTSTR) &cbExtraAlloc,
			(sint32) sizeof(cbExtraAlloc)) != (sint32) sizeof(cbExtraAlloc))
		{
			nError = ER_CANNOTREAD;
			goto ERROR_READING_WAVE;
		}
		
	}
	
	// Ok, now allocate that waveformatex structure.
	if ((*ppwfxInfo = (WAVEFORMATEX*)::GlobalAlloc(GMEM_FIXED, sizeof(WAVEFORMATEX)+cbExtraAlloc)) == nullptr)
	{
		nError = ER_MEM;
		goto ERROR_READING_WAVE;
	}
	
	// Copy the bytes from the pcm structure to the waveformatex structure
	std::memcpy(*ppwfxInfo, &pcmWaveFormat, sizeof(pcmWaveFormat));
	(*ppwfxInfo)->cbSize = cbExtraAlloc;
	
	// Now, read those extra bytes into the structure, if cbExtraAlloc != 0.
	if (cbExtraAlloc != 0)
	{
		if (::mmioRead(hmmioIn, (LPTSTR) (((uint8*)&((*ppwfxInfo)->cbSize))+sizeof(cbExtraAlloc)),
			(sint32) (cbExtraAlloc)) != (sint32) (cbExtraAlloc))
		{
			nError = ER_NOTWAVEFILE;
			goto ERROR_READING_WAVE;
		}
	}
	
	/* Ascend the input file out of the 'fmt ' chunk. */                                                            
	if ((nError = ::mmioAscend(hmmioIn, &ckIn, 0)) != 0)
	{
		goto ERROR_READING_WAVE;
		
	}
	
	goto TEMPCLEANUP;               

ERROR_READING_WAVE:
	if (*ppwfxInfo != nullptr)
	{
		::GlobalFree(*ppwfxInfo);
		*ppwfxInfo = nullptr;
	}               

	if (hmmioIn != nullptr)
	{
		::mmioClose(hmmioIn, 0);
		hmmioIn = nullptr;
	}
	
TEMPCLEANUP:
	*phmmioIn = hmmioIn;

	return(nError);
}

// <LegoRR.exe @00488e70>
uint32 __cdecl Gods98::GetWaveAvgBytesPerSec(const char* pszFileName)
{

	MMCKINFO        ckIn;           // chunk info. for general use.
	PCMWAVEFORMAT   pcmWaveFormat;  // Temp PCM structure to load in.
	uint32 avgBytesPerSec = 0;
	MMCKINFO		pckInRIFF;

	// Initialization...
	sint32 nError = 0;
	HMMIO hmmioIn = nullptr;
	
	if ((hmmioIn = ::mmioOpenA(const_cast<char*>(pszFileName), nullptr, MMIO_READ)) == nullptr)
	{
		nError = ER_CANNOTOPEN;
		goto ERROR_READING_WAVE;
	}

	if ((nError = (sint32)::mmioDescend(hmmioIn, &pckInRIFF, nullptr, 0)) != 0)
	{
		goto ERROR_READING_WAVE;
	}

	if ((pckInRIFF.ckid != FOURCC_RIFF) || (pckInRIFF.fccType != mmioFOURCC('W', 'A', 'V', 'E')))
	{
		nError = ER_NOTWAVEFILE;
		goto ERROR_READING_WAVE;
	}
			
	/* Search the input file for for the 'fmt ' chunk.     */
    ckIn.ckid = mmioFOURCC('f', 'm', 't', ' ');
    if ((nError = (sint32)::mmioDescend(hmmioIn, &ckIn, &pckInRIFF, MMIO_FINDCHUNK)) != 0)
	{
		goto ERROR_READING_WAVE;
	}
					
	/* Expect the 'fmt' chunk to be at least as large as <PCMWAVEFORMAT>;
    * if there are extra parameters at the end, we'll ignore them */
    
    if (ckIn.cksize < (sint32) sizeof(PCMWAVEFORMAT))
	{
		nError = ER_NOTWAVEFILE;
		goto ERROR_READING_WAVE;
	}
															
	/* Read the 'fmt ' chunk into <pcmWaveFormat>.*/     
    if (::mmioRead(hmmioIn, (HPSTR) &pcmWaveFormat, (sint32) sizeof(pcmWaveFormat)) != (sint32) sizeof(pcmWaveFormat))
	{
		nError = ER_CANNOTREAD;
		goto ERROR_READING_WAVE;
	}
	
	avgBytesPerSec = pcmWaveFormat.wf.nAvgBytesPerSec;

ERROR_READING_WAVE:
	if (hmmioIn != nullptr)
	{
		::mmioClose(hmmioIn, 0);
		hmmioIn = nullptr;
	}

	return avgBytesPerSec;
}

// <LegoRR.exe @00488f10>
sint32 __cdecl Gods98::WaveOpenFile2(IN const char* pszFileName,
				OUT HMMIO* phmmioIn, OUT WAVEFORMATEX** ppwfxInfo, OUT MMCKINFO* pckInRIFF)
{
	MMCKINFO        ckIn;           // chunk info. for general use.
	PCMWAVEFORMAT   pcmWaveFormat;  // Temp PCM structure to load in.       
	uint16          cbExtraAlloc;   // Extra bytes for waveformatex

	// Initialization...
	*ppwfxInfo = nullptr;
	sint32 nError = 0; // Return value.
	HMMIO hmmioIn = nullptr;
	
	if ((hmmioIn = ::mmioOpenA(const_cast<char*>(pszFileName), nullptr, MMIO_ALLOCBUF | MMIO_READ)) == nullptr)
	{
		nError = ER_CANNOTOPEN;
		goto ERROR_READING_WAVE;
	}

	if ((nError = (sint32)::mmioDescend(hmmioIn, pckInRIFF, nullptr, 0)) != 0)
	{
		goto ERROR_READING_WAVE;
	}

	if ((pckInRIFF->ckid != FOURCC_RIFF) || (pckInRIFF->fccType != mmioFOURCC('W', 'A', 'V', 'E')))
	{
		nError = ER_NOTWAVEFILE;
		goto ERROR_READING_WAVE;
	}
			
	/* Search the input file for for the 'fmt ' chunk.     */
    ckIn.ckid = mmioFOURCC('f', 'm', 't', ' ');
    if ((nError = (sint32)::mmioDescend(hmmioIn, &ckIn, pckInRIFF, MMIO_FINDCHUNK)) != 0)
	{
		goto ERROR_READING_WAVE;                
	}
					
	/* Expect the 'fmt' chunk to be at least as large as <PCMWAVEFORMAT>;
    * if there are extra parameters at the end, we'll ignore them */
    
    if (ckIn.cksize < (sint32) sizeof(PCMWAVEFORMAT))
	{
		nError = ER_NOTWAVEFILE;
		goto ERROR_READING_WAVE;
	}
															
	/* Read the 'fmt ' chunk into <pcmWaveFormat>.*/     
    if (::mmioRead(hmmioIn, (HPSTR) &pcmWaveFormat, (sint32) sizeof(pcmWaveFormat)) != (sint32) sizeof(pcmWaveFormat))
	{
		nError = ER_CANNOTREAD;
		goto ERROR_READING_WAVE;
	}

	// Ok, allocate the waveformatex, but if its not pcm
	// format, read the next word, and thats how many extra
	// bytes to allocate.
	if (pcmWaveFormat.wf.wFormatTag == WAVE_FORMAT_PCM)
	{
		cbExtraAlloc = 0;
	}
	else
	{
		// Read in length of extra bytes.
		if (::mmioRead(hmmioIn, (LPTSTR) &cbExtraAlloc,
			(sint32) sizeof(cbExtraAlloc)) != (sint32) sizeof(cbExtraAlloc))
		{
			nError = ER_CANNOTREAD;
			goto ERROR_READING_WAVE;
		}

	}
							
	// Ok, now allocate that waveformatex structure.
	if ((*ppwfxInfo = (WAVEFORMATEX*)::GlobalAlloc(GMEM_FIXED, sizeof(WAVEFORMATEX)+cbExtraAlloc)) == nullptr)
	{
		nError = ER_MEM;
		goto ERROR_READING_WAVE;
	}

	// Copy the bytes from the pcm structure to the waveformatex structure
	std::memcpy(*ppwfxInfo, &pcmWaveFormat, sizeof(pcmWaveFormat));
	(*ppwfxInfo)->cbSize = cbExtraAlloc;

	// Now, read those extra bytes into the structure, if cbExtraAlloc != 0.
	if (cbExtraAlloc != 0)
	{
		if (::mmioRead(hmmioIn, (LPTSTR) (((uint8*)&((*ppwfxInfo)->cbSize))+sizeof(cbExtraAlloc)),
			(sint32) (cbExtraAlloc)) != (sint32) (cbExtraAlloc))
		{
			nError = ER_NOTWAVEFILE;
			goto ERROR_READING_WAVE;
		}
	}

	/* Ascend the input file out of the 'fmt ' chunk. */                                                            
	if ((nError = ::mmioAscend(hmmioIn, &ckIn, 0)) != 0)
	{
		goto ERROR_READING_WAVE;

	}

	goto TEMPCLEANUP;               

ERROR_READING_WAVE:
	if (*ppwfxInfo != nullptr)
	{
		::GlobalFree(*ppwfxInfo);
		*ppwfxInfo = nullptr;
	}               

	if (hmmioIn != nullptr)
	{
		::mmioClose(hmmioIn, 0);
		hmmioIn = nullptr;
	}
	
TEMPCLEANUP:
	*phmmioIn = hmmioIn;

	return(nError);
}

// <LegoRR.exe @004890c0>
sint32 __cdecl Gods98::WaveStartDataRead(HMMIO* phmmioIn, MMCKINFO* pckIn, MMCKINFO* pckInRIFF)
{

	sint32 nError = 0;
	
	// Do a nice little seek...
	if ((nError = ::mmioSeek(*phmmioIn, pckInRIFF->dwDataOffset + sizeof(FOURCC), SEEK_SET)) == -1)
	{
		nError = 1;
	}

	nError = 0;
	//      Search the input file for for the 'data' chunk.
	pckIn->ckid = mmioFOURCC('d', 'a', 't', 'a');
	if ((nError = ::mmioDescend(*phmmioIn, pckIn, pckInRIFF, MMIO_FINDCHUNK)) != 0)
	{
		//goto ERROR_READING_WAVE;
	}

	//goto CLEANUP;

//ERROR_READING_WAVE:

//CLEANUP:        
	return(nError);
}

// <LegoRR.exe @00489100>

sint32 __cdecl Gods98::WaveReadFile(IN HMMIO hmmioIn, IN uint32 cbRead, OUT uint8* pbDest,
				IN MMCKINFO* pckIn, OUT uint32* cbActualRead)
{
	MMIOINFO  mmioinfoIn; // current status of <hmmioIn>
	uint32 cT, cbDataIn;

	sint32 nError = 0;

	if ((nError = (::mmioGetInfo(hmmioIn, &mmioinfoIn, 0) != 0)) != 0)
		goto ERROR_CANNOT_READ;

	cbDataIn = cbRead;
	if (cbDataIn > pckIn->cksize)
		cbDataIn = pckIn->cksize;

	pckIn->cksize -= cbDataIn;

	for (cT = 0; cT < cbDataIn; cT++)
	{
		if (mmioinfoIn.pchNext == mmioinfoIn.pchEndRead)
		{
			if ((nError = ::mmioAdvance(hmmioIn, &mmioinfoIn, MMIO_READ)) != 0)
				goto ERROR_CANNOT_READ;
			if (mmioinfoIn.pchNext == mmioinfoIn.pchEndRead)
			{
				nError = ER_CORRUPTWAVEFILE;
				goto ERROR_CANNOT_READ;
			}
		}
		*((uint8*)pbDest+cT) = *(uint8*)(mmioinfoIn.pchNext++);
	}

	if ((nError = ::mmioSetInfo(hmmioIn, &mmioinfoIn, 0)) != 0)
		goto ERROR_CANNOT_READ;

	*cbActualRead = cbDataIn;
	goto CLEANUP;

ERROR_CANNOT_READ:
	*cbActualRead = 0;

CLEANUP:
	return nError;
}

// <LegoRR.exe @004891d0>
sint32 __cdecl Gods98::WaveCloseReadFile(IN HMMIO* phmmio, IN WAVEFORMATEX** ppwfxSrc)
{

	if (*ppwfxSrc != nullptr)
	{
		::GlobalFree(*ppwfxSrc);
		*ppwfxSrc = nullptr;
	}

	if (*phmmio != nullptr)
	{
		::mmioClose(*phmmio, 0);
		*phmmio = nullptr;
	}

	return(0);
}

// <LegoRR.exe @00489210>

BOOL __cdecl Gods98::Restart_CDTrack(sint32 track)
{
	CHAR mciCommand[100];

	wsprintfA(mciCommand, "play cdaudio from %i", track + 1);
	soundGlobs.mciErr = mciSendStringA(mciCommand, mciReturn, 200, (HWND)0x0);
	if (soundGlobs.mciErr != 0) {
		ReportCDError();
		return 0;
	}
	return TRUE;
}

// <LegoRR.exe @00489260>
void __cdecl Gods98::ReportCDError(void)
{
	log_firstcall();

	::mciGetErrorStringA(soundGlobs.mciErr, mciReturn, sizeof(mciReturn));

}

// <LegoRR.exe @00489280>

bool32 __cdecl Gods98::Status_CDTrack(sint32 track)
{
	char buff[100];

	track++;
	std::sprintf(buff, "status cdaudio mode");
	soundGlobs.mciErr = mciSendStringA(buff, mciReturn, 200, (HWND)0x0);
	if (::_stricmp(mciReturn, "stopped") == 0) goto fail;
	std::sprintf(buff, "status cdaudio current track");
	soundGlobs.mciErr = mciSendStringA(buff, mciReturn, 200, (HWND)0x0);
	if (std::atoi(mciReturn) > track) {
	fail:
		ReportCDError();
		return false;
	}
	return true;
}

// <LegoRR.exe @00489330>

bool32 __cdecl Gods98::Play_CDTrack(sint32 track)
{
	soundGlobs.mciErr = mciSendStringA("open cdaudio", mciReturn, 200, NULL);
	if (soundGlobs.mciErr == 0) {
		soundGlobs.mciErr = mciSendStringA("set cdaudio time format tmsf", mciReturn, 200, NULL);
		if (soundGlobs.mciErr == 0) {
			Restart_CDTrack(track);
		}
	}
	if (soundGlobs.mciErr != 0) {
		ReportCDError();
		return false;
	}
	return true;
}

// <LegoRR.exe @004893a0>

bool32 __cdecl Gods98::Stop_CDTrack(void)
{
	soundGlobs.mciErr = mciSendStringA("stop cdaudio", mciReturn, 200, NULL);
	if (soundGlobs.mciErr == 0) {
		soundGlobs.mciErr = mciSendStringA("close cdaudio", mciReturn, 200, NULL);
	}
	if (soundGlobs.mciErr != 0) {
		ReportCDError();
		return false;
	}
	return true;
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace Gods98
{
// <LegoRR.exe @005765c8>
__declspec(selectany) char unused_005765c8[24] = { 0 };
}
