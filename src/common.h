// common.h : Include file for standard C runtime include files,
//            or project specific include files.
//

#pragma once






// BEGIN VC5_SYMPAD
// VC5_SYMPAD(n); above a function's address comment adds n file-scope symbols in
// the vanilla build, so VC5's symbol counter reaches that function where it did in
// 1998. The mod build declares nothing.

#define VC5_SYMPAD(n) VC5_SYMPAD_X(n, __LINE__)
#define VC5_SYMPAD_X(n, l) VC5_SYMPAD_Y(n, l)   // expands __LINE__ first
#define VC5_SYMPAD_Y(n, l) VC5_SYMPAD_##n(vc5_sympad_##l)
#define VC5_P1(p) extern int p
#define VC5_P2(p) VC5_P1(p##a); VC5_P1(p##b)
#define VC5_P4(p) VC5_P2(p##a); VC5_P2(p##b)
#define VC5_P8(p) VC5_P4(p##a); VC5_P4(p##b)
#define VC5_P16(p) VC5_P8(p##a); VC5_P8(p##b)
#define VC5_P32(p) VC5_P16(p##a); VC5_P16(p##b)
#define VC5_P64(p) VC5_P32(p##a); VC5_P32(p##b)
#define VC5_P128(p) VC5_P64(p##a); VC5_P64(p##b)
#define VC5_P256(p) VC5_P128(p##a); VC5_P128(p##b)
#define VC5_SYMPAD_6(p) VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_11(p) VC5_P8(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_12(p) VC5_P8(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_14(p) VC5_P8(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_19(p) VC5_P16(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_20(p) VC5_P16(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_21(p) VC5_P16(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_22(p) VC5_P16(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_23(p) VC5_P16(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_24(p) VC5_P16(p##_1); VC5_P8(p##_0)
#define VC5_SYMPAD_25(p) VC5_P16(p##_2); VC5_P8(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_26(p) VC5_P16(p##_2); VC5_P8(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_29(p) VC5_P16(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_30(p) VC5_P16(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_31(p) VC5_P16(p##_4); VC5_P8(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_32(p) VC5_P32(p##_0)
#define VC5_SYMPAD_33(p) VC5_P32(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_34(p) VC5_P32(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_35(p) VC5_P32(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_36(p) VC5_P32(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_37(p) VC5_P32(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_38(p) VC5_P32(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_39(p) VC5_P32(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_40(p) VC5_P32(p##_1); VC5_P8(p##_0)
#define VC5_SYMPAD_41(p) VC5_P32(p##_2); VC5_P8(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_42(p) VC5_P32(p##_2); VC5_P8(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_44(p) VC5_P32(p##_2); VC5_P8(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_45(p) VC5_P32(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_46(p) VC5_P32(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_47(p) VC5_P32(p##_4); VC5_P8(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_49(p) VC5_P32(p##_2); VC5_P16(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_50(p) VC5_P32(p##_2); VC5_P16(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_51(p) VC5_P32(p##_3); VC5_P16(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_53(p) VC5_P32(p##_3); VC5_P16(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_54(p) VC5_P32(p##_3); VC5_P16(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_55(p) VC5_P32(p##_4); VC5_P16(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_57(p) VC5_P32(p##_3); VC5_P16(p##_2); VC5_P8(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_59(p) VC5_P32(p##_4); VC5_P16(p##_3); VC5_P8(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_61(p) VC5_P32(p##_4); VC5_P16(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_62(p) VC5_P32(p##_4); VC5_P16(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_63(p) VC5_P32(p##_5); VC5_P16(p##_4); VC5_P8(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_64(p) VC5_P64(p##_0)
#define VC5_SYMPAD_65(p) VC5_P64(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_66(p) VC5_P64(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_67(p) VC5_P64(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_68(p) VC5_P64(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_70(p) VC5_P64(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_71(p) VC5_P64(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_72(p) VC5_P64(p##_1); VC5_P8(p##_0)
#define VC5_SYMPAD_73(p) VC5_P64(p##_2); VC5_P8(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_74(p) VC5_P64(p##_2); VC5_P8(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_75(p) VC5_P64(p##_3); VC5_P8(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_76(p) VC5_P64(p##_2); VC5_P8(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_77(p) VC5_P64(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_78(p) VC5_P64(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_79(p) VC5_P64(p##_4); VC5_P8(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_80(p) VC5_P64(p##_1); VC5_P16(p##_0)
#define VC5_SYMPAD_81(p) VC5_P64(p##_2); VC5_P16(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_82(p) VC5_P64(p##_2); VC5_P16(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_84(p) VC5_P64(p##_2); VC5_P16(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_85(p) VC5_P64(p##_3); VC5_P16(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_86(p) VC5_P64(p##_3); VC5_P16(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_87(p) VC5_P64(p##_4); VC5_P16(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_88(p) VC5_P64(p##_2); VC5_P16(p##_1); VC5_P8(p##_0)
#define VC5_SYMPAD_89(p) VC5_P64(p##_3); VC5_P16(p##_2); VC5_P8(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_90(p) VC5_P64(p##_3); VC5_P16(p##_2); VC5_P8(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_91(p) VC5_P64(p##_4); VC5_P16(p##_3); VC5_P8(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_92(p) VC5_P64(p##_3); VC5_P16(p##_2); VC5_P8(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_93(p) VC5_P64(p##_4); VC5_P16(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_94(p) VC5_P64(p##_4); VC5_P16(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_95(p) VC5_P64(p##_5); VC5_P16(p##_4); VC5_P8(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_96(p) VC5_P64(p##_1); VC5_P32(p##_0)
#define VC5_SYMPAD_97(p) VC5_P64(p##_2); VC5_P32(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_98(p) VC5_P64(p##_2); VC5_P32(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_99(p) VC5_P64(p##_3); VC5_P32(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_100(p) VC5_P64(p##_2); VC5_P32(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_101(p) VC5_P64(p##_3); VC5_P32(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_102(p) VC5_P64(p##_3); VC5_P32(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_103(p) VC5_P64(p##_4); VC5_P32(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_105(p) VC5_P64(p##_3); VC5_P32(p##_2); VC5_P8(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_106(p) VC5_P64(p##_3); VC5_P32(p##_2); VC5_P8(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_107(p) VC5_P64(p##_4); VC5_P32(p##_3); VC5_P8(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_108(p) VC5_P64(p##_3); VC5_P32(p##_2); VC5_P8(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_109(p) VC5_P64(p##_4); VC5_P32(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_110(p) VC5_P64(p##_4); VC5_P32(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_111(p) VC5_P64(p##_5); VC5_P32(p##_4); VC5_P8(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_112(p) VC5_P64(p##_2); VC5_P32(p##_1); VC5_P16(p##_0)
#define VC5_SYMPAD_114(p) VC5_P64(p##_3); VC5_P32(p##_2); VC5_P16(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_115(p) VC5_P64(p##_4); VC5_P32(p##_3); VC5_P16(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_116(p) VC5_P64(p##_3); VC5_P32(p##_2); VC5_P16(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_117(p) VC5_P64(p##_4); VC5_P32(p##_3); VC5_P16(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_118(p) VC5_P64(p##_4); VC5_P32(p##_3); VC5_P16(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_121(p) VC5_P64(p##_4); VC5_P32(p##_3); VC5_P16(p##_2); VC5_P8(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_122(p) VC5_P64(p##_4); VC5_P32(p##_3); VC5_P16(p##_2); VC5_P8(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_123(p) VC5_P64(p##_5); VC5_P32(p##_4); VC5_P16(p##_3); VC5_P8(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_124(p) VC5_P64(p##_4); VC5_P32(p##_3); VC5_P16(p##_2); VC5_P8(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_125(p) VC5_P64(p##_5); VC5_P32(p##_4); VC5_P16(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_126(p) VC5_P64(p##_5); VC5_P32(p##_4); VC5_P16(p##_3); VC5_P8(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_128(p) VC5_P128(p##_0)
#define VC5_SYMPAD_129(p) VC5_P128(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_130(p) VC5_P128(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_131(p) VC5_P128(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_132(p) VC5_P128(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_133(p) VC5_P128(p##_2); VC5_P4(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_134(p) VC5_P128(p##_2); VC5_P4(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_135(p) VC5_P128(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_136(p) VC5_P128(p##_1); VC5_P8(p##_0)
#define VC5_SYMPAD_137(p) VC5_P128(p##_2); VC5_P8(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_138(p) VC5_P128(p##_2); VC5_P8(p##_1); VC5_P2(p##_0)
#define VC5_SYMPAD_139(p) VC5_P128(p##_3); VC5_P8(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_140(p) VC5_P128(p##_2); VC5_P8(p##_1); VC5_P4(p##_0)
#define VC5_SYMPAD_1(p) VC5_P1(p##_0)
#define VC5_SYMPAD_2(p) VC5_P2(p##_1)
#define VC5_SYMPAD_3(p) VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_4(p) VC5_P4(p##_2)
#define VC5_SYMPAD_5(p) VC5_P4(p##_2); VC5_P1(p##_0)
#define VC5_SYMPAD_7(p) VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_8(p) VC5_P8(p##_3)
#define VC5_SYMPAD_9(p) VC5_P8(p##_3); VC5_P1(p##_0)
#define VC5_SYMPAD_10(p) VC5_P8(p##_3); VC5_P2(p##_1)
#define VC5_SYMPAD_13(p) VC5_P8(p##_3); VC5_P4(p##_2); VC5_P1(p##_0)
#define VC5_SYMPAD_15(p) VC5_P8(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_16(p) VC5_P16(p##_4)
#define VC5_SYMPAD_17(p) VC5_P16(p##_4); VC5_P1(p##_0)
#define VC5_SYMPAD_18(p) VC5_P16(p##_4); VC5_P2(p##_1)
#define VC5_SYMPAD_27(p) VC5_P16(p##_4); VC5_P8(p##_3); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_28(p) VC5_P16(p##_4); VC5_P8(p##_3); VC5_P4(p##_2)
#define VC5_SYMPAD_43(p) VC5_P32(p##_5); VC5_P8(p##_3); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_48(p) VC5_P32(p##_5); VC5_P16(p##_4)
#define VC5_SYMPAD_52(p) VC5_P32(p##_5); VC5_P16(p##_4); VC5_P4(p##_2)
#define VC5_SYMPAD_56(p) VC5_P32(p##_5); VC5_P16(p##_4); VC5_P8(p##_3)
#define VC5_SYMPAD_58(p) VC5_P32(p##_5); VC5_P16(p##_4); VC5_P8(p##_3); VC5_P2(p##_1)
#define VC5_SYMPAD_60(p) VC5_P32(p##_5); VC5_P16(p##_4); VC5_P8(p##_3); VC5_P4(p##_2)
#define VC5_SYMPAD_69(p) VC5_P64(p##_6); VC5_P4(p##_2); VC5_P1(p##_0)
#define VC5_SYMPAD_83(p) VC5_P64(p##_6); VC5_P16(p##_4); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_104(p) VC5_P64(p##_6); VC5_P32(p##_5); VC5_P8(p##_3)
#define VC5_SYMPAD_113(p) VC5_P64(p##_6); VC5_P32(p##_5); VC5_P16(p##_4); VC5_P1(p##_0)
#define VC5_SYMPAD_119(p) VC5_P64(p##_6); VC5_P32(p##_5); VC5_P16(p##_4); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_120(p) VC5_P64(p##_6); VC5_P32(p##_5); VC5_P16(p##_4); VC5_P8(p##_3)
#define VC5_SYMPAD_127(p) VC5_P64(p##_6); VC5_P32(p##_5); VC5_P16(p##_4); VC5_P8(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_141(p) VC5_P128(p##_7); VC5_P8(p##_3); VC5_P4(p##_2); VC5_P1(p##_0)
#define VC5_SYMPAD_240(p) VC5_P128(p##_7); VC5_P64(p##_6); VC5_P32(p##_5); VC5_P16(p##_4)
#define VC5_SYMPAD_255(p) VC5_P128(p##_7); VC5_P64(p##_6); VC5_P32(p##_5); VC5_P16(p##_4); VC5_P8(p##_3); VC5_P4(p##_2); VC5_P2(p##_1); VC5_P1(p##_0)
#define VC5_SYMPAD_257(p) VC5_P256(p##_8); VC5_P1(p##_0)
#define VC5_SYMPAD_258(p) VC5_P256(p##_8); VC5_P2(p##_1)
#define VC5_SYMPAD_261(p) VC5_P256(p##_8); VC5_P4(p##_2); VC5_P1(p##_0)
#define VC5_SYMPAD_285(p) VC5_P256(p##_8); VC5_P16(p##_4); VC5_P8(p##_3); VC5_P4(p##_2); VC5_P1(p##_0)
#define VC5_SYMPAD_324(p) VC5_P256(p##_8); VC5_P64(p##_6); VC5_P4(p##_2)
#define VC5_SYMPAD_340(p) VC5_P256(p##_8); VC5_P64(p##_6); VC5_P16(p##_4); VC5_P4(p##_2)
#define VC5_SYMPAD_464(p) VC5_P256(p##_8); VC5_P128(p##_7); VC5_P64(p##_6); VC5_P16(p##_4)

