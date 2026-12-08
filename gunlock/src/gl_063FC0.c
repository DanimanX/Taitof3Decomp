/* ROM 0x063FC0: per-frame "shield" effect: bumps the A4+0x66 counter (0..0x2F,
 * wrapped, /6 then & 7 = the animation step) and draws twice with the 0x0C3070
 * stream -- first the 0x02B0-height box at (A4+8 & ~0xFF, A4+0xB8, A4+0xBC+0x100)
 * through 0x029BD8, then the sprite at (A4+8, A4+0xB8, A4+0xBC, A4+0xC0) with
 * D5 = A4+0xC4 through 0x02BC88. D6/D7 are saved around both calls.
 */
#include "gl_auto.h"

int Gl_063FC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x0066u) + 1u);     /* 0x063FC0 addq.w #$1,$66(a4) */
    wr16(m, a4 + 0x0066u, w);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | w;          /* 0x063FC4 move.w $66(a4),d5 */
    if ((int16_t)w > 0x2F) {                        /* 0x063FC8 cmpi.w #$30,d5 ; 0x063FCC bmi */
        wr16(m, a4 + 0x0066u, 0u);                  /* 0x063FCE clr.w $66(a4) */
        r->d[5] = 0x00000000u;                      /* 0x063FD2 moveq #$0,d5 */
    }
    if ((int16_t)(r->d[5] & 0xFFFFu) < 6) {         /* 0x063FD4 cmpi.w #$6,d5 ; 0x063FD8 bpl */
        r->d[5] = 0x00000000u;                      /* 0x063FDA moveq #$0,d5 */
    } else {
        /* 0x063FDE divs.w #$6,d5 */
        uint32_t q = (r->d[5] & 0xFFFFu) / 6u;
        uint32_t rm = (r->d[5] & 0xFFFFu) % 6u;
        if (q <= 0x7FFFu) {
            r->d[5] = (rm << 16) | q;
        }
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x0007u); /* 0x063FE2 andi.w #$7,d5 */
    }

    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x063FE6 move.l $8(a4),d0 */
    r->d[0] &= 0xFFFFFF00u;                         /* 0x063FEA clr.b d0 */
    r->d[1] = rd32(m, a4 + 0x00B8u);                /* 0x063FEC move.l $b8(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x00BCu) + 0x00000100u;  /* 0x063FF0..0x063FF4 */
    r->d[3] = 0x000000B0u;                          /* 0x063FFA move.w #$b0,d3 */
    r->a[0] = 0x000C3070u;                          /* 0x063FFE lea $c3070.l,a0 */

    r->a[7] = sp - 8u;                              /* 0x064004 movem.l d6-d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[6]);
    wr32(m, r->a[7] + 4u, r->d[7]);
    push_long(m, r, 0x0006400Eu);                   /* 0x064008 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0) {
        return -1;
    }
    r->d[6] = rd32(m, r->a[7] + 0u);                /* 0x06400E movem.l (a7)+,d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x064012 move.l $8(a4),d0 */
    r->d[0] &= 0xFFFFFF00u;                         /* 0x064016 clr.b d0 */
    r->d[1] = rd32(m, a4 + 0x00B8u);                /* 0x064018 move.l $b8(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x00BCu);                /* 0x06401C move.l $bc(a4),d2 */
    r->d[3] = rd32(m, a4 + 0x00C0u);                /* 0x064020 move.l $c0(a4),d3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x00C4u); /* 0x064024 move.w $c4(a4),d5 */
    r->a[0] = 0x000C3070u;                          /* 0x064028 lea $c3070.l,a0 */

    r->a[7] = sp - 8u;                              /* 0x06402E movem.l d6-d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[6]);
    wr32(m, r->a[7] + 4u, r->d[7]);
    push_long(m, r, 0x00064038u);                   /* 0x064032 jsr $2bc88.l */
    if (Gl_02BC88(m, r) < 0) {
        return -1;
    }
    r->d[6] = rd32(m, r->a[7] + 0u);                /* 0x064038 movem.l (a7)+,d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] = sp + 4u;                              /* 0x06403C rts */
    return 0;
}
