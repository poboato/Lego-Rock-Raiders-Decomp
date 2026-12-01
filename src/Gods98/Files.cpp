// Files.cpp : 
//

#include "../platform/windows.h"

#include "Registry.h"
#include "Errors.h"
#include "Memory.h"
#include "Utils.h"
#include "Wad.h"

#include "Files.h"
VC5_SYMPAD_Y(38, 8999);
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(2, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @004aaf00>
sint32 currWadHandle = WAD_ERROR;
// <LegoRR.exe @005769e0>
__declspec(selectany) FileCheck_Globs checkGlobs = { 0 };
// <LegoRR.exe @00533da0>
__declspec(selectany) File_Globs fileGlobs = { 0 };
}

// The original kept the WAD base path in an array of its own, right before fileGlobs. As a separate symbol VC5
// knows the memset in File_SetBaseSearchPath cannot touch basePathSet and stores the flag first.
// <LegoRR.exe @005339a0>
__declspec(selectany) char s_wadBasePath[MAX_WAD_BASE_PATH] = { 0 };


// Data directory has priority over loading from WAD files.
static bool _dataFirst = false;

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

#define StdFile(f) ((FILE*)((f)->std))
#define WadFile(f) ((WADFILE*)((f)->wad))

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// multiple-uses: logf_removed
// <LegoRR.exe @00484c90>
void __cdecl Gods98::File_ErrorFile(const char* msg, ...)
{

}

// <LegoRR.exe @0047f130>
void __cdecl Gods98::File_Initialise(const char* programName, bool32 insistOnCD, const char* registryLocation)
{

	// Stock form (0x0047f130): fixed "Data" directory under the working directory,
	// WADs named <program><i>.wad, and removal of Data\delme.dat on success.
	bool32 foundCD, foundWad = false;
	bool32 failed = false;
	char cwd[FILE_MAXPATH];
	char basePath[FILE_MAXPATH];
	char fname[1024];
	FILE* fp;

	::_getcwd(cwd, FILE_MAXPATH);
	if (cwd[std::strlen(cwd) - 1] == '\\') cwd[std::strlen(cwd) - 1] = '\0';
	std::sprintf(fileGlobs.dataDir, "%s\\%s", cwd, FILE_DATADIRNAME);

	{
		char wadFile[FILE_MAXPATH];
		for (uint32 i = 0; i < MAX_WADS; i++) {
			std::sprintf(wadFile, "%s%i.wad", programName, i);
			if (File_LoadWad(wadFile) != WAD_ERROR) foundWad = true;
		}
	}

	::_getcwd(basePath, FILE_MAXPATH);
	std::strcat(basePath, "\\" FILE_DATADIRNAME);
	File_SetBaseSearchPath(basePath);

	while (!(foundCD = File_FindDataCD()) && insistOnCD) {
		char msgNoCD[1024];
		char msgError[1024] = "Error";
		if (Registry_GetValue(registryLocation, "CDMissing", RegistryValue::String, msgNoCD, sizeof(msgNoCD))) {
			Registry_GetValue(registryLocation, "SetupError", RegistryValue::String, msgError, sizeof(msgError));
			if (::MessageBoxA(nullptr, msgNoCD, msgError, MB_OKCANCEL) == IDCANCEL) std::exit(0);
		}
		else std::exit(0);
	}

	if (!foundCD && !foundWad) {
		sint32 handle;
		_finddata32_t findData;
		failed = true;
		if ((handle = ::_findfirst32("*.*", &findData)) != -1) {
			do {
				if (findData.attrib & _A_SUBDIR) {
					if (::_stricmp(findData.name, FILE_DATADIRNAME) == 0) {
						failed = false;
						break;
					}
				}
			} while (::_findnext32(handle, &findData) == 0);
			::_findclose(handle);
		}
	}

	if (insistOnCD) {
		std::sprintf(fname, "%s\\%s", FILE_DATADIRNAME, FILE_KEYFILENAME);
		if (fp = std::fopen(fname, "r")) {
			std::fclose(fp);
			failed = true;
		}
	}

	if (!failed) {
		::_mkdir(FILE_DATADIRNAME);
		std::sprintf(fname, "%s\\%s", FILE_DATADIRNAME, FILE_DELMEFILENAME);
		if (fp = std::fopen(fname, "r")) {
			std::fclose(fp);
			::_chmod(fname, 0x0080); // _S_IWRITE
			::remove(fname);
		}
	}
	else {
		char msgNoData[1024];
		char msgError[1024] = "Error";
		if (Registry_GetValue(registryLocation, "DataMissing", RegistryValue::String, msgNoData, sizeof(msgNoData))) {
			Registry_GetValue(registryLocation, "SetupError", RegistryValue::String, msgError, sizeof(msgError));
			::MessageBoxA(nullptr, msgNoData, msgError, MB_OK);
		}
		std::exit(0);
	}

}

