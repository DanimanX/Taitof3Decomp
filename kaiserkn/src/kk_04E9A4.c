/* ROM 0x04E9A4: draw the depth-scaled sprite slot A4 with the zoom byte 0xF0 (0x04E9AA is the same with 0xFFF0): project it, drop it when it is far out of the screen, else 0x003E3C */
#include "kk_auto.h"

int Kk_04E9A4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[4] = set_word(r->d[4], 0x00F0u);                              /* 0x04E9A4 move.w #$f0, d4 */
    goto L_04E9AE;                                                     /* 0x04E9A8 bra.b $4e9ae */
    r->d[4] = set_word(r->d[4], 0xFFF0u);                              /* 0x04E9AA move.w #$fff0, d4 */
L_04E9AE:
    r->d[2] = rd32(m, a5 - 0x7EC4u);                                   /* 0x04E9AE move.l -$7ec4(a5), d2 */
    r->d[2] -= 0x01700000u;                                            /* 0x04E9B2 subi.l #$1700000, d2 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 8);                       /* 0x04E9B8 asr.l #$8, d2 */
    r->d[2] = (uint32_t)(0u - r->d[2]);                                /* 0x04E9BA neg.l d2 */
    r->d[2] -= rd32(m, r->a[4] + 0x4u);                                /* 0x04E9BC sub.l $4(a4), d2 */
    if (rd16(m, r->a[4] + 0x2u) == 0u) return -1; /* zero divide exception */ /* 0x04E9C0 divs.w $2(a4), d2 */ /* a zero divide is an endless trap of the game */
    {
        const int32_t n = (int32_t)r->d[2], q = n / (int16_t)rd16(m, r->a[4] + 0x2u);
        if (q == (int16_t)q) r->d[2] = ((uint32_t)(n % (int16_t)rd16(m, r->a[4] + 0x2u)) << 16) | (uint16_t)q;
    }
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x00A0u)); /* 0x04E9C4 addi.w #$a0, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                    /* 0x04E9C8 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 - 0x7EC4u))); /* 0x04E9CA add.w -$7ec4(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0080u)); /* 0x04E9CE addi.w #$80, d0 */
    if ((uint16_t)r->d[0] > 0x0520u) goto L_04EA30;                    /* 0x04E9D2..0x04E9D6 cmpi.w #$520, d0 ; bhi.b $4ea30 */
    r->d[3] = rd32(m, a5 - 0x7ECCu);                                   /* 0x04E9D8 move.l -$7ecc(a5), d3 */
    r->d[3] -= 0x00080000u;                                            /* 0x04E9DC subi.l #$80000, d3 */
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);                       /* 0x04E9E2 asr.l #$8, d3 */
    r->d[3] = (uint32_t)(0u - r->d[3]);                                /* 0x04E9E4 neg.l d3 */
    r->d[3] += rd32(m, r->a[4] + 0x8u);                                /* 0x04E9E6 add.l $8(a4), d3 */
    if (rd16(m, r->a[4] + 0x2u) == 0u) return -1; /* zero divide exception */ /* 0x04E9EA divs.w $2(a4), d3 */ /* a zero divide is an endless trap of the game */
    {
        const int32_t n = (int32_t)r->d[3], q = n / (int16_t)rd16(m, r->a[4] + 0x2u);
        if (q == (int16_t)q) r->d[3] = ((uint32_t)(n % (int16_t)rd16(m, r->a[4] + 0x2u)) << 16) | (uint16_t)q;
    }
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0080u)); /* 0x04E9EE addi.w #$80, d3 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                    /* 0x04E9F2 move.w d3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 - 0x7ECCu))); /* 0x04E9F4 add.w -$7ecc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0040u)); /* 0x04E9F8 addi.w #$40, d0 */
    if ((uint16_t)r->d[0] > 0x0190u) goto L_04EA30;                    /* 0x04E9FC..0x04EA00 cmpi.w #$190, d0 ; bhi.b $4ea30 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                    /* 0x04EA02 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x04EA04 addi.w #$20, d0 */
    if ((uint16_t)r->d[0] > 0x0180u) goto L_04EA34;                    /* 0x04EA08..0x04EA0C cmpi.w #$180, d0 ; bhi.b $4ea34 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                    /* 0x04EA0E move.w d3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0030u)); /* 0x04EA10 addi.w #$30, d0 */
    if ((uint16_t)r->d[0] > 0x0160u) goto L_04EA34;                    /* 0x04EA14..0x04EA18 cmpi.w #$160, d0 ; bhi.b $4ea34 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x04EA1A swap d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xCu));              /* 0x04EA1C move.w $c(a4), d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x04EA20 swap d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] - rd16(m, r->a[4] + 0x2u))); /* 0x04EA22 sub.w $2(a4), d4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xEu));              /* 0x04EA26 move.w $e(a4), d0 */
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_003E3C(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x04EA2A jmp $3e3c.l */
L_04EA30:
    wr16(m, r->a[4], 0xFFFFu);                                         /* 0x04EA30 move.w #$ffff, (a4) */
L_04EA34:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04EA34 rts  */
    return 0;
}
