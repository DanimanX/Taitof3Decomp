/* ROM 0x039FE6: roll randomized threshold from secondary RNG (0x001FFA), apply 0x1E bonus when A3+0xEC == 0xC8, add A2+0x60, and return negative result or 0. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance secondary RNG word at A5-0x1E40 and return it in D0.w. */
static int sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2,d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x00200C rts */
    return 0;
}

int Kk_039FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d0;
    uint16_t d0w;

    push_long(m, r, 0x00039FEAu);                                  /* 0x039FE6 jsr $1ffa.w */
    sKk_001FFA(m, r);

    d0 = (uint32_t)(uint16_t)r->d[0] * 0x00B4u;                    /* 0x039FEA mulu.w #$b4,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x039FEE swap d0 */
    d0w = (uint16_t)~(uint16_t)d0;                                 /* 0x039FF0 not.w d0 */

    if (rd16(m, a3 + 0xECu) == 0x00C8u) {                          /* 0x039FF2..0x039FF8 cmpi.w #$c8,$ec(a3) ; bne.b $39ffe */
        d0w = (uint16_t)(d0w - 0x001Eu);                           /* 0x039FFA subi.w #$1e,d0 */
    }

    d0w = (uint16_t)(d0w + rd16(m, a2 + 0x60u));                   /* 0x039FFE add.w $60(a2),d0 */
    if ((int16_t)d0w < 0) {                                        /* 0x03A002 bmi.b $3a006 */
        r->d[0] = set_word(d0, d0w);
        r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                  /* its flags: a beq / bmi after the rts reads them */
    } else {
        r->d[0] = 0u;                                              /* 0x03A004 moveq #0,d0 */
        r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                  /* its flags: a beq / bmi after the rts reads them */
    }

    r->a[7] += 4u;                                                 /* 0x03A006 rts */
    return 0;
}
