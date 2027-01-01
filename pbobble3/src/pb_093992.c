/* ROM 0x093992: countdown timer then spawn 3 animated sprite objects via Pb_08A49C and advance state to 93A30. */
#include "pb_auto.h"

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke Pb_093E16. */
static int sub_08A49C_093E16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

    wr32(m, a5 + 0x2410u, fn);                      /* 0x08A49C move.l $4(a7), $2410(a5) */
    push_word(m, r, rd16(m, a5 + 0x2414u));         /* 0x08A4A2 move.w $2414(a5), -(a7) */

    r->a[7] -= 8u;                                  /* 0x08A4A6 movem.l a4/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;                         /* 0x08A4AA lea.l $a10(a5), a6 */
    r->a[4] = a5 + 0x0C10u;                         /* 0x08A4AE lea.l $c10(a5), a4 */
    wr16(m, a5 + 0x2414u, 0u);                      /* 0x08A4B2 clr.w $2414(a5) */

    for (;;) {
        if (rd32(m, r->a[6]) == 0u) {               /* 0x08A4B6..0x08A4B8 tst.l (a6) ; bne.b $8a4c6 */
            uint32_t target = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], target);               /* 0x08A4BA move.l $2410(a5), (a6) */
            push_long(m, r, 0x0008A4C4u);           /* 0x08A4BE jsr ([$2410, a5]) */
            if (target == 0x00093E16u) {
                if (Pb_093E16(m, r) < 0) return -1;
            } else {
                return -1;
            }
            break;                                  /* 0x08A4C4 bra.b $8a4d8 */
        }
        r->a[6] += 4u;                              /* 0x08A4C6 addq.w #$4, a6 */
        r->a[4] += 0x30u;                           /* 0x08A4C8 lea.l $30(a4), a4 */
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u); /* 0x08A4CC addq.w #$1, $2414(a5) */
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x80) {                /* 0x08A4D0..0x08A4D6 cmpi.w #$80, $2414(a5) ; blt.b $8a4b6 */
            break;
        }
    }

    r->a[4] = rd32(m, r->a[7] + 0u);                /* 0x08A4D8 movem.l (a7)+, a4/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));        /* 0x08A4DC move.w (a7)+, $2414(a5) */
    r->a[7] += 2u;
    r->a[7] += 4u;                                  /* 0x08A4E0 rts */
    return 0;
}

int Pb_093992(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t timer = (int16_t)(rd16(m, a4 + 0x2Au) - 1u); /* 0x093992 subq.w #$1, $2a(a4) */
    int rc;

    wr16(m, a4 + 0x2Au, (uint16_t)timer);
    if (timer >= 0) {                               /* 0x093996 bpl.b $9398a */
        wr32(m, r->a[6], 0x00093992u);              /* tail $9398a: move.l #$93992, (a6) */
        r->a[7] += 4u;                              /* tail $93990: rts */
        return 0;
    }

    r->a[0] = 0x000941E8u;                          /* 0x093998 lea.l $941e8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x09399C move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x0939A0 move.w #$b0, d1 */
    r->d[2] = 0xFFFF0000u;                          /* 0x0939A4 move.l #$ffff0000, d2 */
    r->d[3] = 0u;                                   /* 0x0939AA moveq #$0, d3 */
    r->d[4] = 1u;                                   /* 0x0939AC moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B1u);           /* 0x0939AE move.w #$1b1, d5 */
    r->d[6] = 1u;                                   /* 0x0939B2 moveq #$1, d6 */
    r->d[7] = set_word(r->d[7], 0x0000u);           /* 0x0939B4 move.w #$0, d7 */
    push_long(m, r, 0x00093E16u);                   /* 0x0939B8 move.l #$93e16, -(a7) */
    push_long(m, r, 0x000939C4u);                   /* 0x0939BE jsr $8a49c.l */
    if ((rc = sub_08A49C_093E16(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0939C4 addq.w #$4, a7 */

    r->a[0] = 0x000941E8u;                          /* 0x0939C6 lea.l $941e8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x0939CA move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x0939CE move.w #$b0, d1 */
    r->d[2] = 0xFFFE4000u;                          /* 0x0939D2 move.l #$fffe4000, d2 */
    r->d[3] = 0u;                                   /* 0x0939D8 moveq #$0, d3 */
    r->d[4] = 1u;                                   /* 0x0939DA moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B0u);           /* 0x0939DC move.w #$1b0, d5 */
    r->d[6] = 1u;                                   /* 0x0939E0 moveq #$1, d6 */
    r->d[7] = set_word(r->d[7], 0x0078u);           /* 0x0939E2 move.w #$78, d7 */
    push_long(m, r, 0x00093E16u);                   /* 0x0939E6 move.l #$93e16, -(a7) */
    push_long(m, r, 0x000939F2u);                   /* 0x0939EC jsr $8a49c.l */
    if ((rc = sub_08A49C_093E16(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0939F2 addq.w #$4, a7 */

    r->a[0] = 0x000941E8u;                          /* 0x0939F4 lea.l $941e8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x0939F8 move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x0939FC move.w #$b0, d1 */
    r->d[2] = 0xFFFE0000u;                          /* 0x093A00 move.l #$fffe0000, d2 */
    r->d[3] = 0u;                                   /* 0x093A06 moveq #$0, d3 */
    r->d[4] = 1u;                                   /* 0x093A08 moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B7u);           /* 0x093A0A move.w #$1b7, d5 */
    r->d[6] = 1u;                                   /* 0x093A0E moveq #$1, d6 */
    r->d[7] = set_word(r->d[7], 0x00B4u);           /* 0x093A10 move.w #$b4, d7 */
    push_long(m, r, 0x00093E16u);                   /* 0x093A14 move.l #$93e16, -(a7) */
    push_long(m, r, 0x00093A20u);                   /* 0x093A1A jsr $8a49c.l */
    if ((rc = sub_08A49C_093E16(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x093A20 addq.w #$4, a7 */

    wr16(m, a4 + 0x2Au, 0x021Bu);                   /* 0x093A22 move.w #$21b, $2a(a4) */
    wr32(m, r->a[6], 0x00093A30u);                  /* 0x093A28 move.l #$93a30, (a6) */
    r->a[7] += 4u;                                  /* 0x093A2E rts */
    return 0;
}