// <LegoRR.exe @0047f4f0>

bool32 __cdecl Gods98::File_FindDataCD(void)
{
	char rootName[4] = "A:\\";
	char buffer[FILE_MAXPATH];
	FILE* stream;
	unsigned char letter;

	for (letter = 'C'; letter <= 'Z'; letter++) {
		rootName[0] = letter;
		if (::GetDriveTypeA(rootName) == DRIVE_CDROM) {
			std::sprintf(buffer, "%c:\\%s\\%s", letter, FILE_DATADIRNAME, FILE_KEYFILENAME);
			stream = std::fopen(buffer, "r");
			if (stream != NULL) {
				std::fclose(stream);
				fileGlobs.cdLetter = letter;
				return true;
			}
		}
	}
	return false;
}

// This allows the translation from File paths into Wad names.
// <LegoRR.exe @0047f590>

bool32 __cdecl Gods98::File_SetBaseSearchPath(const char* basePath)
{
	sint32 len;

	if (basePath && (len = std::strlen(basePath)) <= MAX_WAD_BASE_PATH && len) {
		std::strcpy(s_wadBasePath, basePath);
		return fileGlobs.basePathSet = true;
	}
	std::memset(s_wadBasePath, 0, sizeof(s_wadBasePath));
	return fileGlobs.basePathSet = false;
}

// <LegoRR.exe @0047f600>
void __cdecl Gods98::File_Error(const char* msg, ...)
{
	char buffer[1024];
	std::va_list arg;
	va_start(arg, msg);
	std::vsprintf(buffer, msg, arg);
	va_end(arg);
	::OutputDebugStringA(buffer);
}

// Extra functions for using with Wads.
// <LegoRR.exe @0047f640>
sint32 __cdecl Gods98::File_LoadWad(const char* fName)
{
	log_firstcall();

	File_ErrorFile((char *)0x0);

	//File_ErrorFile(0);			// Open the wad error log
	return Wad_Load(fName);
}

// <LegoRR.exe @0047f660>
bool32 __cdecl Gods98::File_GetCDFilePath(IN OUT char* path, const char* fname)
{
	log_firstcall();

	if (fileGlobs.cdLetter != '\0') {

		std::sprintf(path, "%c:\\%s\\%s", fileGlobs.cdLetter & 0xff, FILE_DATADIRNAME, fname);

		return true;
	}

	return false;
}

// C library implementation

// <LegoRR.exe @0047f6a0>
void __cdecl Gods98::File_MakeDir(const char* path)
{

	char buffer[260];
	std::sprintf(buffer, "%s\\%s", FILE_DATADIRNAME, path);
	::_mkdir(buffer);

}

// <LegoRR.exe @0047f6e0>

