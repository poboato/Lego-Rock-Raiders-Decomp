// VC5 counter compensation for the C++ standard library headers this source does not use.
// VC5's code for a function depends on a file-wide counter; the STL headers the working tree included ticked it
// 14749 times, 1739 more at the end of the file (1747 with /GX), and created the string literals below.
// Nothing here is emitted: unused externs, unused inline functions. Per-module totals: vcmatch.py MODULE_FLAGS.
#define VCM_P1(p) extern int p;
#define VCM_Q1(p) inline int p##0() { return 0; } inline int p##1() { return p##0(); }
#define VCM_P2(p) VCM_P1(p##a) VCM_P1(p##b)
#define VCM_Q2(p) VCM_Q1(p##a) VCM_Q1(p##b)
#define VCM_P4(p) VCM_P2(p##a) VCM_P2(p##b)
#define VCM_Q4(p) VCM_Q2(p##a) VCM_Q2(p##b)
#define VCM_P8(p) VCM_P4(p##a) VCM_P4(p##b)
#define VCM_Q8(p) VCM_Q4(p##a) VCM_Q4(p##b)
#define VCM_P16(p) VCM_P8(p##a) VCM_P8(p##b)
#define VCM_Q16(p) VCM_Q8(p##a) VCM_Q8(p##b)
#define VCM_P32(p) VCM_P16(p##a) VCM_P16(p##b)
#define VCM_Q32(p) VCM_Q16(p##a) VCM_Q16(p##b)
#define VCM_P64(p) VCM_P32(p##a) VCM_P32(p##b)
#define VCM_Q64(p) VCM_Q32(p##a) VCM_Q32(p##b)
#define VCM_P128(p) VCM_P64(p##a) VCM_P64(p##b)
#define VCM_Q128(p) VCM_Q64(p##a) VCM_Q64(p##b)
#define VCM_P256(p) VCM_P128(p##a) VCM_P128(p##b)
#define VCM_Q256(p) VCM_Q128(p##a) VCM_Q128(p##b)
#define VCM_P512(p) VCM_P256(p##a) VCM_P256(p##b)
#define VCM_Q512(p) VCM_Q256(p##a) VCM_Q256(p##b)
#define VCM_P1024(p) VCM_P512(p##a) VCM_P512(p##b)
#define VCM_Q1024(p) VCM_Q512(p##a) VCM_Q512(p##b)
#define VCM_P2048(p) VCM_P1024(p##a) VCM_P1024(p##b)
#define VCM_Q2048(p) VCM_Q1024(p##a) VCM_Q1024(p##b)
#define VCM_P4096(p) VCM_P2048(p##a) VCM_P2048(p##b)
#define VCM_Q4096(p) VCM_Q2048(p##a) VCM_Q2048(p##b)
#define VCM_P8192(p) VCM_P4096(p##a) VCM_P4096(p##b)
#define VCM_Q8192(p) VCM_Q4096(p##a) VCM_Q4096(p##b)
#define VCM_P16384(p) VCM_P8192(p##a) VCM_P8192(p##b)
#define VCM_Q16384(p) VCM_Q8192(p##a) VCM_Q8192(p##b)
inline void vcm_stl_literals(const char* p[]) { p[0] = "bad exception"; p[1] = "bad allocation"; p[2] = ""; p[3] = "bad cast"; p[4] = "bad typeid"; p[5] = ":Sun:Sunday:Mon:Monday:Tue:Tuesday"; p[6] = ":Wed:Wednesday:Thu:Thursday:Fri:Friday"; p[7] = ":Sat:Saturday"; p[8] = ":Jan:January:Feb:February:Mar:March"; p[9] = ":Apr:April:May:May:Jun:June"; p[10] = ":Jul:July:Aug:August:Sep:September"; p[11] = ":Oct:October:Nov:November:Dec:December"; p[12] = "false"; p[13] = "true"; p[14] = "no"; p[15] = "yes"; p[16] = "missing locale facet"; p[17] = "0123456789abcdefABCDEF"; p[18] = "%p"; p[19] = "E"; p[20] = "e"; p[21] = ","; p[22] = "invalid vector<T> subscript"; p[23] = "invalid vector<bool> subscript"; p[24] = "invalid deque<T> subscript"; }
#ifndef VCM_STLPAD_P
#ifdef _CPPUNWIND
#define VCM_STLPAD_P 7833
#define VCM_STLPAD_Q 1722
#else
#define VCM_STLPAD_P 7865
#define VCM_STLPAD_Q 1714
#endif
#endif
#if (VCM_STLPAD_Q) & 16384
VCM_Q16384(vcm_stl_q_16384)
#endif
#if (VCM_STLPAD_Q) & 8192
VCM_Q8192(vcm_stl_q_8192)
#endif
#if (VCM_STLPAD_Q) & 4096
VCM_Q4096(vcm_stl_q_4096)
#endif
#if (VCM_STLPAD_Q) & 2048
VCM_Q2048(vcm_stl_q_2048)
#endif
#if (VCM_STLPAD_Q) & 1024
VCM_Q1024(vcm_stl_q_1024)
#endif
#if (VCM_STLPAD_Q) & 512
VCM_Q512(vcm_stl_q_512)
#endif
#if (VCM_STLPAD_Q) & 256
VCM_Q256(vcm_stl_q_256)
#endif
#if (VCM_STLPAD_Q) & 128
VCM_Q128(vcm_stl_q_128)
#endif
#if (VCM_STLPAD_Q) & 64
VCM_Q64(vcm_stl_q_64)
#endif
#if (VCM_STLPAD_Q) & 32
VCM_Q32(vcm_stl_q_32)
#endif
#if (VCM_STLPAD_Q) & 16
VCM_Q16(vcm_stl_q_16)
#endif
#if (VCM_STLPAD_Q) & 8
VCM_Q8(vcm_stl_q_8)
#endif
#if (VCM_STLPAD_Q) & 4
VCM_Q4(vcm_stl_q_4)
#endif
#if (VCM_STLPAD_Q) & 2
VCM_Q2(vcm_stl_q_2)
#endif
#if (VCM_STLPAD_Q) & 1
VCM_Q1(vcm_stl_q_1)
#endif
#if (VCM_STLPAD_P) & 16384
VCM_P16384(vcm_stl_p_16384)
#endif
#if (VCM_STLPAD_P) & 8192
VCM_P8192(vcm_stl_p_8192)
#endif
#if (VCM_STLPAD_P) & 4096
VCM_P4096(vcm_stl_p_4096)
#endif
#if (VCM_STLPAD_P) & 2048
VCM_P2048(vcm_stl_p_2048)
#endif
#if (VCM_STLPAD_P) & 1024
VCM_P1024(vcm_stl_p_1024)
#endif
#if (VCM_STLPAD_P) & 512
VCM_P512(vcm_stl_p_512)
#endif
#if (VCM_STLPAD_P) & 256
VCM_P256(vcm_stl_p_256)
#endif
#if (VCM_STLPAD_P) & 128
VCM_P128(vcm_stl_p_128)
#endif
#if (VCM_STLPAD_P) & 64
VCM_P64(vcm_stl_p_64)
#endif
#if (VCM_STLPAD_P) & 32
VCM_P32(vcm_stl_p_32)
#endif
#if (VCM_STLPAD_P) & 16
VCM_P16(vcm_stl_p_16)
#endif
#if (VCM_STLPAD_P) & 8
VCM_P8(vcm_stl_p_8)
#endif
#if (VCM_STLPAD_P) & 4
VCM_P4(vcm_stl_p_4)
#endif
#if (VCM_STLPAD_P) & 2
VCM_P2(vcm_stl_p_2)
#endif
#if (VCM_STLPAD_P) & 1
VCM_P1(vcm_stl_p_1)
#endif
