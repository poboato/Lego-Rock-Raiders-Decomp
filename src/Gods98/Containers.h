// Containers.h : 
//
/// FILEIO: (Config,Shared:)Data[wad,std,cd]
/// APIS: IDirect3DRM3, IDirect3DRMDevice3, IDirect3DRMFrame[13|Array], IDirect3DRMLight,
///       IDirect3DRMMesh, IDirect3DRMMeshBuilder2, IDirect3DRMTexture[13], IDirect3DRMVisual,
///       IDirectDraw4, IDirectDrawPalette, IDirectDrawSurface[14]
/// DEPENDENCIES: 3DSound, Activities, AnimClone, Bmp, Config, DirectDraw, Files,
///               Lws, Main, Mesh, Utils, (Errors, Memory)
/// DEPENDENTS: ...

#pragma once

#include "../common.h"
#include "geometry.h"
#include "ListSet.hpp"

/**********************************************************************************
 ******** Forward Global Namespace Declarations
 **********************************************************************************/

#pragma region Forward Declarations

struct IDirectDrawSurface4;
struct IDirect3DRMTexture3;
typedef IDirect3DRMTexture3* LPDIRECT3DRMTEXTURE3;
struct IDirect3DRMObject;
struct IDirect3DRMVisual;
struct IDirect3DRMFrame3;
struct IDirect3DRMLight;
struct IDirect3DRMMesh;
typedef IDirect3DRMObject* LPDIRECT3DRMOBJECT;

/*struct IDirect3DRMFrame3;
typedef IDirect3DRMFrame3* LPDIRECT3DRMFRAME3;
typedef float D3DVALUE;*/

#pragma endregion

namespace Gods98
{; // !<---

/**********************************************************************************
 ******** Forward Declarations
 **********************************************************************************/

#pragma region Forward Declarations

struct Container;
struct Container_CloneData;
struct AnimClone;                // from `engine/gfx/AnimClone.h`
struct Mesh;                     // from `engine/gfx/Mesh.h`
struct Sound3D_SoundFrameRecord; // from `engine/audio/3DSound.h`

#pragma endregion

/**********************************************************************************
 ******** Function Typedefs
 **********************************************************************************/

#pragma region Function Typedefs

typedef void (__cdecl* ContainerActivityCallback)(Container* cont, void* data);
typedef void (__cdecl* ContainerSoundTriggerCallback)(const char* sampleName, Container* cont, void* data);
typedef void (__cdecl* ContainerTriggerFrameCallback)(Container* cont, void* data);
typedef bool32 (__cdecl* ContainerWalkTreeCallback)(IDirect3DRMFrame3* frame, void* data);

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define CONTAINER_DEBUG_NOTREQUIRED		nullptr

#define CONTAINER_DDSFILEMAGIC			0x20534444

#define CONTAINER_FRAMENAMELEN			20
#define CONTAINER_ACTIVITYFRAMEPREFIX	"ActFrame"
#define CONTAINER_SCALESTRING			"SCALE"

#define CONTAINER_MAXLISTS				20			// 2^20 - 1 possible containers...
#define CONTAINER_MAXTEXTURES			1000
#define CONTAINER_MESHGROUPBLOCKSIZE	20
//#define CONTAINER_MAXROTATION			100

#define CONTAINER_NULLSTRING			"NULL"
#define CONTAINER_MESHSTRING			"MESH"
#define CONTAINER_MESHNOTEXTURESTRING	"MESH:NOTEXTURE"
#define CONTAINER_FRAMESTRING			"FRAME"
#define CONTAINER_ANIMSTRING			"ANIM"
#define CONTAINER_LWSSTRING				"LWS"
#define CONTAINER_LWOSTRING				"LWO"
#define CONTAINER_LWONOTEXTURESTRING	"LWO:NOTEXTURE"
#define CONTAINER_ACTIVITYSTRING		"ACT"

#define CONTAINER_ULONG_NULL			(-1)

#define CONTAINER_TRASHVALUE			0xdeaddead

#define CONTAINER_MAXVISUALS			4

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

flags_scoped(ContainerFlags) : uint32
{
	CONTAINER_FLAG_NONE             = 0,

	CONTAINER_FLAG_TRIGGERSAMPLE    = 0x2,
	CONTAINER_FLAG_MESHSWAPPED      = 0x4,
	CONTAINER_FLAG_HIDDEN           = 0x8,
	CONTAINER_FLAG_DEADREFERENCE    = 0x10,
	CONTAINER_FLAG_ANIMATIONSKIPPED = 0x20,

	CONTAINER_FLAG_HIDDEN2          = 0x80,
};
flags_scoped_end_at(ContainerFlags, 0x4, 126);

flags_scoped(Container_GlobFlags) : uint32
{
	CONTAINER_GLOB_FLAG_NONE           = 0,

	CONTAINER_GLOB_FLAG_INITIALISED    = 0x1,
	CONTAINER_GLOB_FLAG_TRIGGERENABLED = 0x40,
};
flags_scoped_end_at(Container_GlobFlags, 0x4, 136);

flags_scoped(Container_TextureFlags) : uint32
{
	CONTAINER_TEXTURE_FLAG_NONE   = 0,

	CONTAINER_TEXTURE_FLAG_NOLOAD = 0x1,
};
flags_scoped_end_at(Container_TextureFlags, 0x4, 145);

enum class Container_Type : sint32
{
	Invalid      = -1,
	Null         = 0,
	Mesh         = 1,
	Frame        = 2,
	Anim         = 3,
	FromActivity = 4,
	Light        = 5,
	Reference    = 6,
	LWS          = 7,
	LWO          = 8,

