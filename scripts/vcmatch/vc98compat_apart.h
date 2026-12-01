// vc98compat.h -- force-included ahead of every translated source (cl /FI,
// gcc -include). Supplies the C++11 vocabulary the the reference build source uses, in forms
// a 1997/98 compiler accepts. Two compilers read this file:
//   - Visual C++ 5.0 / 6.0 (_MSC_VER 1100 / 1200): the real byte-matching run.
//   - mingw GCC with -std=gnu++98: the stand-in used to test the translation
//     and the pipeline before (or without) the MSVC toolchain.
// Nothing here may change generated code for the vanilla functions: these are
// keywords that vanish, or inline helpers the optimiser removes.
#ifndef VC98COMPAT_H
#define VC98COMPAT_H

#define VC98_JOIN2(a, b) a##b
#define VC98_JOIN(a, b) VC98_JOIN2(a, b)

// --- Keywords -------------------------------------------------------------
#define nullptr 0
#define override
#define final
#define noexcept
#define static_assert(cond, msg) typedef char VC98_JOIN(vc98_static_assert_, __LINE__)[(cond) ? 1 : -1]

// MSVC SAL annotations (as gcc-compat.h does for the shipping build).
#define _In_
#define _In_opt_
#define _Out_
#define _Out_opt_
#define _Inout_
#define _Outptr_
#define _Out_writes_bytes_(x)
#define _Pre_null_
#define _Post_invalid_
#define _Check_return_
#define _Ret_maybenull_

#if defined(_MSC_VER)
// Pre-standard for-scope: `for (int i...)` twice in one block is a redefinition.
#define for if (0) ; else for
#if _MSC_VER < 1200
#define __forceinline __inline
#endif
#pragma warning(disable : 4005 4068 4099 4244 4305 4800 4996 4786)
#endif

// --- C library through std:: ----------------------------------------------
// VC5/6's <cstdio> etc. leave the C library in the global namespace only.
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <ctype.h>
#include <time.h>
#include <assert.h>
#include <stddef.h>

#if defined(_MSC_VER)
namespace std {
	using ::sprintf; using ::vsprintf; using ::printf; using ::fprintf; using ::sscanf;
	using ::fopen; using ::fclose; using ::fflush; using ::fread; using ::fwrite; using ::fseek;
	using ::ftell; using ::fgets; using ::fputs; using ::FILE;
	using ::fgetc; using ::fputc; using ::getc; using ::ungetc; using ::feof; using ::fscanf; using ::vfprintf;
	using ::atoi; using ::atof; using ::atol; using ::strtol; using ::strtoul; using ::strtod;
	using ::malloc; using ::calloc; using ::realloc; using ::free; using ::exit; using ::abort;
	using ::rand; using ::srand; using ::qsort; using ::bsearch; using ::abs; using ::labs;
	using ::memset; using ::memcpy; using ::memmove; using ::memcmp; using ::memchr;
	using ::strcpy; using ::strncpy; using ::strcat; using ::strncat; using ::strcmp; using ::strncmp;
	using ::strlen; using ::strchr; using ::strrchr; using ::strstr; using ::strtok; using ::_stricmp;
	using ::sqrt; using ::sin; using ::cos; using ::tan; using ::atan; using ::atan2; using ::asin;
	using ::acos; using ::fabs; using ::floor; using ::ceil; using ::fmod; using ::pow; using ::exp;
	using ::log; using ::log10; using ::modf;
	using ::isdigit; using ::isspace; using ::isalpha; using ::isalnum; using ::isupper; using ::islower;
	using ::toupper; using ::tolower; using ::isprint; using ::isxdigit;
	using ::time; using ::clock; using ::time_t; using ::size_t; using ::va_list;
	template <class T> inline const T& max(const T& a, const T& b) { return (a < b) ? b : a; }
	template <class T> inline const T& min(const T& a, const T& b) { return (b < a) ? b : a; }
}