Gods98::File* __cdecl Gods98::File_Open(const char* fName, const char* mode)
{
	const char* fullName = File_VerifyFilename(fName);
	FileSys fs = _File_CheckSystem(fullName, mode);
	File* file;

	switch (fs)
	{
	case FileSys::Standard:
		if (file = _File_Alloc(fs)) {
			if (file->std = std::fopen(fullName, mode)) {
				File_ErrorFile("STD Load %s\n", fullName);
				return file;
			}
			if (Util_StrIStr(mode, "w") == nullptr) { // CDROM is readonly
				char cdName[FILE_MAXPATH];
				if (File_GetCDFilePath(cdName, fName)) {
					if (file->std = std::fopen(cdName, mode)) {
						return file;
					}
				}
			}
			File_ErrorFile("STD Fail %s\n", fullName);
			_File_Dealloc(file);
		}
		return nullptr;

	case FileSys::Wad:
		if (file = _File_Alloc(fs)) {
			if (_File_OpenWad(file->wad, _File_GetWadName(fullName))) {
				File_ErrorFile("WAD Load %s\n", _File_GetWadName(fullName));
				return file;
			}
			File_ErrorFile("WAD Fail %s\n", _File_GetWadName(fullName));
			_File_Dealloc(file);
		}
		return nullptr;

	case FileSys::Error:
	default:
#line 330 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
		File_Error("%s(%i) : Error in call to %s\n", __FILE__, __LINE__, "File_Open");
		return nullptr;
	}
}
#line 341 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"

// <LegoRR.exe @0047f850>

sint32 __cdecl Gods98::File_Seek(File* f, sint32 pos, SeekOrigin mode)
{
	FileSys fs = _File_GetSystem(f);
	switch (fs)
	{
	case FileSys::Standard:
		return (sint32)std::fseek(StdFile(f), pos, (sint32)mode);

	case FileSys::Wad:
		switch (mode)
		{
		case SeekOrigin::Set:
			WadFile(f)->streamPos = pos;
			if (WadFile(f)->streamPos > Wad_hLength(WadFile(f)->hFile))
				WadFile(f)->streamPos = Wad_hLength(WadFile(f)->hFile);
			if (WadFile(f)->streamPos < 0) WadFile(f)->streamPos = 0;
			break;
		case SeekOrigin::Current:
			WadFile(f)->streamPos += pos;
			if (WadFile(f)->streamPos > Wad_hLength(WadFile(f)->hFile))
				WadFile(f)->streamPos = Wad_hLength(WadFile(f)->hFile);
			if (WadFile(f)->streamPos < 0) WadFile(f)->streamPos = 0;
			break;
		case SeekOrigin::End:
			WadFile(f)->streamPos = Wad_hLength(WadFile(f)->hFile) + pos;
			break;
		default:
			File_Error("Uknown seek mode (%i)", (sint32)mode);
		}
		break;

	case FileSys::Error:
	default:
#line 368 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
		File_Error("%s(%i) : Unknown file system in call to %s", __FILE__, __LINE__, "File_Seek");
		break;
	}
	return 0;
}
#line 416 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
// <LegoRR.exe @0047f980>

sint32 __cdecl Gods98::File_Read(OUT void* buffer, sint32 size, sint32 count, File* f)
{
	FileSys fs = _File_GetSystem(f);
	switch (fs)
	{
	case FileSys::Standard:
		return (sint32)std::fread(buffer, size, count, StdFile(f));

	case FileSys::Wad: {
		int len = Wad_hLength(WadFile(f)->hFile);
		int amountToCopy;
		if ((WadFile(f)->streamPos + (size * count)) > len) amountToCopy = len - WadFile(f)->streamPos;
		else amountToCopy = size * count;
		std::memcpy(buffer, (char*)Wad_hData(WadFile(f)->hFile) + WadFile(f)->streamPos, amountToCopy);
		WadFile(f)->streamPos += amountToCopy;
		return amountToCopy / size;
	}
	case FileSys::Error:
	default:
#line 395 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
		File_Error("%s(%i) : Unknown file system in call to %s", __FILE__, __LINE__, "");
		break;
	}
	return 0;
}
#line 429 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
// <LegoRR.exe @0047fa50>