// END VC5_SYMPAD

#pragma warning (push)
#pragma warning (disable : 4005)

#pragma region Windows Includes

// I give up on trying to remove windows.h from common.h....
#include "platform/windows.h"

#pragma endregion

#pragma region C/C++ RunTime Includes
// C++ RunTime Header Files
#include <cmath>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <cstdarg>
#include <cassert>
#include <ctime>
#include <cstdint>
#include <cstddef>

// Windows C RunTime Header Files
#include <direct.h>
#include <io.h>
#pragma endregion

#pragma warning (pop)

#pragma region undef min max

#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif

#pragma endregion

// Most of these are from older projects, and will be refactored-away later
#pragma region Global Configuration Settings

// Use `int32_t`, `uint32_t`, etc. over `int`, `unsigned int` for typedefs.
#define USE_STDINT_TYPEDEFS

// Always show cursor? (default is false)
#define SHOWCURSOR true
// Default to windowed mode when opening the Mode Selection Dialog (default is false)
#define DEFAULTWINDOWED true

// On startup, the program will only run if another instance is not already running. (default is true)
#define USEMUTEX true





// Don't read standard command line parameters into our arguments
#define IGNORESTANDARDPARAMETERS true

#pragma endregion

#pragma region Debug Configuration Settings

// Removes sections of code that initialize unused features
#define DEBUG_REMOVEUNUSED
// Set this here to stop CD-ROM drive from spinning up all the time.
#define DEBUG_IGNORECD
// Include 32-bit registered screen mode
#define DEBUG_INCLUDE32BIT
// Ignore whether our desired screen mode is registerd by LRR (such as ignoring bit depth)
//#define DEBUG_IGNOREREGISTERED