// Overloads of intrinsic names (abs, sqrt, fmod) declared directly in std crash
// VC5 (C1001); declared elsewhere and brought in with a using-directive they work.
#include <float.h>
namespace vcm_std {
	inline float abs(float x) { return (float)::fabs(x); }
	inline double abs(double x) { return ::fabs(x); }
	inline float sqrt(float x) { return (float)::sqrt((double)x); }
	inline float floor(float x) { return (float)::floor((double)x); }
	inline float fmod(float x, float y) { return (float)::fmod((double)x, (double)y); }
	inline bool isfinite(double x) { return _finite(x) != 0; }
}
namespace std { using namespace vcm_std; }
#else
#include <cmath>
#include <cstdlib>
#include <algorithm>
namespace std {
	inline bool isfinite(double x) { return __builtin_isfinite(x); }
}
#endif

// --- C99 / later-CRT names the source uses -------------------------------
// <stdint.h> and <stdint.h>'s pointer types postdate VC5 (common.h's own typedefs are
// translated away; these are the spellings that appear directly in function bodies).
#if defined(_MSC_VER) && _MSC_VER < 1300
typedef signed char int8_t; typedef unsigned char uint8_t;
typedef short int16_t; typedef unsigned short uint16_t;
typedef int int32_t; typedef unsigned int uint32_t;
typedef __int64 int64_t; typedef unsigned __int64 uint64_t;
#ifndef _INTPTR_T_DEFINED
typedef int intptr_t;
#define _INTPTR_T_DEFINED
#endif
#ifndef _UINTPTR_T_DEFINED
typedef unsigned int uintptr_t;
#define _UINTPTR_T_DEFINED
#endif
#endif
#ifndef va_copy
#define va_copy(dest, src) ((dest) = (src))  // va_list is a plain pointer on x86
#endif
#if defined(_MSC_VER) && _MSC_VER < 1300
// VC7's intrinsic; a plain function here. The verifier judges whether the original
// swapped bytes this way (inline shifts) or called a helper.
inline unsigned long _byteswap_ulong(unsigned long v)
{ return (v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | (v << 24); }
// VC8's explicit 32-bit time_t names; VC5's time_t is already 32-bit, so same layout.
#include <io.h>
#define _finddata32_t _finddata_t
#define _findfirst32 _findfirst
#define _findnext32 _findnext
#endif

// --- C++17 library pieces the declarations use ---------------------------
namespace std {
	template <class T> inline const T& clamp(const T& v, const T& lo, const T& hi)
	{ return (v < lo) ? lo : (hi < v) ? hi : v; }

	struct nullopt_t { nullopt_t() {} };
#pragma bss_seg(".bss$vcn")
	extern const nullopt_t nullopt;
	inline void vcm_nullopt_lits(const char* p[]) { p[0] = "vcm_nullopt_0"; p[1] = "vcm_nullopt_1"; p[2] = "vcm_nullopt_2"; p[3] = "vcm_nullopt_3"; p[4] = "vcm_nullopt_4"; p[5] = "vcm_nullopt_5"; }
	extern int vcm_nullopt_p0;
#pragma bss_seg()

	// Minimal optional: enough for engine/Main.h's command-line option struct.
	template <class T> class optional {
	public:
		optional() : m_has(false), m_val() {}
		optional(const nullopt_t&) : m_has(false), m_val() {}
		optional(const T& v) : m_has(true), m_val(v) {}
		optional& operator=(const T& v) { m_has = true; m_val = v; return *this; }
		optional& operator=(const nullopt_t&) { m_has = false; return *this; }
		bool has_value() const { return m_has; }
		operator bool() const { return m_has; }
		const T& value() const { return m_val; }
		T& value() { return m_val; }
		const T& operator*() const { return m_val; }
		T& operator*() { return m_val; }
		const T* operator->() const { return &m_val; }
		T* operator->() { return &m_val; }
		T value_or(const T& d) const { return m_has ? m_val : d; }
		void reset() { m_has = false; }
	private:
		bool m_has;
		T m_val;
	};
}

// shared_ptr/make_shared/move: only so the reference build's input-system declarations
// parse (engine/input/InputButton.hpp). The functions that use them are the reference build
// additions with no vanilla counterpart.
namespace std {
	template <class T> class shared_ptr {
	public:
		shared_ptr() : m_p(0), m_n(0) {}
		shared_ptr(int) : m_p(0), m_n(0) {} // null (VC5: make_shared is translated to 0)
		explicit shared_ptr(T* p) : m_p(p), m_n(p ? new long(1) : 0) {}
		shared_ptr(const shared_ptr& o) : m_p(o.m_p), m_n(o.m_n) { if (m_n) ++*m_n; }
#if !defined(_MSC_VER) || _MSC_VER >= 1200 // VC5: member templates of class templates clash with the copy constructor
		template <class U> shared_ptr(const shared_ptr<U>& o) : m_p(o.get()), m_n(o.count_ptr()) { if (m_n) ++*m_n; }
#endif
		~shared_ptr() { release(); }
		shared_ptr& operator=(const shared_ptr& o) { if (o.m_n) ++*o.m_n; release(); m_p = o.m_p; m_n = o.m_n; return *this; }
		T* get() const { return m_p; }
		T* operator->() const { return m_p; }
		T& operator*() const { return *m_p; }
		operator bool() const { return m_p != 0; }
		void reset() { release(); m_p = 0; m_n = 0; }
		long* count_ptr() const { return m_n; }
	private:
		void release() { if (m_n && --*m_n == 0) { delete m_p; delete m_n; } }
		T* m_p;
		long* m_n;
	};
	template <class T> inline shared_ptr<T> make_shared() { return shared_ptr<T>(new T()); }
	template <class T, class A> inline shared_ptr<T> make_shared(const A& a) { return shared_ptr<T>(new T(a)); }
	template <class T, class A, class B> inline shared_ptr<T> make_shared(const A& a, const B& b) { return shared_ptr<T>(new T(a, b)); }
	template <class T, class A, class B, class C> inline shared_ptr<T> make_shared(const A& a, const B& b, const C& c) { return shared_ptr<T>(new T(a, b, c)); }
	template <class T> inline const T& move(const T& v) { return v; }
}

// numeric_limits: <limits> isn't in VC5's library. Only max()/min() of the integer types,
// as inline functions of constants (they fold away like the real ones).
namespace std {
	template <class T> struct numeric_limits;
#define VC98_LIMITS(T, lo, hi) template <> struct numeric_limits<T> { \
		static T min() { return (T)(lo); } static T max() { return (T)(hi); } };
	VC98_LIMITS(signed char, -128, 127) VC98_LIMITS(unsigned char, 0, 0xff)
	VC98_LIMITS(short, -32768, 32767) VC98_LIMITS(unsigned short, 0, 0xffff)
	VC98_LIMITS(int, -2147483647 - 1, 2147483647) VC98_LIMITS(unsigned int, 0, 0xffffffffU)
	VC98_LIMITS(long, -2147483647L - 1, 2147483647L) VC98_LIMITS(unsigned long, 0, 0xffffffffUL)
#undef VC98_LIMITS
}

