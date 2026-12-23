/* ROM 0x016B34: fighter state dispatcher: clear A2+0x1A and bit 2 of A2+1, then dispatch A2+0x58 via PC-relative jump table 0x016B4C. */
#include "kk_auto.h"

int Kk_016B34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t st, disp;
    uint32_t target;

    if (r->pc != 0x016B3Eu) {                                      /* the moves come back to 0x016B3E for the next state */
        wr16(m, a2 + 0x1Au, 0u);                                       /* 0x016B34 clr.w $1a(a2) */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x016B38 bclr.b #$2, $1(a2) */
    }
    st = rd16(m, a2 + 0x58u);                                      /* 0x016B3E move.w $58(a2), d0 */
    disp = rd16(m, 0x00016B4Cu + (uint32_t)(int32_t)(int16_t)(st * 2u)); /* 0x016B42..0x016B44 add.w d0, d0 ; move.w $16b4c(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], disp);
    target = (uint32_t)(0x00016B4C + (int32_t)(int16_t)disp);      /* 0x016B48 jmp $16b4c(pc, d0.w) */

    switch (target) {
    case 0x016BDAu: r->pc = 0x016BDAu; return Kk_016BDA(m, r); /* 0x016B4C[0] */
    case 0x016BDEu: r->pc = 0x016BDEu; return Kk_016BDE(m, r); /* 0x016B4C[1] */
    case 0x016BE2u: r->pc = 0x016BE2u; return Kk_016BE2(m, r); /* 0x016B4C[2] */
    case 0x016BE6u: r->pc = 0x016BE6u; return Kk_016BE6(m, r); /* 0x016B4C[3] */
    case 0x016C56u: r->pc = 0x016C56u; return Kk_016C56(m, r); /* 0x016B4C[4] */
    case 0x016C6Cu: r->pc = 0x016C6Cu; return Kk_016C6C(m, r); /* 0x016B4C[5] */
    case 0x016CA6u: r->pc = 0x016CA6u; return Kk_016CA6(m, r); /* 0x016B4C[6] */
    case 0x016D64u: r->pc = 0x016D64u; return Kk_016D64(m, r); /* 0x016B4C[7] */
    case 0x016DB8u: r->pc = 0x016DB8u; return Kk_016DB8(m, r); /* 0x016B4C[8] */
    case 0x016E24u: r->pc = 0x016E24u; return Kk_016E24(m, r); /* 0x016B4C[9] */
    case 0x016E90u: r->pc = 0x016E90u; return Kk_016E86(m, r); /* 0x016B4C[10] */
    case 0x016EF6u: r->pc = 0x016EF6u; return Kk_016E86(m, r); /* 0x016B4C[11] */
    case 0x016F6Eu: r->pc = 0x016F6Eu; return Kk_016F6E(m, r); /* 0x016B4C[12] */
    case 0x016FA0u: r->pc = 0x016FA0u; return Kk_016F6E(m, r); /* 0x016B4C[13] */
    case 0x016FD2u: r->pc = 0x016FD2u; return Kk_016F6E(m, r); /* 0x016B4C[14] */
    case 0x017004u: r->pc = 0x017004u; return Kk_016F6E(m, r); /* 0x016B4C[15] */
    case 0x017048u: r->pc = 0x017048u; return Kk_016F6E(m, r); /* 0x016B4C[16] */
    case 0x01708Cu: r->pc = 0x01708Cu; return Kk_01708C(m, r); /* 0x016B4C[17] */
    case 0x0170BEu: r->pc = 0x0170BEu; return Kk_0170BE(m, r); /* 0x016B4C[18] */
    case 0x0170F0u: r->pc = 0x0170F0u; return Kk_0170F0(m, r); /* 0x016B4C[19] */
    case 0x017122u: r->pc = 0x017122u; return Kk_017122(m, r); /* 0x016B4C[20] */
    case 0x017166u: r->pc = 0x017166u; return Kk_017166(m, r); /* 0x016B4C[21] */
    case 0x0171AAu: r->pc = 0x0171AAu; return Kk_0171AA(m, r); /* 0x016B4C[22] */
    case 0x0171F4u: r->pc = 0x0171F4u; return Kk_0171F4(m, r); /* 0x016B4C[23] */
    case 0x017256u: r->pc = 0x017256u; return Kk_017256(m, r); /* 0x016B4C[24] */
    case 0x0172B8u: r->pc = 0x0172B8u; return Kk_0172B8(m, r); /* 0x016B4C[25] */
    case 0x017314u: r->pc = 0x017314u; return Kk_017314(m, r); /* 0x016B4C[26] */
    case 0x017384u: r->pc = 0x017384u; return Kk_017384(m, r); /* 0x016B4C[27] */
    case 0x0173B6u: r->pc = 0x0173B6u; return Kk_0173B6(m, r); /* 0x016B4C[28] */
    case 0x0173E8u: r->pc = 0x0173E8u; return Kk_0173B6(m, r); /* 0x016B4C[29] */
    case 0x01741Au: r->pc = 0x01741Au; return Kk_0173B6(m, r); /* 0x016B4C[30] */
    case 0x01745Eu: r->pc = 0x01745Eu; return Kk_01745E(m, r); /* 0x016B4C[31] */
    case 0x0175D0u: r->pc = 0x0175D0u; return Kk_0175D0(m, r); /* 0x016B4C[32] */
    case 0x017602u: r->pc = 0x017602u; return Kk_0175D0(m, r); /* 0x016B4C[33] */
    case 0x017676u: r->pc = 0x017676u; return Kk_0175D0(m, r); /* 0x016B4C[34] */
    case 0x0176EAu: r->pc = 0x0176EAu; return Kk_0175D0(m, r); /* 0x016B4C[35] */
    case 0x01772Eu: r->pc = 0x01772Eu; return Kk_0175D0(m, r); /* 0x016B4C[36] */
    case 0x0177B4u: r->pc = 0x0177B4u; return Kk_0177AC(m, r); /* 0x016B4C[37] */
    case 0x0177CCu: r->pc = 0x0177CCu; return Kk_0177AC(m, r); /* 0x016B4C[38] */
    case 0x0177E0u: r->pc = 0x0177E0u; return Kk_0177AC(m, r); /* 0x016B4C[39] */
    case 0x0177F4u: r->pc = 0x0177F4u; return Kk_0177AC(m, r); /* 0x016B4C[40] */
    case 0x0177ACu: r->pc = 0x0177ACu; return Kk_0177AC(m, r); /* 0x016B4C[41] */
    case 0x0177B0u: r->pc = 0x0177B0u; return Kk_0177AC(m, r); /* 0x016B4C[42] */
    case 0x017864u: r->pc = 0x017864u; return Kk_017864(m, r); /* 0x016B4C[43] */
    case 0x017868u: r->pc = 0x017868u; return Kk_017868(m, r); /* 0x016B4C[44] */
    case 0x017816u: r->pc = 0x017816u; return Kk_017816(m, r); /* 0x016B4C[45] */
    case 0x017A66u: r->pc = 0x017A66u; return Kk_017A66(m, r); /* 0x016B4C[46] */
    case 0x017A70u: r->pc = 0x017A70u; return Kk_017A66(m, r); /* 0x016B4C[47] */
    case 0x017A7Au: r->pc = 0x017A7Au; return Kk_017A66(m, r); /* 0x016B4C[48] */
    case 0x017A84u: r->pc = 0x017A84u; return Kk_017A66(m, r); /* 0x016B4C[49] */
    case 0x017A8Eu: r->pc = 0x017A8Eu; return Kk_017A66(m, r); /* 0x016B4C[50] */
    case 0x017BC8u: r->pc = 0x017BC8u; return Kk_017BC8(m, r); /* 0x016B4C[51] */
    case 0x017BDCu: r->pc = 0x017BDCu; return Kk_017BC8(m, r); /* 0x016B4C[52] */
    case 0x017BF0u: r->pc = 0x017BF0u; return Kk_017BC8(m, r); /* 0x016B4C[53] */
    case 0x017C04u: r->pc = 0x017C04u; return Kk_017BC8(m, r); /* 0x016B4C[54] */
    case 0x017C18u: r->pc = 0x017C18u; return Kk_017BC8(m, r); /* 0x016B4C[55] */
    case 0x017D1Cu: r->pc = 0x017D1Cu; return Kk_017D1C(m, r); /* 0x016B4C[56] */
    case 0x017D36u: r->pc = 0x017D36u; return Kk_017D1C(m, r); /* 0x016B4C[57] */
    case 0x017D50u: r->pc = 0x017D50u; return Kk_017D1C(m, r); /* 0x016B4C[58] */
    case 0x017D6Au: r->pc = 0x017D6Au; return Kk_017D1C(m, r); /* 0x016B4C[59] */
    case 0x017D84u: r->pc = 0x017D84u; return Kk_017D1C(m, r); /* 0x016B4C[60] */
    case 0x017EB8u: r->pc = 0x017EB8u; return Kk_017EB8(m, r); /* 0x016B4C[61] */
    case 0x017EBEu: r->pc = 0x017EBEu; return Kk_017EBE(m, r); /* 0x016B4C[62] */
    case 0x017EC4u: r->pc = 0x017EC4u; return Kk_017EBE(m, r); /* 0x016B4C[63] */
    case 0x017ECAu: r->pc = 0x017ECAu; return Kk_017EBE(m, r); /* 0x016B4C[64] */
    case 0x017ED0u: r->pc = 0x017ED0u; return Kk_017EBE(m, r); /* 0x016B4C[65] */
    case 0x016CE6u: r->pc = 0x016CE6u; return Kk_016CE0(m, r); /* 0x016B4C[66] */
    case 0x01820Au: r->pc = 0x01820Au; return Kk_01820A(m, r); /* 0x016B4C[67] */
    case 0x016BD6u: r->pc = 0x016BD6u; return Kk_016BD6(m, r); /* 0x016B4C[68] */
    default: return -1;                                            /* $58(a2) above 68: past the end of the table */
    }
}