sint32 __cdecl Gods98::File_Write(const void* buffer, sint32 size, sint32 count, File* f)
{

	FileSys fs = _File_GetSystem(f);
	switch (fs)
	{
	case FileSys::Standard:
		return (sint32)std::fwrite(buffer, size, count, StdFile(f));

	case FileSys::Wad:
		File_Error("Cannot write to a file stored in a Wad!");
		break;
	case FileSys::Error:
	default:
#line 414 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
		File_Error("%s(%i) : Unknown file system in call to %s", __FILE__, __LINE__, "File_Write");
		break;
	}
	return 0;
}
#line 442 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
// <LegoRR.exe @0047fac0>

sint32 __cdecl Gods98::File_Close(File* f)
{

	FileSys fs = _File_GetSystem(f);
	switch (fs)
	{
	case FileSys::Standard:
	case FileSys::Wad:
		_File_Dealloc(f);
		break;
	case FileSys::Error:
	default:
#line 431 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
		File_Error("%s(%i) : Unknown file system in call to %s", __FILE__, __LINE__, "File_Close");
		break;
	}
	return 0;
}
#line 457 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"

// <LegoRR.exe @0047fb10>

sint32 __cdecl Gods98::File_Tell(File* f)
{

	FileSys fs = _File_GetSystem(f);
	switch (fs)
	{
	case FileSys::Standard:
		return (sint32)std::ftell(StdFile(f));

	case FileSys::Wad:
		return WadFile(f)->streamPos;

	case FileSys::Error:
	default:
#line 469 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
		File_Error("%s(%i) : Unknown file system in call to %s", __FILE__, __LINE__, "File_Tell");
		break;
	}
	return 0;
}
#line 497 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"

// <LegoRR.exe @0047fb60>
bool32 __cdecl Gods98::File_Exists(const char* fName)
{

	char cdName[260];
	const char* fName_00 = File_VerifyFilename(fName);
	FileSys fs = _File_CheckSystem(fName_00, "r");
	if (fs == FileSys::Standard) {
		FILE* f = std::fopen(fName_00, "r");
		if (f != NULL) {
			std::fclose(f);
			return true;
		}
		if (File_GetCDFilePath(cdName, fName)) {
			f = std::fopen(cdName, "r");
			if (f != NULL) {
				std::fclose(f);
				return true;
			}
		}
	}
	else if (fs == FileSys::Wad) {
		return Wad_IsFileInWad(fName_00, currWadHandle);
	}
	return false;
#line 545 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
}

// <LegoRR.exe @0047fc20>
sint32 __cdecl Gods98::File_GetC(File* f)
{
	log_firstcall();

	FileSys fs = _File_GetSystem(f);
	switch (fs)
	{
	case FileSys::Standard:
		return (sint32)std::fgetc(StdFile(f));

	case FileSys::Wad: {
		sint32 len = Wad_hLength(WadFile(f)->hFile);
		if (WadFile(f)->streamPos >= len - 1)
		{
			return EOF;
		}
		else
		{
			int c = *((int*)((char*)Wad_hData(WadFile(f)->hFile) + WadFile(f)->streamPos));
			WadFile(f)->streamPos++;
			return c;
		}
	}
	case FileSys::Error:
	default:
		File_Error("%s(%i) : Unknown file system in call to %s", __FILE__, 545, "File_GetC");
		break;
	}
	return 0;
}

// <LegoRR.exe @0047fca0>
sint32 __cdecl Gods98::File_Length(File* f)
{

	sint32 pos = File_Tell(f);
	File_Seek(f, 0, SeekOrigin::End);
	sint32 len = File_Tell(f);
	File_Seek(f, pos, SeekOrigin::Set);
	return len;
}

