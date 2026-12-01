
/* 64 file-scope symbols: VC5 symbol-counter shift (see notes.md) */
extern int vc5pad_sgm64_00, vc5pad_sgm64_01, vc5pad_sgm64_02, vc5pad_sgm64_03, vc5pad_sgm64_04, vc5pad_sgm64_05, vc5pad_sgm64_06, vc5pad_sgm64_07;
extern int vc5pad_sgm64_08, vc5pad_sgm64_09, vc5pad_sgm64_10, vc5pad_sgm64_11, vc5pad_sgm64_12, vc5pad_sgm64_13, vc5pad_sgm64_14, vc5pad_sgm64_15;
extern int vc5pad_sgm64_16, vc5pad_sgm64_17, vc5pad_sgm64_18, vc5pad_sgm64_19, vc5pad_sgm64_20, vc5pad_sgm64_21, vc5pad_sgm64_22, vc5pad_sgm64_23;
extern int vc5pad_sgm64_24, vc5pad_sgm64_25, vc5pad_sgm64_26, vc5pad_sgm64_27, vc5pad_sgm64_28, vc5pad_sgm64_29, vc5pad_sgm64_30, vc5pad_sgm64_31;
extern int vc5pad_sgm64_32, vc5pad_sgm64_33, vc5pad_sgm64_34, vc5pad_sgm64_35, vc5pad_sgm64_36, vc5pad_sgm64_37, vc5pad_sgm64_38, vc5pad_sgm64_39;
extern int vc5pad_sgm64_40, vc5pad_sgm64_41, vc5pad_sgm64_42, vc5pad_sgm64_43, vc5pad_sgm64_44, vc5pad_sgm64_45, vc5pad_sgm64_46, vc5pad_sgm64_47;
extern int vc5pad_sgm64_48, vc5pad_sgm64_49, vc5pad_sgm64_50, vc5pad_sgm64_51, vc5pad_sgm64_52, vc5pad_sgm64_53, vc5pad_sgm64_54, vc5pad_sgm64_55;
extern int vc5pad_sgm64_56, vc5pad_sgm64_57, vc5pad_sgm64_58, vc5pad_sgm64_59, vc5pad_sgm64_60, vc5pad_sgm64_61, vc5pad_sgm64_62, vc5pad_sgm64_63;
/* vcmatch-c @00483500 */
// <LegoRR.exe @00483240>
int __cdecl Mesh_SetGroupMaterial(void* mesh, unsigned long groupID, const void* mat)
{
	struct D3DCOLORVALUE { float r, g, b, a; };
	struct D3DMATERIAL {
		unsigned long dwSize;
		struct D3DCOLORVALUE diffuse, ambient, specular, emissive;
		float power;
		unsigned long hTexture, dwRampSize;
	};
	struct Mesh_Group {
		unsigned long faceDataSize, vertexCount;
		unsigned short* faceData;
		void* vertices;
		struct D3DMATERIAL material;
		void* imText;
		unsigned long renderFlags;
		void* lightWaveSurfaceInfo;
		unsigned long flags;
	};
	struct Mesh { unsigned long groupCount, listSize; struct Mesh_Group* groupList; };

	((struct Mesh*)mesh)->groupList[groupID].material = (*(const struct D3DMATERIAL*)mat);

	return 1;
}


/* vcmatch-c @00483530 */
// <LegoRR.exe @00483270>
int __cdecl Mesh_SetGroupColour(void* mesh, unsigned long groupID, float r, float g, float b, unsigned long type)
{
	struct D3DCOLORVALUE { float r, g, b, a; };
	struct D3DMATERIAL {
		unsigned long dwSize;
		struct D3DCOLORVALUE diffuse, ambient, specular, emissive;
		float power;
		unsigned long hTexture, dwRampSize;
	};
	struct Mesh_Group {
		unsigned long faceDataSize, vertexCount;
		unsigned short* faceData;
		void* vertices;
		struct D3DMATERIAL material;
		void* imText;
		unsigned long renderFlags;
		void* lightWaveSurfaceInfo;
		unsigned long flags;
	};
	struct Mesh { unsigned long groupCount, listSize; struct Mesh_Group* groupList; };
	extern struct D3DMATERIAL* __cdecl Mesh_GetGroupMaterial(void* mesh, unsigned long groupID);
	struct Mesh_Group* group = &((struct Mesh*)mesh)->groupList[groupID];
	struct D3DMATERIAL* material;

	material = Mesh_GetGroupMaterial( mesh, groupID );

	if( r < 0.0f )
		r = 0.0f;
	if( g < 0.0f )
		g = 0.0f;
	if( b < 0.0f )
		b = 0.0f;
	if( r > 1.0f )
		r = 1.0f;
	if( g > 1.0f )
		g = 1.0f;
	if( b > 1.0f )
		b = 1.0f;

	if( type == 0 )
	{
		material->diffuse.r = r;
		material->diffuse.g = g;
		material->diffuse.b = b;

		if( (r == 1.0f) && (g == 1.0f) && (b == 1.0f) )
			group->flags |= 0x100000;
		else
			group->flags &= ~0x100000;
	}
	else if( type == 1 )
	{
		material->ambient.r = r;
		material->ambient.g = g;
		material->ambient.b = b;
	}
	else if( type == 3 )
	{
		material->emissive.r = r;
		material->emissive.g = g;
		material->emissive.b = b;
	}
	else if( type == 2 )
	{
		material->specular.r = r;
		material->specular.g = g;
		material->specular.b = b;
	}

	return 1;
}
