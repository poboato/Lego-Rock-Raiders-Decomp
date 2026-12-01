// Movie.cpp : Definitions file for the C++ Movie implementation and C wrapper.
//

#include "DirectDraw.h"
#include "Draw.h"
#include "Errors.h"
#include "Files.h"
#include "Main.h"

#include "Movie.hpp"
#include "Movie.h"

/**********************************************************************************
 ******** Class Functions
 **********************************************************************************/

#pragma region Class Functions

// <LegoRR.exe: no separate copy>
bool Gods98::G98CMovie::InitSample(IAMMultiMediaStream* lpAMMMStream)
{
	log_firstcall();

	this->m_err = lpAMMMStream->GetMediaStream(MSPID_PrimaryVideo, &this->m_sampleBaseStream);
	if (this->m_err < 0) goto fail;

	this->m_err = this->m_sampleBaseStream->QueryInterface(IID_IDirectDrawMediaStream, (void**)&this->m_sampleStream);
	if (this->m_err < 0) goto fail;

	this->m_err = this->m_sampleStream->CreateSample(nullptr, nullptr, 0, &this->m_sample);
	if (this->m_err < 0) goto fail;

	this->m_err = this->m_sample->GetSurface(&this->m_baseSurf, reinterpret_cast<RECT*>(&this->m_movieRect));
	if (this->m_err < 0) goto fail;

	this->m_err = this->m_baseSurf->QueryInterface(IID_IDirectDrawSurface3, (void**)&this->m_surf);
	if (this->m_err < 0) goto fail;

	/// NOTE: THIS LINE RIGHT HERE!!
	///       Calling it even once will somehow speed up game data loading time by 300-400%!!!
	this->m_err = lpAMMMStream->SetState(STREAMSTATE_RUN);
	if (this->m_err < 0) {
fail:
		this->m_sampleBaseStream->Release();
		this->m_sampleStream->Release();
		this->m_sample->Release();
		this->m_baseSurf->Release();
		return SUCCEEDED(this->m_err) ? true : false;
	}
	return true;
}

// <LegoRR.exe: no separate copy>
bool Gods98::G98CMovie::OpenAMStream(const char* fName, IAMMultiMediaStream** lplpAMMMStream, IDirectDraw2* ddraw2)
{
	log_firstcall();

	IAMMultiMediaStream* amMMStream;

	wchar_t wFileName[MAX_PATH /*260*/];

	HRESULT r = ::CoCreateInstance(CLSID_AMMultiMediaStream, nullptr, CLSCTX_INPROC_SERVER /*0x1*/, //CLSCTX_INPROC_HANDLER /*0x1*/,
		IID_IAMMultiMediaStream, (void**)&amMMStream);
	if (r >= 0) {

		r = amMMStream->Initialize(STREAMTYPE_READ /*0x0*/, 0 /*separate-thread Filter Graph*/, nullptr);
		if (r >= 0) {

			r = amMMStream->AddMediaStream((IUnknown *)ddraw2, &MSPID_PrimaryVideo, 0 /*no flags*/, nullptr);
			if (r >= 0) {

				r = amMMStream->AddMediaStream(nullptr, &MSPID_PrimaryAudio, AMMSF_ADDDEFAULTRENDERER /*0x1*/, nullptr);
				if (r < 0)
					r = 0; // failure is just outright ignored here?

				// The IAMMultiMediaStream::OpenFile function only supports unicode,
				//  so convert our fName to wide chars.
				::MultiByteToWideChar(CP_ACP /*0x0*/, 0 /*no flags*/, fName, -1 /*null-terminated*/,
					wFileName, sizeof(wFileName) / sizeof(wchar_t) /*MAX_PATH, 260*/);

				//std::wprintf(L"%s\n", wFileName);
				amMMStream->OpenFile(wFileName, 0);

				*lplpAMMMStream = amMMStream; // assign to output
				amMMStream->AddRef(); // add ref for release at the bottom, kinda lazy
			}
		}
	}
	amMMStream->Release(); // failure to CoCreate amMMStream will probably crash here
	return SUCCEEDED(r) ? true : false;
}

// <LegoRR.exe: no separate copy>

Gods98::G98CMovie::G98CMovie(OPTIONAL const char* fName, IDirectDrawSurface3* bSurf3, IDirectDraw2* ddraw2)
{
	this->m_sampleBaseStream = nullptr;
	this->m_sampleStream = nullptr;
	this->m_baseSurf = nullptr;
	this->m_surf = nullptr;
	this->m_sample = nullptr;
	this->m_bSurf = bSurf3;
	this->m_ddraw2 = ddraw2;

	::CoInitialize(nullptr);

	if (fName != nullptr && std::strlen(fName) != 0) {
		this->m_filename = (char*)std::malloc(std::strlen(fName) + 1);
		std::strcpy(this->m_filename, fName);

		if (this->OpenAMStream(fName, &this->m_amStream, ddraw2)) {
			this->InitSample(this->m_amStream);
		}
	}
}

