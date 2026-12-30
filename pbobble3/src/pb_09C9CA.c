/* ROM 0x09C9CA: spawn 6 Pb_09CA4C objects from pointer table 0x09C9FC indexed by A5+0x30FA. */
#include "pb_auto.h"

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke Pb_09CA4C. */
static int sub_08A49C_09CA4C(const f3mem_t *m, f3regs_t *r)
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
            if (target == 0x0009CA4Cu) {
                if (Pb_09CA4C(m, r) < 0) {
                    return -1;
                }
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

int Pb_09C9CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t idx = rd16(m, a5 + 0x30FAu);           /* 0x09C9D0 move.w $30fa(a5), d0 */
    uint32_t a0;
    uint16_t d7w;
    int rc;

    r->d[0] = set_word(r->d[0], idx);
    a0 = rd32(m, 0x0009C9FCu + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x09C9CA..0x09C9D4 */
    d7w = 5u;                                       /* 0x09C9D8 moveq #$5, d7 */
    r->d[7] = 5u;

    for (;;) {
        uint16_t d0w = rd16(m, a0);                 /* 0x09C9DA move.w (a0)+, d0 */
        uint16_t d1w = rd16(m, a0 + 2u);            /* 0x09C9DC move.w (a0)+, d1 */
        uint16_t d2w = rd16(m, a0 + 4u);            /* 0x09C9DE move.w (a0)+, d2 */
        a0 += 6u;

        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[0] = a0;

        push_long(m, r, a0);                        /* 0x09C9E0 movem.l a0, -(a7) */
        push_long(m, r, 0x0009CA4Cu);               /* 0x09C9E4 move.l #$9ca4c, -(a7) */
        push_long(m, r, 0x0009C9F0u);               /* 0x09C9EA jsr $8a49c.l */
        rc = sub_08A49C_09CA4C(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 4u;                              /* 0x09C9F0 addq.w #$4, a7 */

        a0 = rd32(m, r->a[7]);                      /* 0x09C9F2 movem.l (a7)+, a0 */
        r->a[7] += 4u;
        r->a[0] = a0;

        if (d7w == 0u) {                            /* 0x09C9F6 dbra d7, $9c9da */
            r->d[7] = set_word(r->d[7], 0xFFFFu);
            break;
        }
        d7w--;
        r->d[7] = set_word(r->d[7], d7w);
    }

    r->a[7] += 4u;                                  /* 0x09C9FA rts */
    return 0;
}
