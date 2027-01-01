/* ROM 0x09C198: spawn 5x7 grid of 09C280 sprite objects via 08A49C using tables 09C1F6/09C216 and palette table 09C239 or 09C25C selected by A5+0x30FA. */
#include "pb_auto.h"

/* partial 09C280 (not counted): initialize 09C280 sprite object fields from D1-D3/D5/A0 and arm 09C2AA in (A6). */
static int sub_09C280(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d3w = (uint16_t)r->d[3];

    wr16(m, a4 + 0x28u, (uint16_t)r->d[5]);
    wr32(m, a4 + 0x1Cu, r->a[0]);
    wr16(m, a4 + 0x22u, 0x01A2u);
    wr16(m, a4 + 0x08u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[2]);
    wr8(m, a4 + 0x1Au, (uint8_t)d3w);
    d3w = (uint16_t)(d3w << 8);
    d3w = (uint16_t)(d3w << 1);
    r->d[3] = set_word(r->d[3], d3w);
    wr16(m, a4 + 0x18u, d3w);
    wr32(m, r->a[6], 0x0009C2AAu);
    r->a[7] += 4u;
    return 0;
}

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke sub_09C280 (missing from Pb_08A49C switch). */
static int sub_08A49C_09C280(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);

    wr32(m, a5 + 0x2410u, fn);
    push_word(m, r, rd16(m, a5 + 0x2414u));

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;
    r->a[4] = a5 + 0x0C10u;
    wr16(m, a5 + 0x2414u, 0u);

    while ((int16_t)rd16(m, a5 + 0x2414u) < 0x0080) {
        if (rd32(m, r->a[6]) == 0u) {
            uint32_t target = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], target);
            push_long(m, r, 0x0008A4C4u);
            if (target == 0x0009C280u) {
                int rc = sub_09C280(m, r);
                if (rc < 0) {
                    return rc;
                }
            } else {
                return -1;
            }
            break;
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        wr16(m, a5 + 0x2414u, (uint16_t)(rd16(m, a5 + 0x2414u) + 1u));
    }

    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

int Pb_09C198(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = 0x0009C239u;                      /* 0x09C198 lea.l $9c239.l, a1 */
    uint32_t a2 = 0x0009C1F6u;                      /* 0x09C1AA lea.l $9c1f6.l, a2 */
    uint32_t a3 = 0x0009C216u;                      /* 0x09C1B0 lea.l $9c216.l, a3 */
    uint32_t d1 = r->d[1];
    uint32_t d2 = set_word(r->d[2], 0xFFC0u);       /* 0x09C1BE move.w #$ffc0, d2 */
    uint32_t d3 = r->d[3];
    uint32_t d4 = 0u;                               /* 0x09C1B6 moveq #$0, d4 */
    uint32_t d5 = 0u;                               /* 0x09C1B8 moveq #$0, d5 */
    uint32_t d6 = r->d[6];
    uint32_t d7 = set_word(r->d[7], 4u);            /* 0x09C1BA move.w #$4, d7 */
    int rc;

    if (rd16(m, a5 + 0x30FAu) == 0u) {              /* 0x09C19E..0x09C1A2 tst.w $30fa(a5) ; bne.b $9c1aa */
        a1 = 0x0009C25Cu;                           /* 0x09C1A4 lea.l $9c25c.l, a1 */
    }

    for (;;) {
        d6 = set_word(d6, 6u);                      /* 0x09C1C2 move.w #$6, d6 */
        d1 = set_word(d1, 0xFFDCu);                 /* 0x09C1C6 move.w #$ffdc, d1 */
        for (;;) {
            uint8_t idx = rd8(m, a3++);             /* 0x09C1CA move.b (a3)+, d4 */
            d4 = (d4 & 0xFFFFFF00u) | idx;
            /* 0x09C1CC..0x09C1CE seq.b d3 ; neg.b d3 */
            d3 = (d3 & 0xFFFFFF00u) | ((idx == 0u) ? 1u : 0u);
            /* 0x09C1D0 movea.l (a2, d4.w * 4), a0 */
            a0 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4 * 4u);
            d5 = (d5 & 0xFFFFFF00u) | rd8(m, a1++); /* 0x09C1D4 move.b (a1)+, d5 */

            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->d[5] = d5;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[2] = a2;
            r->a[3] = a3;

            push_long(m, r, 0x0009C280u);           /* 0x09C1D6 move.l #$9c280, -(a7) */
            push_long(m, r, 0x0009C1E2u);           /* 0x09C1DC jsr $8a49c.l */
            if ((rc = sub_08A49C_09C280(m, r)) < 0) {
                return rc;
            }
            r->a[7] += 4u;                          /* 0x09C1E2 addq.w #$4, a7 */
            d3 = r->d[3];

            d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x0038u)); /* 0x09C1E4 addi.w #$38, d1 */
            d6 = set_word(d6, (uint16_t)((uint16_t)d6 - 1u)); /* 0x09C1E8 dbra d6, $9c1ca */
            if ((uint16_t)d6 == 0xFFFFu) {
                break;
            }
        }
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x0048u)); /* 0x09C1EC addi.w #$48, d2 */
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x09C1F0 dbra d7, $9c1c2 */
        if ((uint16_t)d7 == 0xFFFFu) {
            break;
        }
    }

    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                  /* 0x09C1F4 rts */
    return 0;
}
