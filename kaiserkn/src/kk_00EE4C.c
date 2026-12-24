/* ROM 0x00EE4C: clear fighter A2's timer A2+0x1A and flag bit 2 of A2+1, then dispatch via the 60-entry jump table at 0x00EE64 indexed by A2+0x58. */
#include "kk_auto.h"

int Kk_00EE4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;
    uint32_t target;

    if (r->pc == 0x00EE56u) goto L_00EE56;                         /* the states come back here (bra/bpl) */

    wr16(m, a2 + 0x1Au, 0u);                                       /* 0x00EE4C clr.w $1a(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x00EE50 bclr.b #$2,$1(a2) */
L_00EE56:
    d0w = rd16(m, a2 + 0x58u);                                     /* 0x00EE56 move.w $58(a2),d0 */
    d0w = (uint16_t)(d0w + d0w);                                   /* 0x00EE5A add.w d0,d0 */
    d0w = rd16(m, 0x0000EE64u + (uint32_t)(int32_t)(int16_t)d0w);  /* 0x00EE5C move.w $ee64(pc,d0.w),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    target = 0x0000EE64u + (uint32_t)(int32_t)(int16_t)d0w;        /* 0x00EE60 jmp $ee64(pc,d0.w) */

    r->pc = target;                                                /* several states share a file and enter it by r->pc */
    switch (target) {
    case 0x0000EEE0u: return Kk_00EEE0(m, r);                      /* 0x00EE64[0] */
    case 0x0000EEE4u: return Kk_00EEE4(m, r);                      /* 0x00EE64[1] */
    case 0x0000EEE8u: return Kk_00EEE8(m, r);                      /* 0x00EE64[2] */
    case 0x0000EEECu: return Kk_00EEEC(m, r);                      /* 0x00EE64[3] */
    case 0x0000EF5Au: return Kk_00EF5A(m, r);                      /* 0x00EE64[4] */
    case 0x0000EF6Au: return Kk_00EF6A(m, r);                      /* 0x00EE64[5] */
    case 0x0000EF7Au: return Kk_00EF7A(m, r);                      /* 0x00EE64[6] */
    case 0x0000EF8Au: return Kk_00EF8A(m, r);                      /* 0x00EE64[7] */
    case 0x0000EFC6u: return Kk_00EFC6(m, r);                      /* 0x00EE64[8] */
    case 0x0000F04Au: return Kk_00F04A(m, r);                      /* 0x00EE64[9] */
    case 0x0000F0CEu: return Kk_00F0CE(m, r);                      /* 0x00EE64[10] */
    case 0x0000F134u: return Kk_00F134(m, r);                      /* 0x00EE64[11] */
    case 0x0000F1B2u: return Kk_00F1B2(m, r);                      /* 0x00EE64[12] */
    case 0x0000F1E4u: return Kk_00F1E4(m, r);                      /* 0x00EE64[13] */
    case 0x0000F216u: return Kk_00F216(m, r);                      /* 0x00EE64[14] */
    case 0x0000F278u: return Kk_00F278(m, r);                      /* 0x00EE64[15] */
    case 0x0000F2BCu: return Kk_00F2BC(m, r);                      /* 0x00EE64[16] */
    case 0x0000F300u: return Kk_00F300(m, r);                      /* 0x00EE64[17] */
    case 0x0000F332u: return Kk_00F300(m, r);                      /* 0x00EE64[18] */
    case 0x0000F364u: return Kk_00F300(m, r);                      /* 0x00EE64[19] */
    case 0x0000F396u: return Kk_00F300(m, r);                      /* 0x00EE64[20] */
    case 0x0000F3F8u: return Kk_00F300(m, r);                      /* 0x00EE64[21] */
    case 0x0000F45Au: return Kk_00F300(m, r);                      /* 0x00EE64[22] */
    case 0x0000F476u: return Kk_00F476(m, r);                      /* 0x00EE64[23] */
    case 0x0000F492u: return Kk_00F492(m, r);                      /* 0x00EE64[24] */
    case 0x0000F4C6u: return Kk_00F4C6(m, r);                      /* 0x00EE64[25] */
    case 0x0000F50Cu: return Kk_00F50C(m, r);                      /* 0x00EE64[26] */
    case 0x0000F53Au: return Kk_00F53A(m, r);                      /* 0x00EE64[27] */
    case 0x0000F556u: return Kk_00F556(m, r);                      /* 0x00EE64[28] */
    case 0x0000F572u: return Kk_00F572(m, r);                      /* 0x00EE64[29] */
    case 0x0000F58Eu: return Kk_00F572(m, r);                      /* 0x00EE64[30] */
    case 0x0000F5BAu: return Kk_00F572(m, r);                      /* 0x00EE64[31] */
    case 0x0000F656u: return Kk_00F656(m, r);                      /* 0x00EE64[32] */
    case 0x0000F688u: return Kk_00F688(m, r);                      /* 0x00EE64[33] */
    case 0x0000F6BAu: return Kk_00F6BA(m, r);                      /* 0x00EE64[34] */
    case 0x0000F6ECu: return Kk_00F6BA(m, r);                      /* 0x00EE64[35] */
    case 0x0000F730u: return Kk_00F6BA(m, r);                      /* 0x00EE64[36] */
    case 0x0000F8E8u: return Kk_00F8E8(m, r);                      /* 0x00EE64[37] */
    case 0x0000F900u: return Kk_00F900(m, r);                      /* 0x00EE64[38] */
    case 0x0000F918u: return Kk_00F918(m, r);                      /* 0x00EE64[39] */
    case 0x0000F92Cu: return Kk_00F918(m, r);                      /* 0x00EE64[40] */
    case 0x0000F8E0u: return Kk_00F846(m, r);                      /* 0x00EE64[41] */
    case 0x0000F8E4u: return Kk_00F846(m, r);                      /* 0x00EE64[42] */
    case 0x0000F9ACu: return Kk_00F9AC(m, r);                      /* 0x00EE64[43] */
    case 0x0000F9B0u: return Kk_00F9B0(m, r);                      /* 0x00EE64[44] */
    case 0x0000F94Cu: return Kk_00F94C(m, r);                      /* 0x00EE64[45] */
    case 0x0000FA3Au: return Kk_00FA3A(m, r);                      /* 0x00EE64[46] */
    case 0x0000FA44u: return Kk_00FA44(m, r);                      /* 0x00EE64[47] */
    case 0x0000FA4Eu: return Kk_00FA4E(m, r);                      /* 0x00EE64[48] */
    case 0x0000FA58u: return Kk_00FA4E(m, r);                      /* 0x00EE64[49] */
    case 0x0000FA62u: return Kk_00FA4E(m, r);                      /* 0x00EE64[50] */
    case 0x0000FB36u: return Kk_00FB36(m, r);                      /* 0x00EE64[51] */
    case 0x0000FB3Eu: return Kk_00FB3E(m, r);                      /* 0x00EE64[52] */
    case 0x0000FB46u: return Kk_00FB46(m, r);                      /* 0x00EE64[53] */
    case 0x0000FB4Eu: return Kk_00FB4E(m, r);                      /* 0x00EE64[54] */
    case 0x0000FB56u: return Kk_00FB56(m, r);                      /* 0x00EE64[55] */
    case 0x0000FC1Au: return Kk_00FC1A(m, r);                      /* 0x00EE64[56] */
    case 0x0000FC22u: return Kk_00FC1A(m, r);                      /* 0x00EE64[57] */
    case 0x000100E4u: return Kk_00FE84(m, r);                      /* 0x00EE64[58] */
    case 0x0000EEDCu: return Kk_00EEDC(m, r);                      /* 0x00EE64[59] */
    default: return -1;                                            /* the table ends at 0x00EEDC, where the code of state 59 starts */
    }
}