// VC5's std::vector cannot be instantiated for types declared inside namespaces;
// translate.py points std::vector here for VC5. Only the reference build additions use vectors.
template <class T> class vcm_vector {
public:
	vcm_vector() : m_p(0), m_n(0), m_cap(0) {}
	~vcm_vector() { delete[] m_p; }
	unsigned size() const { return m_n; }
	bool empty() const { return m_n == 0; }
	T* data() { return m_p; }
	const T* data() const { return m_p; }
	T& front() { return m_p[0]; }
	const T& front() const { return m_p[0]; }
	T& back() { return m_p[m_n - 1]; }
	const T& back() const { return m_p[m_n - 1]; }
	T& operator[](unsigned i) { return m_p[i]; }
	const T& operator[](unsigned i) const { return m_p[i]; }
	T* begin() { return m_p; }
	T* end() { return m_p + m_n; }
	T* erase(T* pos) {
		unsigned i = (unsigned)(pos - m_p);
		for (unsigned j = i + 1; j < m_n; j++) m_p[j - 1] = m_p[j];
		--m_n;
		return m_p + i;
	}
	T* erase(T* first, T* last) {
		unsigned i = (unsigned)(first - m_p);
		unsigned count = (unsigned)(last - first);
		for (unsigned j = i + count; j < m_n; j++) m_p[j - count] = m_p[j];
		m_n -= count;
		return m_p + i;
	}
	void clear() { m_n = 0; }
	void push_back(const T& v) {
		if (m_n == m_cap) { unsigned c = m_cap ? m_cap * 2 : 8; T* q = new T[c]; for (unsigned i = 0; i < m_n; i++) q[i] = m_p[i]; delete[] m_p; m_p = q; m_cap = c; }
		m_p[m_n++] = v;
	}
private:
	T* m_p; unsigned m_n, m_cap;
};

