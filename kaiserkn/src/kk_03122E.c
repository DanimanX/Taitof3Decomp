/* ROM 0x03122E: AI condition check (A3+0x56 == 0xA && A3+0x5C == 0xC -> set A2+0x138 = 0x10), falling through 0x0310D2 table loop and restoring D1-D7/A0-A3. */
#include "kk_auto.h"

static void pop_regs_0310E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[1] = rd32(m, sp + 0u);                   /* 0x0310E2/0x0310F0 movem.l (a7)+, d1-d7/a0-a3 */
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

int Kk_03122E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d0 = r->d[0];
    uint16_t d0w;

    if (rd16(m, a3 + 0x56u) == 0x000Au &&          /* 0x03122E..0x031234 cmpi.w #$a, $56(a3) ; bne.w $310d2 */
        rd16(m, a3 + 0x5Cu) == 0x000Cu) {          /* 0x031238..0x03123E cmpi.w #$c, $5c(a3) ; bne.w $310d2 */
        d0w = 0x0010u;                             /* 0x031242 move.w #$10, d0 */
        goto L_0310EC;                             /* 0x031246 bra.w $310ec */
    }

    for (;;) {
        a1 += 4u;                                  /* 0x0310D2 addq.w #$4, a1 */
        if (rd32(m, a1) == 0xFFFFFFFFu) {          /* 0x0310D4..0x0310DA cmpi.l #$ffffffff, (a1) ; bne.w $310ac */
            wr16(m, a2 + 0x138u, 0u);              /* 0x0310DE clr.w $138(a2) */
            pop_regs_0310E2(m, r);                 /* 0x0310E2 movem.l (a7)+, d1-d7/a0-a3 */
            r->d[0] = (d0 & 0xFFFF0000u) | 0xFFFFu; /* 0x0310E6 move.w #$ffff, d0 */
            r->a[7] += 4u;                         /* 0x0310EA rts */
            return 0;
        }
        /* 0x0310AC */
        if (rd16(m, a1) == 0xFFFFu) {              /* 0x0310AC..0x0310B0 cmpi.w #$ffff, (a1) ; bne.w $310c0 */
            r->a[1] = a1;
            d0 = set_word(d0, rd16(m, a1 + 2u));                   /* 0x0310B4 move.w $2(a1), d0 */
            r->d[0] = d0;
            r->a[0] = 0x0310F8u;                                   /* 0x0310B8 lea.l $310f8(pc), a0 */
            r->pc = 0x0310F8u + (uint32_t)(int32_t)(int16_t)d0;    /* 0x0310BC jmp (a0, d0.w) */
            switch (r->pc) {
            case 0x031166u: return 0;                              /* next test of the list, in 0x03107A */
            case 0x031180u: return Kk_031180(m, r);
            case 0x03119Au: return Kk_03119A(m, r);
            case 0x0311CAu: return Kk_0311CA(m, r);
            case 0x0311DAu: return Kk_0311DA(m, r);
            case 0x0311F6u: return Kk_0311F6(m, r);
            case 0x03122Eu: return Kk_03122E(m, r);
            default: return -1;                                    /* not in the list 0x0310F8 after this entry */
            }
        }
        d0w = rd16(m, a1);                         /* 0x0310C0 move.w (a1), d0 */
        d0 = (d0 & 0xFFFF0000u) | d0w;
        if (rd16(m, a3 + 0x5Cu) == d0w) {          /* 0x0310C2..0x0310C6 cmp.w $5c(a3), d0 ; bne.w $310d2 */
            d0w = rd16(m, a1 + 2u);                /* 0x0310CA move.w $2(a1), d0 */
            goto L_0310EC;                         /* 0x0310CE bra.w $310ec */
        }
    }

L_0310EC:
    wr16(m, a2 + 0x138u, d0w);                     /* 0x0310EC move.w d0, $138(a2) */
    pop_regs_0310E2(m, r);                         /* 0x0310F0 movem.l (a7)+, d1-d7/a0-a3 */
    r->d[0] = d0 & 0xFFFF0000u;                    /* 0x0310F4 clr.w d0 */
    r->a[7] += 4u;                                 /* 0x0310F6 rts */
    return 0;
}
