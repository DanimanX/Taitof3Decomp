/* ROM 0x093A30: countdown timer then spawn 3 animated sprite objects via Pb_08A49C and advance state to 93AD0. */
#include "pb_auto.h"

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke Pb_093E8C or Pb_093E16. */
static int sub_08A49C_spawn(const f3mem_t *m, f3regs_t *r)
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
            if (target == 0x00093E8Cu) {
                if (Pb_093E8C(m, r) < 0) return -1;
            } else if (target == 0x00093E16u) {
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

int Pb_093A30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t timer = (int16_t)(rd16(m, a4 + 0x2Au) - 1u); /* 0x093A30 subq.w #$1, $2a(a4) */
    int rc;

    wr16(m, a4 + 0x2Au, (uint16_t)timer);
    if (timer >= 0) {                               /* 0x093A34 bpl.b $93a28 */
        wr32(m, r->a[6], 0x00093A30u);              /* tail $93a28: move.l #$93a30, (a6) */
        r->a[7] += 4u;                              /* tail $93a2e: rts */
        return 0;
    }

    r->a[0] = 0x000943F8u;                          /* 0x093A36 lea.l $943f8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x093A3A move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x0080u);           /* 0x093A3E move.w #$80, d1 */
    r->d[2] = 0xFFFD4000u;                          /* 0x093A42 move.l #$fffd4000, d2 */
    r->d[3] = 0xFFFE0000u;                          /* 0x093A48 move.l #$fffe0000, d3 */
    r->d[4] = 0u;                                   /* 0x093A4E moveq #$0, d4 */
    r->d[5] = set_word(r->d[5], 0x01B3u);           /* 0x093A50 move.w #$1b3, d5 */
    r->d[6] = 9u;                                   /* 0x093A54 moveq #$9, d6 */
    r->d[7] = 0x78u;                                /* 0x093A56 moveq #$78, d7 */
    push_long(m, r, 0x00093E8Cu);                   /* 0x093A58 move.l #$93e8c, -(a7) */
    push_long(m, r, 0x00093A64u);                   /* 0x093A5E jsr $8a49c.l */
    if ((rc = sub_08A49C_spawn(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x093A64 addq.w #$4, a7 */

    r->a[0] = 0x000941E8u;                          /* 0x093A66 lea.l $941e8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x093A6A move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x093A6E move.w #$b0, d1 */
    r->d[2] = 0xFFFF0000u;                          /* 0x093A72 move.l #$ffff0000, d2 */
    r->d[3] = 0u;                                   /* 0x093A78 moveq #$0, d3 */
    r->d[4] = 1u;                                   /* 0x093A7A moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B0u);           /* 0x093A7C move.w #$1b0, d5 */
    r->d[6] = 1u;                                   /* 0x093A80 moveq #$1, d6 */
    r->d[7] = set_word(r->d[7], 0x003Cu);           /* 0x093A82 move.w #$3c, d7 */
    push_long(m, r, 0x00093E16u);                   /* 0x093A86 move.l #$93e16, -(a7) */
    push_long(m, r, 0x00093A92u);                   /* 0x093A8C jsr $8a49c.l */
    if ((rc = sub_08A49C_spawn(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x093A92 addq.w #$4, a7 */

    r->a[0] = 0x000941E8u;                          /* 0x093A94 lea.l $941e8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x093A98 move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x093A9C move.w #$b0, d1 */
    r->d[2] = 0xFFFF0000u;                          /* 0x093AA0 move.l #$ffff0000, d2 */
    r->d[3] = 0u;                                   /* 0x093AA6 moveq #$0, d3 */
    r->d[4] = 1u;                                   /* 0x093AA8 moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B1u);           /* 0x093AAA move.w #$1b1, d5 */
    r->d[6] = 1u;                                   /* 0x093AAE moveq #$1, d6 */
    r->d[7] = set_word(r->d[7], 0x0000u);           /* 0x093AB0 move.w #$0, d7 */
    push_long(m, r, 0x00093E16u);                   /* 0x093AB4 move.l #$93e16, -(a7) */
    push_long(m, r, 0x00093AC0u);                   /* 0x093ABA jsr $8a49c.l */
    if ((rc = sub_08A49C_spawn(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x093AC0 addq.w #$4, a7 */

    wr16(m, a4 + 0x2Au, 0x021Bu);                   /* 0x093AC2 move.w #$21b, $2a(a4) */
    wr32(m, r->a[6], 0x00093AD0u);                  /* 0x093AC8 move.l #$93ad0, (a6) */
    r->a[7] += 4u;                                  /* 0x093ACE rts */
    return 0;
}