#pragma endregion

#pragma region GODS constants

// Standard Gods engine FPS constant. Used everywhere
#define STANDARD_FRAMERATE		25.0f
#define STANDARD_FRAMERATEI		25

#pragma endregion

#pragma region Basic type definitions

// Ansi single-byte/multi-byte character strings
typedef char			ansi;
typedef ansi*			ansi_str;
typedef const ansi*		const_ansi_str;

// unsigned ansi for scenarios where GODS uses unsigned character comparisons.
typedef unsigned char	uansi;
typedef uansi*			uansi_str;
typedef const uansi*	const_uansi_str;

// Informative typedefs for single-byte characters that should never be > 0x7f
typedef ansi			ascii;
typedef ascii*			ascii_str;
typedef const ascii*	const_ascii_str;

// Wide 2-byte unicode character strings (Windows specific)
typedef wchar_t			wide;
typedef wide*			wide_str;
typedef const wide*		const_wide_str;

/*typedef wchar_t			utf16;
typedef utf16*			utf16_str;
typedef const utf16*	const_utf16_str;

typedef wchar_t			unicode;
typedef unicode*		unicode_str;
typedef const unicode*	const_unicode_str;*/

/// REMOVEME: Old char typedefs
typedef char			char8;
typedef signed char		schar8;
typedef unsigned char	uchar8;

