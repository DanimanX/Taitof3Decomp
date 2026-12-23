/* ROM 0x064188: yield 1 frame, allocate palette fade task 0x000A2980 via Kk_0028AA, wait while A5-0x48E != 0 (0x0028A2), clear bit 5 of A5+0x67C2, and exit via 0x000CFE (0x000A92). */
#include "kk_auto.h"

int Kk_064188(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0641B4u: goto L_0641B4;
    case 0x00064188u:
        push_word(m, r, 0x0001u);                                  /* 0x064188 move.w #$1, -(a7) */
        push_long(m, r, 0x00064190u);                              /* 0x06418C jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;

    case 0x00064190u:
        r->a[7] += 2u;                                             /* 0x064190 addq.l #$2, a7 */
        r->d[0] = 0x84C0001Fu;                                     /* 0x064192 move.l #$84c0001f, d0 */
        r->d[1] = 0x10050030u;                                     /* 0x064198 move.l #$10050030, d1 */
        r->a[0] = 0x000A2000u + 0x00000980u;                       /* 0x06419E..0x0641A4 lea.l $a2000.l, a0 ; adda.w #$980, a0 */
        push_long(m, r, 0x000641AEu);                              /* 0x0641A8 jsr $28aa.l */
        if (Kk_0028AA(m, r) < 0)
            return -1;
        push_long(m, r, 0x000641B4u);                              /* 0x0641AE jsr $28a2.l */
        goto L_0028A2;

    case 0x000028A0u:
        r->a[7] += 2u;                                             /* 0x0028A0 addq.l #$2, a7 */
        goto L_0028A2;

    default:
        return -1;
    }

L_0028A2:
    /* ROM 0x0028A2: wait until A5-0x48E becomes 0, yielding 1 frame each tick */
    if (rd16(m, a5 - 0x048Eu) != 0u) {                             /* 0x0028A2..0x0028A6 tst.w -$48e(a5) ; bne.b $2898 */
        push_word(m, r, 0x0001u);                                  /* 0x002898 move.w #$1, -(a7) */
        push_long(m, r, 0x000028A0u);                              /* 0x00289C jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;
    }
    {
        const uint32_t ra = rd32(m, r->a[7]);                         /* 0x0028A8 rts */
        r->a[7] += 4u;
        if (ra != 0x000641B4u) { r->pc = ra; return 0; }                 /* called from another place */
    }

L_0641B4:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u)); /* 0x0641B4 bclr.b #$5, $67c2(a5) */
    push_long(m, r, 0x000641BEu);                                  /* 0x0641BA jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                           /* 0x000D08 bra.w $a92 */
    return 0;
}
