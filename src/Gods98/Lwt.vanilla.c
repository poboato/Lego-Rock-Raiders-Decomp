/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"
/* LoadLWOB keeps (*surfs+n2) addressed as [base+index] (stock `[eax+edi]`) only with <stdlib.h> included and
   sprintf/_stricmp/memset declared here; the other header sets tried (none, stdio/string/windows/math/memory
   combinations) give `[edi+eax]`. */
#include <stdlib.h>
extern int __cdecl _stricmp(const char*, const char*);
extern void* __cdecl memset(void*, int, unsigned int);
extern int __cdecl sprintf(char*, const char*, ...);

/* LoadLWOB: only the fields it touches, at their offsets. */
typedef struct LWSIZE { uint32 lwVertCount; uint32 lwPolyCount; uint32 lwSurfaceCount; } LWSIZE;
typedef struct LWSURFLIST { uint32 srflCount; char** srflName; } LWSURFLIST;
typedef struct LWRGB { uint8 colRed; uint8 colGreen; uint8 colBlue; uint8 colAlpha; } LWRGB;
typedef struct LWSURFACE { char* srfName; void* srfNextSurf; char* srfPath; LWRGB srfCol; char pad0[0x54 - 0x10]; } LWSURFACE;
typedef struct LWPOLY LWPOLY;
typedef struct File File;

#define LWVALUE(n) (((n>>24)&0xff) + ((n>>8)&0xff00) + ((n<<8)&0xff0000) + ((n<<24)&0xff000000))

/* vcmatch-c @0048d580 */
// <LegoRR.exe @0048d2c0>
bool32 __cdecl LoadLWOB(const char* fn, LWSIZE* sd, real32** verts, LWPOLY** polys, LWSURFACE** surfs, File** fileUV, bool32 dflag)
{
	extern File* __cdecl File_Open(const char* fName, const char* mode);
	extern sint32 __cdecl File_Seek(File* f, sint32 pos, sint32 mode);
	extern sint32 __cdecl File_Read(void* buffer, sint32 size, sint32 count, File* f);
	extern sint32 __cdecl File_Close(File* f);
	extern bool32 __cdecl File_Exists(const char* fName);
	extern char* __cdecl stringAlloc(const char* str);
	extern bool32 __cdecl PNTSprc(File* file, LWSIZE* sizeData, sint32 csize, real32** verts, bool32 dflag);
	extern bool32 __cdecl CRVSprc(File* file, sint32 csize, bool32 dflag);
	extern bool32 __cdecl POLSprc(File* file, LWSIZE* sizeData, LWPOLY** polys, sint32 csize, bool32 dflag);
	extern bool32 __cdecl SRFSprc(File* file, LWSIZE* sizeData, LWSURFLIST** srfl, sint32 csize, uint32* srflCount, bool32 dflag);
	extern bool32 __cdecl SURFprc(File* file, LWSIZE* sizeData, LWSURFACE** surf, sint32 csize, bool32 dflag);
	char buff[1024];
	char cbuff[10]={0};
	char fname[256];
	uint32 size, csize;
	sint32 length;
	uint32 srflCount=0;
	LWSURFLIST* srfl;
	uint32 slCount=0;
	File* file;
	LWSIZE* sizeData;
	uint32 i;

	sprintf(fname,"%s.lwo",fn);
	file=File_Open(fname, "rb");
	if (!file) {
		return FALSE;
	}

	sizeData=(LWSIZE*)malloc(sizeof(LWSIZE));
	sizeData->lwVertCount=sizeData->lwPolyCount=sizeData->lwSurfaceCount=0;

	if( fileUV )
	{
		sprintf(fname,"%s.uv",fn);

		if( File_Exists(fname) )
		{
			*fileUV = File_Open(fname, "rb");
		}
		else
			*fileUV = NULL;
	}

	File_Read(cbuff, 4, 1, file);
	if(_stricmp(cbuff, "FORM"))
		goto err;
	File_Read(&size, 4, 1, file);
	size = LWVALUE(size);
	File_Read(cbuff, 4, 1, file);
	if(_stricmp(cbuff, "LWOB"))
		goto err;
	length = size-4;
	while(length > 0)
	{
		File_Read(cbuff, 4, 1, file);
		File_Read(&csize, 4, 1, file);
		csize = LWVALUE(csize);

		if (dflag) {
			sprintf(buff, "LW OBJECT %s %d\n", cbuff, csize);
		}

		if(!_stricmp(cbuff, "PNTS"))
			PNTSprc(file, sizeData, csize, verts, dflag);
		else if(!_stricmp(cbuff, "SRFS"))
			SRFSprc(file, sizeData, &srfl, csize, &srflCount, dflag);
		else if(!_stricmp(cbuff, "SURF"))
			SURFprc(file, sizeData, surfs, csize, dflag);
		else if(!_stricmp(cbuff, "CRVS"))
			CRVSprc(file, csize, dflag);
		else if(!_stricmp(cbuff, "POLS"))
			POLSprc(file, sizeData, polys, csize, dflag);
		else
			File_Seek(file, csize, 1);

		length-=(8+csize);
	}

	slCount = sizeData->lwSurfaceCount;

	if(surfs && srfl && sizeData)
	{
		uint32 n,n2;
		char *sn;
		LWSURFACE *surfb,*sb;

		surfb  = (LWSURFACE *)malloc(srflCount * sizeof(LWSURFACE));
		sb = surfb;
		memset(surfb, 0, sizeof(LWSURFACE) * srflCount);
		for(n=0; n < srflCount; n++)
		{
			sn=srfl->srflName[n];
			for(n2=0;n2<slCount;n2++)
			{
				if(!_stricmp((*surfs+n2)->srfName,sn))
				{
					*sb=*(*surfs+n2);
					break;
				}
			}
			if(n2==slCount)
			{
				sb->srfName = stringAlloc("Default");
				sb->srfCol.colRed=255;
				sb->srfCol.colGreen=255;
				sb->srfCol.colBlue=255;
				slCount = srflCount;
			}
			sb++;
		}
		free(*surfs);
		*surfs = surfb;
	}
	sizeData->lwSurfaceCount = slCount;
	if(sd)
	{
		*sd=*sizeData;
	}
	free(sizeData);

	if(srflCount)
	{
		for(i=0;i<srflCount;i++)
		{
			free(srfl->srflName[i]);
		}
		free(srfl->srflName);
		free(srfl);
	}

	File_Close(file);

	return TRUE;
err:
	free(sizeData);
	File_Close(file);
	sprintf(buff, "Error in Lightwave file %s", fn);
	return FALSE;
}
/* end @0048d580 */
