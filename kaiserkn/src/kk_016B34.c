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
    default: return -1;                                            /* $58(a2) above 16: not a state of this move */
    }
}