#ifdef USE_STDINT_TYPEDEFS

typedef int8_t			sint8;
typedef uint8_t			uint8;
typedef int16_t			sint16;
typedef uint16_t		uint16;
typedef int32_t			sint32;
typedef uint32_t		uint32;
typedef int64_t			sint64;
typedef uint64_t		uint64;

#else

typedef signed char			sint8;
typedef unsigned char		uint8;
typedef short				sint16;
typedef unsigned short		uint16;
typedef int					sint32;
typedef unsigned int		uint32;
typedef long long			sint64;
typedef unsigned long long	uint64;

#endif

typedef float			real32;
typedef double			real64;

typedef sint32			bool32; // WIN BOOL
typedef uint16			bool16;
typedef uint8			bool8;

typedef uint32			colour32;

// Ghidra's decompiler type names, kept because code written from its pseudocode uses
// them. They are the same types, so no code changes.

typedef unsigned int		uint;
typedef unsigned short		ushort;
typedef unsigned char		uchar;
typedef unsigned long		ulong;
typedef sint64				longlong;
typedef uint64				ulonglong;
typedef sint32				int32;
typedef long double			float10;   // was in Maths.cpp; Ghidra's x87 type (a double in VC5)

#pragma endregion

#pragma region CPP Helpers





#pragma endregion

