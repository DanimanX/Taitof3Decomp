/* ROM 0x002E5C: step all 32 active palette fade slots (0x413000, 0x410000, 0x405CA4), enqueue updates via Pb_002DC2, and clear completed slots. */
#include "pb_auto.h"

/* ROM 0x002EA6: step D6.w RGB fade entries at A2 (24 bytes each) and write packed 0x00RRGGBB colors to (A3)+, restoring A2/A3 from D4/D5. */
static int fn_002EA6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d6;

    r->d[4] = r->a[2];                              /* 0x002EA6 move.l a2,d4 */
    r->d[5] = r->a[3];                              /* 0x002EA8 move.l a3,d5 */
    d6 = (uint16_t)((uint16_t)r->d[6] - 1u);        /* 0x002EAA subq.w #$1,d6 */

    for (;;) {
        uint32_t d0, d1, d2;

        d2 = rd32(m, r->a[2] + 0x0Cu);              /* 0x002EAC move.l $c(a2),d2 */
        d0 = rd32(m, r->a[2]) + d2;                 /* 0x002EB0-0x002EB2 add.l d2,(a2) ; move.l (a2),d0 */
        wr32(m, r->a[2], d0);

        d2 = rd32(m, r->a[2] + 0x10u);              /* 0x002EB4 move.l $10(a2),d2 */
        d1 = rd32(m, r->a[2] + 4u) + d2;            /* 0x002EB8-0x002EBC add.l d2,$4(a2) ; move.l $4(a2),d1 */
        wr32(m, r->a[2] + 4u, d1);
        d1 >>= 8;                                   /* 0x002EC0 lsr.l #$8,d1 */
        d0 = set_word(d0, (uint16_t)d1);            /* 0x002EC2 move.w d1,d0 */

        d2 = rd32(m, r->a[2] + 0x14u);              /* 0x002EC4 move.l $14(a2),d2 */
        d1 = rd32(m, r->a[2] + 8u) + d2;            /* 0x002EC8-0x002ECC add.l d2,$8(a2) ; move.l $8(a2),d1 */
        wr32(m, r->a[2] + 8u, d1);
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x002ED0 swap d1 */
        d0 = (d0 & 0xFFFFFF00u) | (d1 & 0xFFu);     /* 0x002ED2 move.b d1,d0 */

        wr32(m, r->a[3], d0);                       /* 0x002ED4 move.l d0,(a3)+ */
        r->a[3] += 4u;
        r->a[2] += 0x18u;                           /* 0x002ED6 lea $18(a2),a2 */

        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;

        d6 = (uint16_t)(d6 - 1u);                   /* 0x002EDA dbra d6,$2eac */
        if (d6 == 0xFFFFu)
            break;
    }

    r->d[6] = set_word(r->d[6], d6);
    r->a[2] = r->d[4];                              /* 0x002EDE movea.l d4,a2 */
    r->a[3] = r->d[5];                              /* 0x002EE0 movea.l d5,a3 */
    r->a[7] += 4u;                                  /* 0x002EE2 rts */
    return 0;
}

int Pb_002E5C(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = 0x00413000u;                          /* 0x002E5C lea $413000,a1 */
    r->a[2] = 0x00410000u;                          /* 0x002E62 lea $410000,a2 */
    r->a[3] = 0x00405CA4u;                          /* 0x002E68 lea $405ca4,a3 */
    r->d[7] = 0x0000001Fu;                          /* 0x002E6E moveq #$1f,d7 */

    for (;;) {
        uint16_t d6w = rd16(m, r->a[1]);            /* 0x002E70 move.w (a1),d6 */
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w != 0u) {                            /* 0x002E72 beq.b $2e94 */
            push_long(m, r, 0x002E78u);             /* 0x002E74 jsr $2ea6(pc) */
            fn_002EA6(m, r);
            r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 4u)); /* 0x002E78 move.w $4(a1),d0 */
            r->d[1] = set_word(r->d[1], rd16(m, r->a[1]));      /* 0x002E7C move.w (a1),d1 */
            push_long(m, r, r->d[1]);               /* 0x002E7E move.l d1,-(a7) */
            push_long(m, r, r->d[0]);               /* 0x002E80 move.l d0,-(a7) */
            push_long(m, r, r->a[3]);               /* 0x002E82 move.l a3,-(a7) */
            push_long(m, r, 0x002E88u);             /* 0x002E84 jsr $2dc2(pc) */
            if (Pb_002DC2(m, r) < 0)
                return -1;
            r->a[7] += 12u;                         /* 0x002E88 lea $c(a7),a7 */
            {
                uint16_t cnt = (uint16_t)(rd16(m, r->a[1] + 2u) - 1u); /* 0x002E8C subq.w #$1,$2(a1) */
                wr16(m, r->a[1] + 2u, cnt);
                if (cnt == 0u)                      /* 0x002E90 bne.b $2e94 */
                    wr16(m, r->a[1], 0u);           /* 0x002E92 clr.w (a1) */
            }
        }
        r->a[1] += 6u;                              /* 0x002E94 lea $6(a1),a1 */
        r->a[2] += 0x0180u;                         /* 0x002E98 lea $180(a2),a2 */
        r->a[3] += 0x40u;                           /* 0x002E9C lea $40(a3),a3 */
        {
            uint16_t d7w = (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x002EA0 dbra d7,$2e70 */
            r->d[7] = set_word(r->d[7], d7w);
            if (d7w == 0xFFFFu)
                break;
        }
    }

    r->a[7] += 4u;                                  /* 0x002EA4 rts */
    return 0;
}
