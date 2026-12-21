/* ROM 0x032F40: choose action 0x0C or 0x10 by distance. At long range,
 * wait up to 41 frames while the opponent's word at +0x62 is at most 7. */
#include "kk_auto.h"

/* ROM 0x02A8A2: yield one frame before updating the fighter flags. */
static int wait_032F40(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                            /* 0x02A8A2 move.w #1,-(a7) */
    push_long(m, r, 0x02A8AAu);                     /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_032F40(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032F40u: goto L_032F40;
    case 0x032F72u: goto L_032F72;
    case 0x032F84u: goto L_032F84;
    case 0x032FD4u: goto L_032F84;                  /* 0x032FD4 bra.w $32f1c (shared tail) */
    default: return -1;
    }

L_032F40:
    if ((uint16_t)r->d[2] <= 0x60u)                 /* 0x032F40 cmpi.w #$60,d2 */
        goto L_032F7A;                              /* 0x032F44 bls.w $32f7a */
    if ((uint16_t)r->d[2] <= 0x80u)                 /* 0x032F48 cmpi.w #$80,d2 */
        goto L_032FCA;                              /* 0x032F4C bls.w $32fca */
    r->d[0] = set_word(r->d[0], 0x28u);             /* 0x032F50 move.w #$28,d0 */
L_032F54:
    if (rd16(m, r->a[3] + 0x62u) > 7u)             /* 0x032F54 cmpi.w #7,$62(a3) */
        goto L_032F7A;                              /* 0x032F5A bhi.w $32f7a */
    push_long(m, r, r->d[0]);                       /* 0x032F5E movem.l d0,-(a7) */
    push_long(m, r, 0x032F68u);                     /* 0x032F62 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0)
        return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                   /* 0x032F68 clr.w $58(a2) */
    push_long(m, r, 0x032F72u);                     /* 0x032F6C jsr $2a8a2.l */
    return wait_032F40(m, r);

L_032F72:
    r->d[0] = rd32(m, r->a[7]);                     /* 0x032F72 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], r->d[0] - 1u);      /* 0x032F76 dbra d0,$32f54 */
    if ((uint16_t)r->d[0] != 0xFFFFu)
        goto L_032F54;
L_032F7A:
    r->d[0] = set_word(r->d[0], 0x0Cu);             /* 0x032F7A move.w #$c,d0 */
    push_long(m, r, 0x032F84u);                     /* 0x032F7E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);

L_032F84:
    r->pc = 0x032F1Cu;                              /* 0x032F84 bra.w $32f1c */
    return Kk_032F1C(m, r);

L_032FCA:
    r->d[0] = set_word(r->d[0], 0x10u);             /* 0x032FCA move.w #$10,d0 */
    push_long(m, r, 0x032FD4u);                     /* 0x032FCE jsr $2a96a.l */
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);
}