// <LegoRR.exe @0047fce0>
char* __cdecl Gods98::File_InternalFGetS(OUT char* fgetsBuffer, sint32 num, File* f)
{

	sint32 pos = 0;
	while ((fgetsBuffer[pos] = (char)File_GetC(f)) != '\0' && fgetsBuffer[pos] != '\n' && fgetsBuffer[pos] != EOF && pos != num) {
		pos++;
	}
	fgetsBuffer[pos + 1] = '\0';
	if (pos == 0) return nullptr;
	else return fgetsBuffer;
}

// <LegoRR.exe @0047fd40>
char* __cdecl Gods98::File_GetS(OUT char* fgetsBuffer, sint32 num, File* f)
{
	log_firstcall();

	FileSys fs = _File_GetSystem(f);
	switch (fs)
	{
	case FileSys::Standard:
		return std::fgets(fgetsBuffer, num, StdFile(f));

	case FileSys::Wad:
		return File_InternalFGetS(fgetsBuffer, num, f);

	case FileSys::Error:
	default:

		File_Error("%s(%i) : Unknown file system in call to %s", "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c", 587, "File_GetS");
#line 677 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
		break;
	}
	return 0;
}

// <LegoRR.exe @0047fdb0>
sint32 __cdecl Gods98::File_PrintF(File* f, const char* msg, ...)
{
	log_firstcall();

	FileSys fs = _File_GetSystem(f);

	std::va_list arg;
	va_start(arg, msg);
	/// FIXME: other FileSys types do not call va_end(?)

	switch (fs)
	{
	case FileSys::Standard: {
		/// FIXME: ret is not returned
		sint32 ret = std::vfprintf(StdFile(f), msg, arg);
		va_end(arg);
		break;
	}
	case FileSys::Wad:
		File_Error("\"fprintf\" is unsupprted for wad files");
		break;
	case FileSys::Error:
	default:
		File_Error("%s(%i) : Unknown file system in call to %s", "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c", 612, "File_PrintF");
		break;
	}
	return 0;
}

#line 739 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
// <LegoRR.exe @0047fe20>
Gods98::FileSys __cdecl Gods98::_File_GetSystem(File* f)
{

	return f->type;
}

// <LegoRR.exe @0047fe30>

Gods98::FileSys __cdecl Gods98::_File_CheckSystem(const char* fName, const char* mode)
{
	if (fName != nullptr && mode != nullptr) {
		if (std::strlen(fName) != 0 && std::strlen(mode) != 0) {
			if (*mode != 'w' && *mode != 'W') {
				return (FileSys)(Wad_IsFileInWad(_File_GetWadName(fName), currWadHandle) == WAD_ERROR);
			}
			return FileSys::Standard;
		}
	}
	return FileSys::Error;
}
#line 767 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"

// <LegoRR.exe @0047fea0>
bool32 __cdecl Gods98::_File_OpenWad(WADFILE* wad, const char* fName)
{
	log_firstcall();

	wad->eof = false;
	wad->streamPos = 0;
	wad->hFile = Wad_FileOpen(fName, currWadHandle);

	return (wad->hFile != WAD_ERROR);
#line 841 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
}

// <LegoRR.exe @0047fed0>
Gods98::File* __cdecl Gods98::_File_Alloc(FileSys fType)
{

	if (fType == FileSys::Standard)
	{
		File* f;
		f = (File*)_File_Malloc(sizeof(File));
		f->type = fType;
		return f;
	}
	else if (fType == FileSys::Wad)
	{
		File* f = (File*)_File_Malloc(sizeof(File));
		if (f)
		{
			f->type = fType;
			f->wad = (WADFILE*)_File_Malloc(sizeof(WADFILE));
			if (f->wad) return f;
			else _File_Free(f);
		}
	}
	return nullptr;
}

// <LegoRR.exe @0047ff30>
void* __cdecl Gods98::_File_Malloc(uint32 size)
{

	return Mem_Alloc(size);	// Change to whatever is required
}