// VC5's std::queue (over its deque) needs operator< on the element; same idea as above.
template <class T> class vcm_queue {
public:
	vcm_queue() : m_head(0) {}
	bool empty() const { return m_head == m_v.size(); }
	unsigned size() const { return m_v.size() - m_head; }
	T& front() { return m_v[m_head]; }
	void push(const T& v) { m_v.push_back(v); }
	void pop() { m_head++; }
private:
	vcm_vector<T> m_v; unsigned m_head;
};

// winnt.h's DEFINE_ENUM_FLAG_OPERATORS, in C++98 (plain inline functions).
// common.h's flags_enum() is pointed here by translate.py; only enums the
// translator left as real enums reach it.
#define VC98_ENUM_FLAG_OPERATORS(E) \
	inline E operator|(E a, E b) { return E(((int)a) | ((int)b)); } \
	inline E& operator|=(E& a, E b) { return (E&)(((int&)a) |= ((int)b)); } \
	inline E operator&(E a, E b) { return E(((int)a) & ((int)b)); } \
	inline E& operator&=(E& a, E b) { return (E&)(((int&)a) &= ((int)b)); } \
	inline E operator~(E a) { return E(~((int)a)); } \
	inline E operator^(E a, E b) { return E(((int)a) ^ ((int)b)); } \
	inline E& operator^=(E& a, E b) { return (E&)(((int&)a) ^= ((int)b)); }

// Newer than VC5: used by the reference build diagnostics and a few array loops.
#if defined(_MSC_VER) && _MSC_VER < 1300
#define __FUNCTION__ ""
#endif
#ifndef _countof
#define _countof(a) (sizeof(a) / sizeof((a)[0]))
#endif
#ifndef UINT32_MAX
#define UINT32_MAX 0xffffffffU
#endif
#ifndef DSBVOLUME_MAX
#define DSBVOLUME_MAX 0
#define DSBVOLUME_MIN -10000
#endif

// VC5 ships DirectX 3 headers; the game uses a few DirectX 5 interfaces. Only
// pointers to them are needed for declarations (functions that call their
// methods fail to compile and are reported nocompile, not guessed at).
#if defined(_MSC_VER) && _MSC_VER < 1200
struct IDirect3D2; typedef struct IDirect3D2* LPDIRECT3D2;
struct IDirect3DDevice2; typedef struct IDirect3DDevice2* LPDIRECT3DDEVICE2;
struct IDirect3DViewport2; typedef struct IDirect3DViewport2* LPDIRECT3DVIEWPORT2;
struct IDirect3DTexture2; typedef struct IDirect3DTexture2* LPDIRECT3DTEXTURE2;
struct IDirect3DMaterial2; typedef struct IDirect3DMaterial2* LPDIRECT3DMATERIAL2;
// DirectX 6 names some the reference build declarations use
struct IDirect3D3; typedef struct IDirect3D3* LPDIRECT3D3;
struct IDirect3DDevice3; typedef struct IDirect3DDevice3* LPDIRECT3DDEVICE3;
struct IDirect3DMaterial3; typedef struct IDirect3DMaterial3* LPDIRECT3DMATERIAL3;
struct IDirect3DViewport3; typedef struct IDirect3DViewport3* LPDIRECT3DVIEWPORT3;
struct IDirectDraw4; typedef struct IDirectDraw4* LPDIRECTDRAW4;
struct IDirectDrawSurface3; typedef struct IDirectDrawSurface3* LPDIRECTDRAWSURFACE3;
struct IDirectDrawSurface4; typedef struct IDirectDrawSurface4* LPDIRECTDRAWSURFACE4;
struct _GUID; typedef const struct _GUID* LPCGUID;
#endif

#endif // VC98COMPAT_H