// <LegoRR.exe: no separate copy>
Gods98::G98CMovie::~G98CMovie()
{
	if (this->m_sampleBaseStream != nullptr)
		this->m_sampleBaseStream->Release();
		
	if (this->m_sampleStream != nullptr)
		this->m_sampleStream->Release();
		
	if (this->m_sample != nullptr)
		this->m_sample->Release();
		
	if (this->m_baseSurf != nullptr)
		this->m_baseSurf->Release();
		
	if (this->m_bSurf != nullptr)
		this->m_bSurf->Release();
		
	if (this->m_ddraw2 != nullptr)
		this->m_ddraw2->Release();
		
	if (this->m_amStream != nullptr)
		this->m_amStream->Release();

	if (this->m_filename != nullptr)
		std::free(this->m_filename);
}

// float speed parameter is unused (name is assumed as 1.0f is always passed)
// <LegoRR.exe: no separate copy>

bool Gods98::G98CMovie::Update(real32 speed, const Rect2I* destRect)
{
	if (this->m_sample != nullptr) {
		HRESULT r = this->m_sample->Update(0, nullptr, nullptr, (DWORD_PTR)nullptr);
		if (r != DD_OK) {
			this->m_sampleBaseStream->Release();
			this->m_sampleBaseStream = nullptr;

			this->m_sampleStream->Release();
			this->m_sampleStream = nullptr;

			this->m_sample->Release();
			this->m_sample = nullptr;

			this->m_baseSurf->Release();
			this->m_baseSurf = nullptr;

			if (this->m_amStream != nullptr) {
				this->m_amStream->Release();
				this->m_amStream = nullptr;
			}
		}
		else {
			HRESULT r2 = this->m_bSurf->Blt((RECT*)destRect, this->m_surf, nullptr, DDBLT_WAIT, nullptr);
			return (r2 == DD_OK) ? true : false;
		}
	}
	return false;
}

// cannot be const, due to using IMultiMedia-type interface
// <LegoRR.exe: no separate copy>
sint64 Gods98::G98CMovie::GetDuration()
{

	STREAM_TIME duration;

	this->m_amStream->GetDuration(&duration);
	// __alldiv - 64-bit integer division in 32-bit environments
	return duration / 10000LL; // 100-nanosecond units -> milliseconds
}

#pragma endregion

/**********************************************************************************
 ******** C Functions
 **********************************************************************************/

#pragma region C Functions

// <LegoRR.exe @00472560>

Gods98::Movie_t* __cdecl Gods98::Movie_Load(const char* fName)
{
	char cdFileName[512];
	IDirectDraw2* ddraw2;
	IDirectDrawSurface3* bSurf3;
	const char* name = File_VerifyFilename(fName);
	G98CMovie* movie = nullptr;
	FILE* file;

	noinline(DirectDraw)()->QueryInterface(IID_IDirectDraw2, (void**)&ddraw2);
	noinline(DirectDraw_bSurf)()->QueryInterface(IID_IDirectDrawSurface3, (void**)&bSurf3);

	if (file = std::fopen(name, "r")) {
		std::fclose(file);
		movie = new G98CMovie(name, bSurf3, ddraw2);
	}
	else if (File_GetCDFilePath(cdFileName, fName)) {
		movie = new G98CMovie(cdFileName, bSurf3, ddraw2);
	}

	return (Movie_t*)movie;
}

// cannot be const, due to using IDirectDraw-type interface
// <LegoRR.exe @00472670>
void __cdecl Gods98::Movie_GetSize(Movie_t* mov, OUT uint32* width, OUT uint32* height)
{

	DDSURFACEDESC surfDesc;
	std::memset(&surfDesc, 0, sizeof(surfDesc) /*0x6c*/);
	surfDesc.dwSize = sizeof(surfDesc) /*0x6c*/;

	G98CMovie* movie = (G98CMovie*)mov;

	movie->GetSurface()->GetSurfaceDesc(&surfDesc);
	//movie->m_surf->GetSurfaceDesc(&surfDesc);

	*width  = surfDesc.dwWidth;
	*height = surfDesc.dwHeight;
}

// Gets the movie duration in milliseconds.
// cannot be const, due to using IMultiMedia-type interface
// <LegoRR.exe @004726c0>
sint64 __cdecl Gods98::Movie_GetDuration(Movie_t* mov)
{
	log_firstcall();

	G98CMovie* movie = (G98CMovie*)mov;

	return movie->GetDuration();
}

// float speed parameter is unused (name is assumed as 1.0f is always passed)
// <LegoRR.exe @004726d0>

bool32 __cdecl Gods98::Movie_Update(Movie_t* mov, real32 speed, const Rect2I* destRect)
{

	G98CMovie* movie = (G98CMovie*)mov;

	return (bool32)(movie->Update(speed, destRect) != false);
}

// <LegoRR.exe @004726f0>

void __cdecl Gods98::Movie_Free(Movie_t* mov)
{
	void __cdecl vcm_0045daf0(void* p); // operator delete (folded into 0x45ddb0)
	G98CMovie* movie = (G98CMovie*)mov;

	if (movie) {
		movie->~G98CMovie();
		vcm_0045daf0(movie);
	}
}

#pragma endregion