	Count,
};
assert_sizeof_at(Container_Type, 0x4, 163);

enum class Container_Light : uint32
{
	Ambient       = 0,
	Point         = 1,
	Spot          = 2,
	Directional   = 3,
	ParallelPoint = 4,
};
assert_sizeof_at(Container_Light, 0x4, 174);

enum class Container_Combine : uint32
{
	Replace = 0,
	Before  = 1,
	After   = 2,
};
assert_sizeof_at(Container_Combine, 0x4, 183);

// same as enum Graphics_Quality (find a way to typedef this in without including Main)
enum class Container_Quality : uint32
{
	Wireframe = 0,
	UnlitFlat = 1,
	Flat      = 2,
	Gouraud   = 3,
	Phong     = 4, // (custom)
};
assert_sizeof_at(Container_Quality, 0x4, 195);

/// WARNING: Do not use this with SetFogMode, the values are swapped for D3DRM, gahhhh
enum class Container_FogMode : uint32
{
	None               = 0, // D3DFOG_NONE
	Exponential        = 1, // D3DFOG_EXP
	ExponentialSquared = 2, // D3DFOG_EXP2
	Linear             = 3, // D3DFOG_LINEAR
};
assert_sizeof_at(Container_FogMode, 0x4, 206);

enum class Container_MeshType : uint32
{
	Normal         = 0,
	SeperateMeshes = 1,
	Immediate      = 2,
	Transparent    = 3,
	Additive       = 4,
	Subtractive    = 5,
};
assert_sizeof_at(Container_MeshType, 0x4, 218);

enum class Container_SearchMode : uint32
{
	FirstMatch = 0,
	MatchCount = 1,
	NthMatch   = 2,
};
assert_sizeof_at(Container_SearchMode, 0x4, 227);

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

#define Container_DebugCheckOK(c)			(c)
#define Container_Mesh_DebugCheckOK(c,g)

#define Container_NoteCreation(o)

#define CDF(f)	Container_Frame_CastDown(f)
#define CUF(f)	Container_Frame_CastUp(f)

#define Container_SetWorldRotation(c,x,y,z,a)				Container_SetRotation((c),nullptr,(x),(y),(z),(a))
#define Container_SetWorldPosition(c,x,y,z)					Container_SetPosition((c),nullptr,(x),(y),(z))
#define Container_SetWorldOrientation(c,dx,dy,dz,ux,uy,uz)	Container_SetOrientation((c),nullptr,(dx),(dy),(dz),(ux),(uy),(uz))
#define Container_GetWorldRotation(c,ax,a)					Container_GetRotation((c),nullptr,(ax),(a))
#define Container_GetWorldPosition(c,p)						Container_GetPosition((c),nullptr,(p))
#define Container_GetWorldOrientation(c,d,u)				Container_GetOrientation((c),nullptr,(d),(u))

#define Container_MakePointLight(c,r,g,b)					Container_MakeLight((c),Gods98::Container_Light::Point,(r),(g),(b));
#define Container_MakeSpotLight(c,r,g,b)					Container_MakeLight((c),Gods98::Container_Light::Spot,(r),(g),(b));
#define Container_MakeAmbientLight(c,r,g,b)					Container_MakeLight((c),Gods98::Container_Light::Ambient,(r),(g),(b));
#define Container_MakeDirectionalLight(c,r,g,b)				Container_MakeLight((c),Gods98::Container_Light::Directional,(r),(g),(b));
#define Container_MakeParallelPointLight(c,r,g,b)			Container_MakeLight((c),Gods98::Container_Light::ParallelPoint,(r),(g),(b));

#define Container_MakeCamera(p)								Container_Create((p))

#define Container_SetColour(c,r,g,b)						Container_SetColourAlpha((c),(r),(g),(b),1.0f)
#define Container_GetColour(c,r,g,b)						Container_GetColourAlpha((c),(r),(g),(b),nullptr)
#define Container_Mesh_SetColour(c,i,r,g,b)					Container_Mesh_SetColourAlpha((c),(i),(r),(g),(b),1.0f)
#define Container_Mesh_GetColour(c,i,r,g,b)					Container_Mesh_GetColourAlpha((c),(i),(r),(g),(b),nullptr)

#define Container_MakeMesh(r)								Container_MakeMesh2((r),Gods98::Container_MeshType::Normal)
#define Container_MakeMeshSeperateGroups(r)					Container_MakeMesh2((r),Gods98::Container_MeshType::SeperateMeshes)
#define Container_MakeMeshImmediate(r)						Container_MakeMesh2((r),Gods98::Container_MeshType::Immediate)
#define Container_MakeMeshTrans(r)							Container_MakeMesh2((r),Gods98::Container_MeshType::Transparent)
#define Container_MakeMeshAdditive(r)						Container_MakeMesh2((r),Gods98::Container_MeshType::Additive)
#define Container_MakeMeshSubtractive(r)					Container_MakeMesh2((r),Gods98::Container_MeshType::Subtractive)

#define Container_LoadTexture(f,w,h)						Container_LoadTexture2((f),false,(w),(h))
#define Container_LoadTextureImmediate(f,w,h)				Container_LoadTexture2((f),true,(w),(h))

#pragma endregion

/**********************************************************************************
 ******** Structure
 **********************************************************************************/

#pragma region Structs

struct Container_TypeData
{
	/*00,4*/ char* name;
	/*04,4*/ IDirect3DRMLight* light;
	/*08,4*/ IDirect3DRMMesh* mesh;
	/*0c,4*/ Mesh* transMesh;
	/*10*/
};
assert_sizeof_at(Container_TypeData, 0x10, 293);

// Forward declaration
struct Container_CloneData;

//struct Container_RotationData
//{
//	/*00,4*/ Container* container;
//	/*04,4*/ Container_Combine combine;
//	/*08,c*/ Vector3F vector;
//	/*14,4*/ real32 angle;
//	/*18*/
//};
//assert_sizeof(Container_RotationData, 0x18);

struct Container
{
	/*00,4*/ IDirect3DRMFrame3* masterFrame;
	/*04,4*/ IDirect3DRMFrame3* activityFrame;
	/*08,4*/ IDirect3DRMFrame3* hiddenFrame;
	/*0c,4*/ Container_TypeData* typeData;
	/*10,4*/ Container_Type type;
	/*14,4*/ ContainerFlags flags;
	/*18,4*/ ContainerActivityCallback activityCallback;
	/*1c,4*/ void* activityCallbackData;
	/*20,4*/ void* userData;
	/*24,4*/ Container_CloneData* cloneData;			// Only used by animsets.
	/*28,4*/ Container* nextFree;
	/*2c*/
};
assert_sizeof_at(Container, 0x2c, 326);

struct Container_CloneData
{
	/*00,4*/ Container* clonedFrom;				// NULL if this is the original
	/*04,4*/ Container** cloneTable;			// List of clones (NULL for unused elements)
	/*08,4*/ uint32 cloneCount;
	/*0c,4*/ uint32 cloneNumber;		// Total number of clones made and clone's number in the list.
	/*10,4*/ bool32 used;
	/*14*/
};
assert_sizeof_at(Container_CloneData, 0x14, 338);

struct Container_AppData
{
	/*00,4*/ Container* ownerContainer;
	//IDirect3DRMAnimationSet2* animSet;
	/*04,4*/ char* animSetFileName;			// For the dodgy Animation Set clone stuff...
	/*08,4*/ const char* frameName;					// For freeing the allocation for SetName...
	/*0c,4*/ uint32 frameCount;
	/*10,4*/ real32 currTime;
	/*14,4*/ real32 transCo;						// Standard translation during amimset loop.
	/*18,4*/ const char* activitySample;				// Sample to play when activity is called...
	/*1c,4*/ AnimClone* animClone;
	/*20,4*/ uint32 trigger;
	/*24,4*/ Sound3D_SoundFrameRecord* soundList;		// For 'Sound3D'
	/*28*/
};
assert_sizeof_at(Container_AppData, 0x28, 356);

struct Container_MeshAppData
{
	/*00,4*/ IDirect3DRMMesh** meshList;
	/*04,4*/ uint32 usedCount;
	/*08,4*/ uint32 listSize;
	/*0c,4*/ bool32 groupZeroHidden;
	/*10,4*/ bool32 firstAddGroup;
	/*14*/
};
assert_sizeof_at(Container_MeshAppData, 0x14, 368);

struct Container_SearchData
{
	/*00,4*/ const char* string;
	/*04,4*/ uint32 stringLen;
	/*08,4*/ bool32 caseSensitive;
	/*0c,4*/ IDirect3DRMFrame3* resultFrame;
	/*10,4*/ uint32 count;
	/*14,4*/ Container_SearchMode mode;
	/*18,4*/ uint32 matchNumber;
	/*1c*/
};
assert_sizeof_at(Container_SearchData, 0x1c, 382);

struct Container_TextureRef
{
	/*0,4*/ char* fileName;
	/*4,4*/ IDirect3DRMTexture3* texture;
	/*8*/
};
assert_sizeof_at(Container_TextureRef, 0x8, 391);

struct Container_TextureData
{
	/*0,4*/ const char* xFileName;
	/*4,4*/ Container_TextureFlags flags;
	/*8*/
};
assert_sizeof_at(Container_TextureData, 0x8, 400);

//struct Container_DummyTexture
//{
//	/*0,4*/ uint32 dummy;
//	/*4*/
//};
//assert_sizeof(Container_DummyTexture, 0x4);

struct Container_Texture
{
	/*0,4*/ IDirectDrawSurface4* surface;
	/*4,4*/ IDirect3DRMTexture3* texture;
	/*8,4*/ bool32 colourKey;
	/*c*/
};
assert_sizeof_at(Container_Texture, 0xc, 418);

//struct Container_DummyMaterial
//{
//	/*0,4*/ uint32 dummy;
//	/*4*/
//};
//assert_sizeof(Container_DummyMaterial, 0x4);

struct Container_Globs
{
	/*0000,50*/ Container* listSet[CONTAINER_MAXLISTS];
	/*0050,4*/ Container* freeList;
	/*0054,4*/ Container* rootContainer;
	/*0058,24*/ const char* typeName[(uint32)Container_Type::Count];
	/*007c,24*/ const char* extensionName[(uint32)Container_Type::Count];
	/*00a0,4*/ const char* gameName;
	/*00a4,10*/ IDirect3DRMVisual* visualArray[CONTAINER_MAXVISUALS];
	/*00b4,1f40*/ Container_TextureRef textureSet[CONTAINER_MAXTEXTURES];
	/*1ff4,4*/ uint32 textureCount;
	/*1ff8,4*/ ContainerSoundTriggerCallback soundTriggerCallback;
	/*1ffc,4*/ void* soundTriggerData;
	/*2000,4*/ ContainerTriggerFrameCallback triggerFrameCallback;
	/*2004,4*/ void* triggerFrameData;
	/*2008,4*/ char* sharedDir;
	/*200c,4*/ uint32 fogColour;
	/*2010,4*/ uint32 listCount;
	/*2014,4*/ Container_GlobFlags flags;
	/*2018*/
};
assert_sizeof_at(Container_Globs, 0x2018, 450);

using Container_ListSet = ListSet::WrapperCollection<Container_Globs>;

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe: address not established>
extern char s_FormatPartName_name[1024];

// <LegoRR.exe @0076ad80>
extern Container_Globs containerGlobs;

extern Container_ListSet containerListSet;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions








const char* Container_GetTypeName(Container_Type type);

// <inlined>
/*__inline*/ uint32 __cdecl Container_GetRGBAColour(real32 r, real32 g, real32 b, real32 a);

// <inlined>
/*__inline*/ uint32 __cdecl Container_GetRGBColour(real32 r, real32 g, real32 b);

// <LegoRR.exe @00472710>
Container* __cdecl Container_Initialise(const char* gameName);

// <LegoRR.exe @00472800>
void __cdecl Container_Shutdown(void);

// <LegoRR.exe @004728c0>
void __cdecl Container_SetSharedTextureDirectory(const char* path);

// <LegoRR.exe @004728e0>
void __cdecl Container_EnableSoundTriggers(bool32 on);

// <LegoRR.exe @00472900>
void __cdecl Container_SetTriggerFrameCallback(ContainerTriggerFrameCallback Callback, void* data);

// <LegoRR.exe @00472920>
void __cdecl Container_SetSoundTriggerCallback(ContainerSoundTriggerCallback Callback, void* data);

// <LegoRR.exe @00472940>
Container* __cdecl Container_GetRoot(void);

// <LegoRR.exe @00472950>
Container* __cdecl Container_Create(OPTIONAL Container* parent);

// <LegoRR.exe @00472a40>
void __cdecl Container_Remove(Container* dead);

// <LegoRR.exe @00472a50>
void __cdecl Container_Remove2(Container* dead, bool32 kill);

// <LegoRR.exe @00472cd0>
Container* __cdecl Container_Load(OPTIONAL Container* parent, const char* filename, const char* typestr, bool32 looping);

// <inlined>
/*__inline*/ Container_Type __cdecl Container_GetType(const Container* cont);

// <inlined>
/*__inline*/ bool32 __cdecl Container_AddActivity(Container* cont, const char* fname, const char* actname, real32 transCo,
												  uint32 trigger, const char* sample, AnimClone* animClone, bool32 lws, bool32 looping);

// <LegoRR.exe @00473340>
bool32 __cdecl Container_IsCurrentActivity(Container* cont, const char* actname);

// <LegoRR.exe @00473370>
bool32 __cdecl Container_SetActivity(Container* cont, const char* actname);

// <LegoRR.exe @00473460>
bool32 __cdecl Container_Light_SetSpotPenumbra(Container* spotlight, real32 angle);

// <LegoRR.exe @00473480>
bool32 __cdecl Container_Light_SetSpotUmbra(Container* spotlight, real32 angle);

// <LegoRR.exe @004734a0>
bool32 __cdecl Container_Light_SetSpotRange(Container* spotlight, real32 dist);

// <LegoRR.exe @004734c0>
void __cdecl Container_Light_SetEnableContainer(Container* light, Container* enable);

// <LegoRR.exe @004734f0>
Container* __cdecl Container_MakeLight(Container* parent, Container_Light type, real32 r, real32 g, real32 b);

// <LegoRR.exe @00473560>
Container* __cdecl Container_MakeMesh2(Container* parent, Container_MeshType type);

// <LegoRR.exe @00473680>
IDirect3DRMFrame3* __cdecl Container_GetMasterFrame(Container* cont);




// <LegoRR.exe @00473690>
Container* __cdecl Container_Clone(Container* orig);

// <LegoRR.exe: address not established>
void __cdecl Container_Hide2(Container* cont, bool32 hide);

// <LegoRR.exe @00473b40>
void __cdecl Container_Hide(Container* cont, bool32 hide);

// <LegoRR.exe @00473ba0>
bool32 __cdecl Container_IsHidden(Container* cont);

// <LegoRR.exe @00473bc0>
Container* __cdecl Container_SearchTree(Container* root, const char* name, Container_SearchMode mode, IN OUT uint32* count);

// Pass NULL as instance for any...
// <LegoRR.exe @00473c60>
const char* __cdecl Container_FormatPartName(Container* cont, const char* partname, OPTIONAL const uint32* instance);

// <LegoRR.exe @00473da0>
void __cdecl Container_SetUserData(Container* cont, void* data);

// <LegoRR.exe: address not established>
void* __cdecl Container_GetUserData(Container* cont);

// <LegoRR.exe @00473dc0>
void __cdecl Container_EnableFog(bool32 on);

// <LegoRR.exe @00473e10>
void __cdecl Container_SetFogColour(real32 r, real32 g, real32 b);

// D3DRMFOGMODE mode
// <LegoRR.exe @00473e70>
void __cdecl Container_SetFogMode(uint32 mode);

// <LegoRR.exe @00473ea0>
void __cdecl Container_SetFogParams(real32 start, real32 end, real32 density);

// <LegoRR.exe @00473ec0>
void __cdecl Container_SetPerspectiveCorrection(Container* cont, bool32 on);

// <LegoRR.exe @00473f70>
bool32 __cdecl Container_SetPerspectiveCorrectionCallback(IDirect3DRMFrame3* frame, void* data);

// <LegoRR.exe @00474050>
IDirectDrawSurface4* __cdecl Container_LoadTextureSurface(const char* fname, bool32 managed,
														  OUT uint32* width, OUT uint32* height, OUT bool32* trans);

// <LegoRR.exe @00474410>
bool32 __cdecl Container_GetDecalColour(const char* fname, OUT uint32* colour);

// <LegoRR.exe @004744f0>
Container_Texture* __cdecl Container_LoadTexture2(const char* fname, bool32 immediate,
												  OUT uint32* width, OUT uint32* height);

// <LegoRR.exe @00474710>
void __cdecl Container_FreeTexture(Container_Texture* text);

// <LegoRR.exe @00474760>
void __cdecl Container_Mesh_Swap(Container* target, OPTIONAL Container* origin, bool32 restore);

// <LegoRR.exe @004748f0>
uint32 __cdecl Container_Mesh_AddGroup(Container* cont, uint32 vertexCount,
									   uint32 faceCount, uint32 vPerFace, const uint32* faceData);

// <LegoRR.exe @00474a20>
uint32 __cdecl Container_Mesh_GetGroupCount(Container* cont);

// <LegoRR.exe @00474a60>
void __cdecl Container_Mesh_SetQuality(Container* cont, uint32 groupID, Container_Quality quality);

// <LegoRR.exe @00474ae0>
bool32 __cdecl Container_Mesh_IsGroupHidden(Container* cont, uint32 group);

// <LegoRR.exe @00474b30>
void __cdecl Container_Mesh_HideGroup(Container* cont, uint32 group, bool32 hide);

// <LegoRR.exe @00474c00>
bool32 __cdecl Container_Mesh_HandleSeperateMeshGroups(IN OUT IDirect3DRMMesh** mesh, IN OUT uint32* group);

// <LegoRR.exe @00474c40>
bool32 __cdecl Container_Mesh_GetGroup(Container* cont, uint32 groupID,
									   OUT uint32* vertexCount, OUT uint32* faceCount,
									   OUT uint32* vPerFace, OUT uint32* faceDataSize,
									   OUT uint32* faceData);

// <LegoRR.exe @00474cc0>
uint32 __cdecl Container_Mesh_GetVertices(Container* cont, uint32 groupID, uint32 index,
										  uint32 count, OUT Vertex* retArray);

// <LegoRR.exe @00474d30>
uint32 __cdecl Container_Mesh_SetVertices(Container* cont, uint32 groupID, uint32 index,
										  uint32 count, const Vertex* values);

// <LegoRR.exe @00474da0>
void __cdecl Container_Mesh_SetTexture(Container* cont, uint32 groupID, Container_Texture* itext);

// <LegoRR.exe @00474e30>
void __cdecl Container_Mesh_SetPerspectiveCorrection(Container* cont, uint32 groupID, bool32 on);

// <LegoRR.exe @00474e90>
bool32 __cdecl Container_Mesh_Scale(Container* cont, real32 x, real32 y, real32 z);

// <LegoRR.exe @00474f10>
bool32 __cdecl Container_Mesh_GetBox(Container* cont, OUT Box3F* box);

// <LegoRR.exe @00474ff0>
void __cdecl Container_Mesh_SetEmissive(Container* cont, uint32 groupID,
										real32 r, real32 g, real32 b);

// <LegoRR.exe @00475020>
void __cdecl Container_Mesh_SetColourAlpha(Container* cont, uint32 groupID,
										   real32 r, real32 g, real32 b, real32 a);

// <LegoRR.exe: address not established>
void __cdecl Container_Transform(Container* cont, OUT Vector3F* dest, const Vector3F* src);

// <LegoRR.exe: address not established>
void __cdecl Container_InverseTransform(Container* cont, OUT Vector3F* dest, const Vector3F* src);

// <LegoRR.exe @004750b0>
void __cdecl Container_SetColourAlpha(Container* cont, real32 r, real32 g, real32 b, real32 a);

// <LegoRR.exe @00475120>
real32 __cdecl Container_MoveAnimation(Container* cont, real32 delta);

// <LegoRR.exe @00475140>
real32 __cdecl Container_SetAnimationTime(Container* cont, real32 time);

// <LegoRR.exe @00475300>
void __cdecl Container_ForceAnimationUpdate(Container* cont);

// <LegoRR.exe @00475390>
real32 __cdecl Container_GetAnimationTime(Container* cont);

// <LegoRR.exe @004753f0>
uint32 __cdecl Container_GetAnimationFrames(Container* cont);

// <LegoRR.exe @00475430>
void __cdecl Container_SetPosition(Container* cont, OPTIONAL Container* ref,
								   real32 x, real32 y, real32 z);

// <LegoRR.exe @00475470>
void __cdecl Container_SetOrientation(Container* cont, OPTIONAL Container* ref,
									  real32 dirx, real32 diry, real32 dirz, real32 upx, real32 upy, real32 upz);

// <LegoRR.exe @004754c0>
void __cdecl Container_GetPosition(Container* cont, OPTIONAL Container* ref, OUT Vector3F* pos);

// <LegoRR.exe @00475500>
void __cdecl Container_GetOrientation(Container* cont, OPTIONAL Container* ref, OPTIONAL OUT Vector3F* dir, OPTIONAL OUT Vector3F* up);

// <LegoRR.exe @00475580>
void __cdecl Container_AddRotation(Container* cont, Container_Combine combine,
								   real32 x, real32 y, real32 z, real32 angle);

// <LegoRR.exe @004755b0>
void __cdecl Container_AddScale(Container* cont, Container_Combine combine,
								real32 x, real32 y, real32 z);

// <LegoRR.exe @004755e0>
void __cdecl Container_AddTranslation(Container* cont, Container_Combine combine,
									  real32 x, real32 y, real32 z);

// <LegoRR.exe @00475610>
void __cdecl Container_ClearTransform(Container* cont);

// <LegoRR.exe @004756b0>
void __cdecl Container_AddTransform(Container* cont, Container_Combine combine,
									const Matrix4F* mat);

// <LegoRR.exe @004756d0>
real32 __cdecl Container_GetZXRatio(Container* cont);

// <LegoRR.exe @00475710>
void __cdecl Container_SetParent(Container* child, OPTIONAL Container* parent);

// <LegoRR.exe @004757a0>
Container* __cdecl Container_GetParent(Container* child);

// <LegoRR.exe @004757f0>
real32 __cdecl Container_GetTransCoef(Container* cont);

// <LegoRR.exe @00475830>
Container* __cdecl Container_SearchOwner(IDirect3DRMFrame3* frame);

// <LegoRR.exe @00475880>
Container* __cdecl Container_Frame_GetContainer(IDirect3DRMFrame3* frame);

// <LegoRR.exe @00475900>
void __cdecl Container_GetFrames(Container* cont, OPTIONAL Container* ref, OUT IDirect3DRMFrame3** contFrame, OUT IDirect3DRMFrame3** refFrame);

// <LegoRR.exe @00475930>
Container_Type __cdecl Container_ParseTypeString(const char* str, OUT bool32* noTexture);

/// LEGACY:
// <LegoRR.exe @004759f0>
void __cdecl Container_AddList(void);

// <LegoRR.exe @00475a70>
uint32 __cdecl Container_GetActivities(Container* cont, OUT IDirect3DRMFrame3** frameList, OUT AnimClone** acList, OUT char** nameList);

// <LegoRR.exe @00475c00>
void __cdecl Container_SetTypeData(Container* cont, OPTIONAL char* name, OPTIONAL IDirect3DRMLight* light, OPTIONAL IDirect3DRMMesh* mesh, OPTIONAL Mesh* transMesh);

// <LegoRR.exe @00475c80>
void __cdecl Container_FreeTypeData(Container* cont);

// <LegoRR.exe @00475d10>
bool32 __cdecl Container_AddActivity2(Container* cont, const char* filename, const char* actname, real32 transCo, uint32 trigger, const char* sample, AnimClone* origClone, bool32 lws, bool32 looping);

// <LegoRR.exe @00475e10>
void __cdecl Container_Frame_ReferenceDestroyCallback(IDirect3DRMObject* lpD3DRMobj, void* lpArg);

// <LegoRR.exe @00475e40>
IDirect3DRMFrame3* __cdecl Container_Frame_Find(Container* cont, const char* findName, bool32 hidden);

// <LegoRR.exe @00475f70>
void __cdecl Container_Frame_SetAppData(IDirect3DRMFrame3* frame, Container* owner,
										OPTIONAL AnimClone* animClone, OPTIONAL const char* asfname, OPTIONAL const uint32* frameCount,
										OPTIONAL const char* frameName, OPTIONAL const real32* currTime, OPTIONAL const real32* transCo,
										OPTIONAL const char* actSample, OPTIONAL void* soundRecord, OPTIONAL const uint32* trigger);

// <LegoRR.exe @004760e0>
void __cdecl Container_Frame_RemoveAppData(IDirect3DRMFrame3* frame);

// <LegoRR.exe @00476120>
Container* __cdecl Container_Frame_GetOwner(IDirect3DRMFrame3* frame);

// <LegoRR.exe @00476140>
const char* __cdecl Container_Frame_GetAnimSetFileName(IDirect3DRMFrame3* frame);

// <LegoRR.exe @00476160>
AnimClone* __cdecl Container_Frame_GetAnimClone(IDirect3DRMFrame3* frame);

// <LegoRR.exe @00476180>
uint32 __cdecl Container_Frame_GetFrameCount(IDirect3DRMFrame3* frame);

// <LegoRR.exe @004761a0>
real32 __cdecl Container_Frame_GetCurrTime(IDirect3DRMFrame3* frame);

// <LegoRR.exe @004761c0>
real32 __cdecl Container_Frame_GetTransCo(IDirect3DRMFrame3* frame);

// <LegoRR.exe @004761e0>
const char* __cdecl Container_Frame_GetSample(IDirect3DRMFrame3* frame);

// <LegoRR.exe @00476200>
uint32 __cdecl Container_Frame_GetTrigger(IDirect3DRMFrame3* frame);

// <LegoRR.exe @00476220>
void __cdecl Container_Frame_SafeAddChild(IDirect3DRMFrame3* parent, IDirect3DRMFrame3* child);

// <LegoRR.exe @00476270>
void __cdecl Container_Frame_FormatName(IDirect3DRMFrame3* frame, const char* msg, ...);

// <LegoRR.exe @004762f0>
void __cdecl Container_Frame_FreeName(IDirect3DRMFrame3* frame);

// <LegoRR.exe @00476310>
const char* __cdecl Container_Frame_GetName(IDirect3DRMFrame3* frame);

// <LegoRR.exe @00476330>
bool32 __cdecl Container_Frame_WalkTree(IDirect3DRMFrame3* frame, uint32 level,
										ContainerWalkTreeCallback Callback, void* data);

// <LegoRR.exe @00476410>
bool32 __cdecl Container_Frame_SearchCallback(IDirect3DRMFrame3* frame, void* data);

// <LegoRR.exe @004765c0>
AnimClone* __cdecl Container_LoadAnimSet(const char* fname, IDirect3DRMFrame3* frame, OUT uint32* frameCount, bool32 lws, bool32 looping);

// <LegoRR.exe @00476770>
uint32 __cdecl Container_GetAnimFileFrameCount(const char* fileData);

// <LegoRR.exe @004767e0>
bool32 __cdecl Container_FrameLoad(const char* fname, IDirect3DRMFrame3* frame);

// <LegoRR.exe @00476850>
IDirect3DRMMesh* __cdecl Container_MeshLoad(void* file_data, uint32 file_size, const char* file_name, IDirect3DRMFrame3* frame, bool32 noTexture);

// <LegoRR.exe @00476900>
HRESULT __cdecl Container_TextureLoadCallback(char* name, void* data, IDirect3DRMTexture3** texture);

// <LegoRR.exe @00476bf0>
void __cdecl Container_YFlipTexture(IDirect3DRMTexture3* texture);

// std::qsort callback for type: Container_TextureRef*
// <LegoRR.exe @00476ce0>
int __cdecl Container_TextureSetSort(const void* a, const void* b);

// <LegoRR.exe @00476d10>
void __cdecl Container_TextureDestroyCallback(IDirect3DRMObject* lpD3DRMobj, void* lpArg);

#pragma endregion

}
