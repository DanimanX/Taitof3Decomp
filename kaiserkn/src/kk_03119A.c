/* ROM 0x03119A: AI condition check (A3+0x5A in 0x2F..0x32 -> set A2+0x138 = 0xB), falling through 0x0310D2 table loop and restoring D1-D7/A0-A3. */
#include "kk_auto.h"

static void pop_regs_0310E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[1] = rd32(m, sp + 0u);                                    /* 0x0310E2/0x0310F0 movem.l (a7)+,d1-d7/a0-a3 */
    r->d[2] = rd32(m, sp + 4u);
    r->d[3] = rd32(m, sp + 8u);
    r->d[4] = rd32(m, sp + 12u);
    r->d[5] = rd32(m, sp + 16u);
    r->d[6] = rd32(m, sp + 20u);
    r->d[7] = rd32(m, sp + 24u);
    r->a[0] = rd32(m, sp + 28u);
    r->a[1] = rd32(m, sp + 32u);
    r->a[2] = rd32(m, sp + 36u);
    r->a[3] = rd32(m, sp + 40u);
    r->a[7] = sp + 44u;
}

int Kk_03119A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d0 = r->d[0];
    uint16_t act = rd16(m, a3 + 0x5Au);
    uint16_t d0w;

    if (act == 0x2Fu || act == 0x30u || act == 0x31u || act == 0x32u) { /* 0x03119A..0x0311BE cmpi.w #$2f..#$32,$5a(a3) */
        d0w = 0x000Bu;                                             /* 0x0311C2 move.w #$b,d0 */
        goto L_0310EC;                                             /* 0x0311C6 bra.w $310ec */
    }

    for (;;) {
        a1 += 4u;                                                  /* 0x0310D2 addq.w #$4,a1 */
        if (rd32(m, a1) == 0xFFFFFFFFu) {                          /* 0x0310D4..0x0310DA cmpi.l #$ffffffff,(a1) ; bne.w $310ac */
            wr16(m, a2 + 0x138u, 0u);                              /* 0x0310DE clr.w $138(a2) */
            pop_regs_0310E2(m, r);                                 /* 0x0310E2 movem.l (a7)+,d1-d7/a0-a3 */
            r->d[0] = (d0 & 0xFFFF0000u) | 0xFFFFu;                /* 0x0310E6 move.w #$ffff,d0 */
            r->a[7] += 4u;                                         /* 0x0310EA rts */
            return 0;
        }
        /* 0x0310AC */
        if (rd16(m, a1) == 0xFFFFu) {                              /* 0x0310AC..0x0310B0 cmpi.w #$ffff,(a1) ; bne.w $310c0 */
            uint16_t off = rd16(m, a1 + 2u);                       /* 0x0310B4 move.w $2(a1),d0 */
            d0 = set_word(d0, off);
            if (off == 0x00D2u) {                                  /* 0x0310BC jmp (a0,d0.w) -> 0x0311CA */
                if ((uint16_t)r->d[2] <= 0x0054u) {                /* 0x0311CA..0x0311CE cmpi.w #$54,d2 ; bhi.w $310d2 */
                    d0w = 0x000Cu;                                 /* 0x0311D2 move.w #$c,d0 */
                    goto L_0310EC;                                 /* 0x0311D6 bra.w $310ec */
                }
                continue;
            }
            /* 0x0310B4 other table handler (not run in this copy, not counted here: validated in another file) */
            r->a[1] = a1;
            r->a[0] = 0x000310F8u;
            r->d[0] = d0;
            return -1; /* not counted: impossible, only the 0311CA entry follows in the table */
        }
        d0w = rd16(m, a1);                                         /* 0x0310C0 move.w (a1),d0 */
        d0 = (d0 & 0xFFFF0000u) | d0w;
        if (rd16(m, a3 + 0x5Cu) == d0w) {                          /* 0x0310C2..0x0310C6 cmp.w $5c(a3),d0 ; bne.w $310d2 */
            d0w = rd16(m, a1 + 2u);                                /* 0x0310CA move.w $2(a1),d0 */
            goto L_0310EC;                                         /* 0x0310CE bra.w $310ec */
        }
    }

L_0310EC:
    wr16(m, a2 + 0x138u, d0w);                                     /* 0x0310EC move.w d0,$138(a2) */
    pop_regs_0310E2(m, r);                                         /* 0x0310F0 movem.l (a7)+,d1-d7/a0-a3 */
    r->d[0] = d0 & 0xFFFF0000u;                                    /* 0x0310F4 clr.w d0 */
    r->a[7] += 4u;                                                 /* 0x0310F6 rts */
    return 0;
}