#pragma region Macro functions

// Gets the name of a symbol as a C string
#define nameof_(symbol) #symbol
#define nameof(symbol) nameof_(symbol)

#define assert_sizeof(type, size) static_assert(sizeof(type) == (size), "Improper type size for " nameof(type))

// assert_sizeof with the line its check had in the working tree: for VC5 the check is a typedef named after the
// line (vc98compat.h), and those names reach the compiler's register choices, so they are kept.
#ifdef VC98_JOIN
#define assert_sizeof_at(type, size, line) typedef char VC98_JOIN(vc98_static_assert_, line)[(sizeof(type) == (size)) ? 1 : -1]
#else
#define assert_sizeof_at(type, size, line) assert_sizeof(type, size)
#endif
#define enum_scoped_end_at(name, size, line) \
	assert_sizeof_at(name, size, line); \
	} using name = _ns_##name::name
#define flags_scoped_end_at(name, size, line) \
	flags_enum(name); \
	enum_scoped_end_at(name, size, line)


// Flags helpers
#define hasFlagValue(flags, f)		((flags) & (f))
#define setFlagValue(flags, f, on)	((flags) = ((on) ? ((flags) | (f)) : ((flags) & ~(f))))
#define toggleFlagValue(flags, f)	setFlagValue((flags), (f), ((flags) & (f))) // Could also use ^= here (but that doesn't gurantee success with multi-bit flag values)
#define allFlagValues(flags, f)		(((flags) & (f)) == (f))

// Shorthand cast to unsigned character for GODS string comparisons
#define uchr(c) ((uansi)(c))
#define ustr(c) ((uansi_str)(c))
#define ucstr(c) ((const_uansi_str)(c))

#define noinline(funcname) _noinline_ ##funcname

#define flags_enum(name) \
	DEFINE_ENUM_FLAG_OPERATORS(name)

#define enum_scoped(name) \
	namespace _ns_ ##name { \
	enum name

#define enum_scoped_forward(name) \
	enum_scoped(name)

#define enum_scoped_forward_end(name) \
	} using name = _ns_##name::name

#define flags_scoped(name) enum_scoped(name)

#define enum_scoped_end(name, size) \
	assert_sizeof(name, size); \
	} using name = _ns_##name::name

#define flags_scoped_end(name, size) \
	flags_enum(name); \
	enum_scoped_end(name, size)

#define enum_end(name, size) \
	assert_sizeof(name, size)

#define flags_end(name, size) \
	flags_enum(name); \
	assert_sizeof(name, size)

#pragma endregion

#pragma region Basic enum types

enum BoolTri : bool32
{
	BOOL3_FALSE = 0,
	BOOL3_TRUE  = 1,
	BOOL3_ERROR = 2, // would `BOOL3_ERR` be better?
};
assert_sizeof_at(BoolTri, 0x4, 347);

#pragma endregion
