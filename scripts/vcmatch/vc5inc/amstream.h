/* vcmatch VC5 shim: DirectShow multimedia streams (amstream.h, mmstream.h, ddstream.h) postdate
   VC5's SDK. The interfaces the movie player uses, with every vtable slot in the SDK's order (the
   order is what the calls compile to); slots the game never calls take placeholder arguments. */
#ifndef VCM_AMSTREAM_SHIM
#define VCM_AMSTREAM_SHIM
#include <windows.h>
#include <objbase.h>
#include <ddraw.h>

typedef LONGLONG STREAM_TIME;
typedef GUID MSPID;
typedef const GUID& REFMSPID;
typedef enum { STREAMTYPE_READ = 0, STREAMTYPE_WRITE = 1, STREAMTYPE_TRANSFORM = 2 } STREAM_TYPE;
typedef enum { STREAMSTATE_STOP = 0, STREAMSTATE_RUN = 1 } STREAM_STATE;
#define AMMSF_ADDDEFAULTRENDERER 0x1
#ifndef DWORD_PTR
typedef unsigned long DWORD_PTR;
#endif
typedef void (__stdcall* PAPCFUNC)(DWORD_PTR);

struct IMultiMediaStream; struct IMediaStream; struct IStreamSample; struct IDirectDrawStreamSample;
struct IGraphBuilder; struct IBaseFilter; struct IMoniker; struct IEnumMediaStreams;

struct IMultiMediaStream : public IUnknown {
	virtual HRESULT __stdcall GetInformation(DWORD* flags, STREAM_TYPE* type) = 0;
	virtual HRESULT __stdcall GetMediaStream(REFMSPID purposeId, IMediaStream** mediaStream) = 0;
	virtual HRESULT __stdcall EnumMediaStreams(long index, IMediaStream** mediaStream) = 0;
	virtual HRESULT __stdcall GetState(STREAM_STATE* currentState) = 0;
	virtual HRESULT __stdcall SetState(STREAM_STATE newState) = 0;
	virtual HRESULT __stdcall GetTime(STREAM_TIME* currentTime) = 0;
	virtual HRESULT __stdcall GetDuration(STREAM_TIME* duration) = 0;
	virtual HRESULT __stdcall Seek(STREAM_TIME seekTime) = 0;
	virtual HRESULT __stdcall GetEndOfStreamEventHandle(HANDLE* eos) = 0;
};

struct IMediaStream : public IUnknown {
	virtual HRESULT __stdcall GetMultiMediaStream(IMultiMediaStream** multiMediaStream) = 0;
	virtual HRESULT __stdcall GetInformation(MSPID* purposeId, STREAM_TYPE* type) = 0;
	virtual HRESULT __stdcall SetSameFormat(IMediaStream* streamThatHasDesiredFormat, DWORD flags) = 0;
	virtual HRESULT __stdcall AllocateSample(DWORD flags, IStreamSample** sample) = 0;
	virtual HRESULT __stdcall CreateSharedSample(IStreamSample* existingSample, DWORD flags, IStreamSample** sample) = 0;
	virtual HRESULT __stdcall SendEndOfStream(DWORD flags) = 0;
};

struct IStreamSample : public IUnknown {
	virtual HRESULT __stdcall GetMediaStream(IMediaStream** mediaStream) = 0;
	virtual HRESULT __stdcall GetSampleTimes(STREAM_TIME* startTime, STREAM_TIME* endTime, STREAM_TIME* currentTime) = 0;
	virtual HRESULT __stdcall SetSampleTimes(const STREAM_TIME* startTime, const STREAM_TIME* endTime) = 0;
	virtual HRESULT __stdcall Update(DWORD flags, HANDLE event, PAPCFUNC func, DWORD_PTR apcData) = 0;
	virtual HRESULT __stdcall CompletionStatus(DWORD flags, DWORD milliseconds) = 0;
};

struct IAMMultiMediaStream : public IMultiMediaStream {
	virtual HRESULT __stdcall Initialize(STREAM_TYPE streamType, DWORD flags, IGraphBuilder* filterGraph) = 0;
	virtual HRESULT __stdcall GetFilterGraph(IGraphBuilder** graphBuilder) = 0;
	virtual HRESULT __stdcall GetFilter(void** filter) = 0;
	virtual HRESULT __stdcall AddMediaStream(IUnknown* streamObject, const MSPID* purposeId, DWORD flags, IMediaStream** newStream) = 0;
	virtual HRESULT __stdcall OpenFile(LPCWSTR fileName, DWORD flags) = 0;
	virtual HRESULT __stdcall OpenMoniker(void* ctx, IMoniker* moniker, DWORD flags) = 0;
	virtual HRESULT __stdcall Render(DWORD flags) = 0;
};

struct IDirectDrawMediaStream : public IMediaStream {
	virtual HRESULT __stdcall GetFormat(DDSURFACEDESC* currentFormat, IDirectDrawPalette** palette, DDSURFACEDESC* desiredFormat, DWORD* flags) = 0;
	virtual HRESULT __stdcall SetFormat(const DDSURFACEDESC* format, IDirectDrawPalette* palette) = 0;
	virtual HRESULT __stdcall GetDirectDraw(IDirectDraw** directDraw) = 0;
	virtual HRESULT __stdcall SetDirectDraw(IDirectDraw* directDraw) = 0;
	virtual HRESULT __stdcall CreateSample(IDirectDrawSurface* surface, const RECT* rect, DWORD flags, IDirectDrawStreamSample** sample) = 0;
	virtual HRESULT __stdcall GetTimePerFrame(STREAM_TIME* frameTime) = 0;
};

struct IDirectDrawStreamSample : public IStreamSample {
	virtual HRESULT __stdcall GetSurface(IDirectDrawSurface** directDrawSurface, RECT* rect) = 0;
	virtual HRESULT __stdcall SetRect(const RECT* rect) = 0;
};

DEFINE_GUID(CLSID_AMMultiMediaStream, 0x49c47ce5, 0x9ba4, 0x11d0, 0x82,0x12, 0x00,0xc0,0x4f,0xc3,0x2c,0x45);
DEFINE_GUID(IID_IAMMultiMediaStream, 0xbebe595c, 0x9a6f, 0x11d0, 0x8f,0xde, 0x00,0xc0,0x4f,0xd9,0x18,0x9d);
DEFINE_GUID(IID_IDirectDrawMediaStream, 0xf4104fce, 0x9a70, 0x11d0, 0x8f,0xde, 0x00,0xc0,0x4f,0xd9,0x18,0x9d);
DEFINE_GUID(MSPID_PrimaryVideo, 0xa35ff56a, 0x9fda, 0x11d0, 0x8f,0xdf, 0x00,0xc0,0x4f,0xd9,0x18,0x9d);
DEFINE_GUID(MSPID_PrimaryAudio, 0xa35ff56b, 0x9fda, 0x11d0, 0x8f,0xdf, 0x00,0xc0,0x4f,0xd9,0x18,0x9d);
#endif