// <LegoRR.exe @0047ff40>
void __cdecl Gods98::_File_Free(void* ptr)
{

	Mem_Free(ptr);				// Change to whatever is required
}

// <LegoRR.exe @0047ff50>
void __cdecl Gods98::_File_Dealloc(File* file)
{

	if (file)
	{
		if (_File_GetSystem(file) == FileSys::Standard)
		{
			if (file->std) std::fclose(StdFile(file));
			_File_Free(file);
		}
		else if (_File_GetSystem(file) == FileSys::Wad)
		{
			if (file->wad)
			{
				Wad_FileClose(file->wad->hFile);
				_File_Free(file->wad);
			}
			_File_Free(file);
		}
	}
}

// <LegoRR.exe @0047ffc0>
const char* __cdecl Gods98::_File_GetWadName(const char* fName)
{
	//static char wadedName[MAX_WAD_BASE_PATH];
	//fileGlobs.s_GetWadName_wadedName

	if (fileGlobs.basePathSet) {
		int fLen = std::strlen(fName);
		int wLen = std::strlen(s_wadBasePath);
		if (fLen <= wLen) {
			return fName;
		}
		else {
			char copy = fName[wLen];
			const_cast<char*>(fName)[wLen] = '\0';
			if (!::_stricmp(fName, s_wadBasePath)) {
				const char* ptr = fName + wLen + 1;
				std::sprintf(fileGlobs.s_GetWadName_wadedName, "%s", ptr);
				const_cast<char*>(fName)[wLen] = copy;
				return fileGlobs.s_GetWadName_wadedName;
			}
			else {
				const_cast<char*>(fName)[wLen] = copy;
				return fName;
			}
		}
	}
	else return fName;
}

// <LegoRR.exe @00480050>
char* __cdecl Gods98::File_GetLine(OUT char* buffer, uint32 size, File* file)
{

	// Same as File_GetS() but without the return character.

	char* res = File_GetS(buffer, size, file);
	uint32 length = std::strlen(buffer) - 1;
	if (buffer[length] == '\n') buffer[length] = '\0';
	if (length && buffer[length - 1] == '\r') buffer[length - 1] = '\0';

	return res;
}

// <LegoRR.exe @004800a0>

void* __cdecl Gods98::File_LoadBinary(const char* filename, OPTIONAL OUT uint32* sizeptr)
{

	return File_Load(filename, sizeptr, true);
#line 958 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
}
#line 968 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"

// <LegoRR.exe @004800c0>
void* __cdecl Gods98::File_Load(const char* filename, OPTIONAL OUT uint32* sizeptr, bool32 binary)
{

	const char* mode = binary ? "rb" : "r";

	File* file = File_Open(filename, mode);
	if (file != nullptr) {
		File_Seek(file, 0, SEEK_END);
		uint32 length = File_Tell(file);

		if (fileGlobs.loadCallback != nullptr) {
			fileGlobs.loadCallback(filename, length, fileGlobs.loadCallbackData);
		}

		void* out_buffer = Mem_Alloc(length);
		if (out_buffer != nullptr) {
			File_Seek(file, 0, SEEK_SET);
			File_Read(out_buffer, 1, length, file);
			if (sizeptr != nullptr) *sizeptr = length;
			File_Close(file);
			return out_buffer;
		}
		File_Close(file);
	}
	return nullptr;
#line 1019 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
}
#line 1022 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"

