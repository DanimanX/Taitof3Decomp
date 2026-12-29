/* ROM 0x002C9C: flush D0.hi staged sprite entries from A5-0x23E2 into the
 * hardware sprite list at *(A5-0x23F4) with coordinates D1/D2, if room
 * remains below 0x343 entries. */
#include "pb_auto.h"

int Pb_002C9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x23E2u;                         /* 0x002C9C lea -$23e2(a5),a0 */
    uint32_t a1 = rd32(m, a5 - 0x23F4u);                /* 0x002CA0 movea.l -$23f4(a5),a1 */
    uint32_t d0 = r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t cnt;

    wr16(m, r->a[7] - 2u, (uint16_t)d0);                /* 0x002CA4 move.w d0,-(a7) */
    d0 = (d0 >> 16) | (d0 << 16);                       /* 0x002CA6 swap d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)rd16(m, r->a[7] - 2u); /* 0x002CA8 move.w (a7)+,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a5 - 0x2362u))); /* 0x002CAA add.w -$2362(a5),d0 */

    if ((int16_t)(uint16_t)d0 >= 0x0343) {              /* 0x002CAE..0x002CB2 cmpi.w #$343,d0 ; blt */
        /* 0x002CB6 (no capture reaches it yet, not counted) */
        r->a[0] = a0;
        r->a[1] = a1;
        r->d[0] = d0;
        r->a[7] += 4u;
        return 0;
    }

    d0 = (d0 >> 16) | (d0 << 16);                       /* 0x002CB8 swap d0 */
    cnt = (uint16_t)((uint16_t)d0 - 1u);                /* 0x002CBA subq.w #1,d0 */
    d0 = set_word(d0, cnt);

    if ((int16_t)cnt <= 0) {                            /* 0x002CBC bgt.b $2cde */
        wr16(m, a1, rd16(m, a0));                       /* 0x002CBE move.w (a0)+,(a1)+ */
        a0 += 2u;
        a1 += 2u;
        wr16(m, a1, 0u);                                /* 0x002CC0 clr.w (a1)+ */
        a1 += 2u;
        d1 &= 0x0FFFu;                                  /* 0x002CC2 andi.w #$fff,d1 */
        d2 &= 0x0FFFu;                                  /* 0x002CC6 andi.w #$fff,d2 */
        wr16(m, a1, d1);                                /* 0x002CCA move.w d1,(a1)+ */
        a1 += 2u;
        wr16(m, a1, d2);                                /* 0x002CCC move.w d2,(a1)+ */
        a1 += 2u;
        d1 = rd16(m, a0);                               /* 0x002CCE move.w (a0)+,d1 */
        a0 += 2u;
        wr16(m, a1, d1);                                /* 0x002CD0 move.w d1,(a1) */
        a1 += 8u;                                       /* 0x002CD2 addq.w #8,a1 */
        wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002CD4 */
        wr32(m, a5 - 0x23F4u, a1);                      /* 0x002CD8 move.l a1,-$23f4(a5) */
    } else {
        wr16(m, a1, rd16(m, a0));                       /* 0x002CDE move.w (a0)+,(a1)+ */
        a0 += 2u;
        a1 += 2u;
        wr16(m, a1, 0u);                                /* 0x002CE0 clr.w (a1)+ */
        a1 += 2u;
        d1 &= 0x0FFFu;                                  /* 0x002CE2 */
        d2 &= 0x0FFFu;                                  /* 0x002CE6 */
        wr16(m, a1, d1);                                /* 0x002CEA */
        a1 += 2u;
        wr16(m, a1, d2);                                /* 0x002CEC */
        a1 += 2u;
        d1 = (uint16_t)(rd16(m, a0) | 0x0800u);         /* 0x002CEE..0x002CF0 */
        a0 += 2u;
        wr16(m, a1, d1);                                /* 0x002CF4 */
        a1 += 8u;                                       /* 0x002CF6 */
        wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002CF8 */

        for (;;) {
            cnt = (uint16_t)(cnt - 1u);                 /* 0x002CFC subq.w #1,d0 */
            d0 = set_word(d0, cnt);
            if ((int16_t)cnt <= 0)                      /* 0x002CFE ble.b $2d14 */
                break;
            /* 0x002D00..0x002D12 (no capture reaches it yet, not counted) */
            wr16(m, a1, rd16(m, a0));
            a0 += 2u;
            a1 += 8u;
            d1 = (uint16_t)(rd16(m, a0) | 0xE800u);
            a0 += 2u;
            wr16(m, a1, d1);
            a1 += 8u;
            wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u));
        }

        wr16(m, a1, rd16(m, a0));                       /* 0x002D14 move.w (a0)+,(a1)+ */
        a0 += 2u;
        a1 += 8u;                                       /* 0x002D14..0x002D16 +2 +6 */
        d1 = (uint16_t)(rd16(m, a0) | 0xE000u);         /* 0x002D18..0x002D1A */
        a0 += 2u;
        wr16(m, a1, d1);                                /* 0x002D1E */
        a1 += 8u;                                       /* 0x002D20 */
        wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002D22 */
        wr32(m, a5 - 0x23F4u, a1);                      /* 0x002D26 */
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    r->a[7] += 4u;                                      /* 0x002CDC / 0x002D2A rts */
    return 0;
}