#line 1074 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
// <LegoRR.exe @00480170>
uint32 __cdecl Gods98::File_LoadBinaryHandle(const char* filename, OPTIONAL OUT uint32* sizeptr)
{

	File* file = File_Open(filename, "rb");
	if (file != nullptr) {
		File_Seek(file, 0, SEEK_END);
		uint32 length = File_Tell(file);

		if (fileGlobs.loadCallback != nullptr) {
			fileGlobs.loadCallback(filename, length, fileGlobs.loadCallbackData);
		}

		uint32 bufferIndex = Mem_AllocHandle(length);
		if (bufferIndex != (uint32)-1) {
			void* out_buffer = Mem_AddressHandle(bufferIndex);
			File_Seek(file, 0, SEEK_SET);
			File_Read(out_buffer, 1, length, file);
			if (sizeptr != nullptr) *sizeptr = length;
			File_Close(file);
			return bufferIndex;
		}
		File_Close(file);
	}
	return (uint32)-1;
#line 1102 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
}

#line 1113 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
#line 1149 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
// <LegoRR.exe @00480220>
const char* __cdecl Gods98::File_VerifyFilename(const char* filename)
{

	char part[260];

	if (filename != NULL) {
		if (*filename == '\\') filename++;
		std::sprintf(part, "%s\\%s", fileGlobs.dataDir, filename);
		if (::_fullpath(fileGlobs.s_VerifyFilename_full, part, MAX_PATH) != NULL) {
			if (std::strncmp(fileGlobs.s_VerifyFilename_full, fileGlobs.dataDir, std::strlen(fileGlobs.dataDir)) == 0) {
				return fileGlobs.s_VerifyFilename_full;
			}
		}
	}
	return NULL;
#line 1168 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
}

// <LegoRR.exe @004802b0>
void __cdecl Gods98::File_SetLoadCallback(FileLoadCallback Callback, void* data)
{

	fileGlobs.loadCallback = Callback;
	fileGlobs.loadCallbackData = data;
}

// <LegoRR.exe @004802d0>

void __cdecl Gods98::File_CheckRedundantFiles(const char* logName)
{
	char buffer[1024];
	FILE* stream;

	stream = (FILE*)File_Open(logName, "r");
	if (stream != NULL) {
		checkGlobs.numInList = 0;
		while (std::fscanf(stream, "%s", buffer) != EOF) {
			std::strcpy(checkGlobs.loadedList[checkGlobs.numInList++], buffer);
		}
		File_CheckDirectory(fileGlobs.dataDir);
		std::fclose(stream);
	}
}
#line 1269 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
// <LegoRR.exe @00480390>

void __cdecl Gods98::File_CheckDirectory(const char* dirName)
{
	// The exe's _findfirst32/_findnext32 (VC5's headers name them _findfirst/_findnext).
	intptr_t __cdecl vcm_0048f700(const char* filespec, _finddata32_t* fileinfo);
	int __cdecl vcm_0048f830(intptr_t handle, _finddata32_t* fileinfo);

	_finddata32_t c_file;
	intptr_t hFile;
	char name[1024];
#line 1282 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
	std::strcpy(name, dirName);
	std::strcat(name, "\\*.*");

	if ((hFile = vcm_0048f700(name, &c_file)) == -1L)
		return;
	else
	{
		do
		{
			if (std::strcmp(c_file.name, ".") == 0 || std::strcmp(c_file.name, "..") == 0)
				continue;

			std::strcpy(name, dirName);
			std::strcat(name, "\\");
			std::strcat(name, c_file.name);

			if (c_file.attrib & _A_SUBDIR)
				File_CheckDirectory(name);
			else
				File_CheckFile(name);

		} while (vcm_0048f830(hFile, &c_file) == 0);

		_findclose(hFile);
	}
}
#line 1346 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
// <LegoRR.exe @00480570>

void __cdecl Gods98::File_CheckFile(const char* fileName)
{

	for (uint32 loop = 0; loop < checkGlobs.numInList; loop++)
		if (!::_stricmp(fileName, checkGlobs.loadedList[loop]))
			return;
#line 1358 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
}
#line 1374 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"
#line 1431 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Files.c"

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace Gods98
{
// <LegoRR.exe @0076a9e4>
__declspec(selectany) char unused_0076a9e4[28] = { 0 };
}
