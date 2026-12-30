/* ROM 0x0B3F30: mid-function bubble placement/lookup loop falling through 0x0B1494 neighbor checks and 0x0B3CF8 fallback table to 0x0B3E2C exit (pops d0-d2/a0-a4; rts). */
#include "pb_auto.h"

/* ROM 0x0B4CBE: compute pointer A1 = A4 + ((D2.b * [0x41F828] + D1.b) << 4) to grid cell (col=D1, row=D2). */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 4u;
    uint16_t d1w = (uint16_t)(int16_t)(int8_t)r->d[1]; /* 0x0B4CC2 ext.w d1 */
    uint16_t d2w = (uint16_t)(int16_t)(int8_t)r->d[2]; /* 0x0B4CC4 ext.w d2 */
    uint32_t d5 = (uint32_t)rd8(m, 0x0041F828u);    /* 0x0B4CC6..0x0B4CC8 moveq #0, d5 ; move.b $41f828.l, d5 */
    uint32_t prod = (uint32_t)d2w * d5;             /* 0x0B4CCE mulu.w d5, d2 */
    uint16_t off;

    wr32(m, save_sp, r->d[5]);                      /* 0x0B4CBE movem.l d5, -(a7) */
    off = (uint16_t)((uint16_t)prod + d1w);         /* 0x0B4CD0 add.w d1, d2 */
    off = (uint16_t)(off << 4);                     /* 0x0B4CD2 lsl.w #$4, d2 */
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)off; /* 0x0B4CD4..0x0B4CD6 movea.l a4, a1 ; adda.w d2, a1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = (prod & 0xFFFF0000u) | off;
    r->d[5] = rd32(m, save_sp);                     /* 0x0B4CD8 movem.l (a7)+, d5 */
    r->a[7] = save_sp + 8u;                         /* pop d5 + rts */
    return 0;
}

/* ROM 0x0B1494: look up neighbor cell in direction D0.b from cell A1 and return its +2 byte in D1.b (0xFF if out of bounds). */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a1 = r->a[1];
    uint32_t tbl;
    int16_t d0w;
    uint8_t col, row, res;

    r->a[7] = save_sp;                              /* 0x0B1494 movem.l d0/d2/a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, a1);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {      /* 0x0B1498..0x0B14B2 */
        tbl = ((rd8(m, a1 + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
    } else {
        tbl = ((rd8(m, a1 + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
    }

    d0w = (int16_t)(int8_t)r->d[0];                 /* 0x0B14C2 ext.w d0 */
    col = (uint8_t)(rd8(m, tbl + (uint32_t)(int32_t)d0w * 2u) + rd8(m, a1 + 4u)); /* 0x0B14C4..0x0B14CC */
    row = (uint8_t)(rd8(m, tbl + (uint32_t)(int32_t)d0w * 2u + 1u) + rd8(m, a1 + 5u)); /* 0x0B14C8..0x0B14D0 */

    if (row >= 0x0Fu || (int8_t)col < 0 || col >= rd8(m, 0x0041F828u)) { /* 0x0B14D4..0x0B14E8 */
        res = 0xFFu;                                /* 0x0B14F6 move.b #$ff, d1 */
        r->a[2] = tbl;
    } else {
        r->d[0] = set_word(r->d[0], (uint16_t)d0w);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | col;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | row;
        push_long(m, r, 0x000B14EEu);               /* 0x0B14EA bsr.w $b4cbe */
        sub_0B4CBE(m, r);
        r->a[2] = r->a[1];                          /* 0x0B14EE movea.l a1, a2 */
        res = rd8(m, r->a[2] + 2u);                 /* 0x0B14F0 move.b $2(a2), d1 */
    }

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | res;
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0B14FA movem.l (a7)+, d0/d2/a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x0B14FE rts */
    return 0;
}

int Pb_0B3F30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint16_t d1w = (uint16_t)d1;
    uint16_t d2w;
    int16_t off;
    uint32_t ptr_tbl;

    for (;;) {
        d2w = rd16(m, a2);                          /* 0x0B3F30 move.w (a2), d2 */
        if ((int16_t)d2w < 0) {                     /* 0x0B3F32 bmi.w $b3f62 */
            wr32(m, 0x0041F680u, 0xFFFFFFFFu);      /* 0x0B3F62 move.l #$ffffffff, $41f680.l */
            wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u)); /* 0x0B3F6C move.w $6(a2), $41f78c.l */
            break;
        }
        if ((rd8(m, a4 + (uint32_t)(int32_t)(int16_t)d2w) & 0x80u) != 0u) { /* 0x0B3F36..0x0B3F3E */
            wr32(m, 0x0041F680u, a4 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x0B3F4C..0x0B3F52 */
            wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u)); /* 0x0B3F58 move.w $6(a2), $41f78c.l */
            break;
        }
        d1w = (uint16_t)(d1w + 1u);                 /* 0x0B3F40 addi.w #$1, d1 */
        a2 += 8u;                                   /* 0x0B3F44 adda.l #$8, a2 */
    }

    off = (int16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2); /* 0x0B3F84..0x0B3F8A */
    a2 = rd32(m, a2 + (uint32_t)(int32_t)off);      /* 0x0B3F8C..0x0B3F8E adda.w d0, a2 ; movea.l (a2), a2 */
    d1 = (uint32_t)d1w * 10u;                       /* 0x0B3F90..0x0B3F94 move.w #$a, d0 ; mulu.w d0, d1 */
    a2 += (uint32_t)(int32_t)(int16_t)d1;           /* 0x0B3F96 adda.w d1, a2 */
    wr8(m, 0x0041F855u, rd8(m, a2 + 8u));           /* 0x0B3F98 */
    wr8(m, 0x0041F856u, rd8(m, a2 + 9u));           /* 0x0B3FA0 */
    d2w = rd16(m, a2);                              /* 0x0B3FA8 move.w (a2), d2 */
    a2 = a4 + (uint32_t)(int32_t)(int16_t)d2w;      /* 0x0B3FAA..0x0B3FAC */
    wr32(m, 0x0041F694u, a2);                       /* 0x0B3FAE */

    r->a[0] = a0;
    r->a[1] = a2;                                   /* 0x0B3FB4 movea.l $41f694.l, a1 */
    r->a[2] = a2;
    r->a[4] = a4;
    r->d[0] = (d0 & 0xFFFF0000u) | 0x0002u;         /* 0x0B3FBA move.b #$2, d0 */
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000B3FC4u);                   /* 0x0B3FBE jsr $b1494.l */
    sub_0B1494(m, r);

    if ((uint8_t)r->d[1] != 0x20u) {                /* 0x0B3FC4..0x0B3FC8 cmpi.b #$20, d1 ; beq.w $b3e2c */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x03u;  /* 0x0B3FCC move.b #$3, d0 */
        push_long(m, r, 0x000B3FD6u);               /* 0x0B3FD0 jsr $b1494.l */
        sub_0B1494(m, r);

        if ((uint8_t)r->d[1] != 0x20u) {            /* 0x0B3FD6..0x0B3FDA cmpi.b #$20, d1 ; beq.w $b3e2c */
            uint16_t mode = rd16(m, 0x0041F76Eu);   /* 0x0B3FDE bra.w $b3cf8 */
            int bit1 = (rd8(m, 0x0041F838u) & 0x02u) != 0u;
            int found = 0;

            /* 0x0B3FDE bra.w $b3cf8 enters directly at 0x0B3CF8 (always uses 0x180404/0x180600). */
            ptr_tbl = bit1 ? 0x00180404u : 0x00180600u; /* 0x0B3CF8..0x0B3D10 */

            off = (int16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2);
            a2 = rd32(m, ptr_tbl + (uint32_t)(int32_t)off); /* 0x0B3D2A..0x0B3D34 */
            d1w = 0u;                               /* 0x0B3D36 clr.w d1 */

            for (;;) {
                d2w = rd16(m, a2);                  /* 0x0B3D38 move.w (a2), d2 */
                if ((int16_t)d2w < 0) {             /* 0x0B3D3A bmi.w $b3d6a */
                    break;
                }
                if ((rd8(m, a4 + (uint32_t)(int32_t)(int16_t)d2w) & 0x80u) != 0u) {
                    wr32(m, 0x0041F680u, a4 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x0B3D54..0x0B3D5A */
                    wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u)); /* 0x0B3D60 */
                    found = 1;
                    break;
                }
                d1w = (uint16_t)(d1w + 1u);         /* 0x0B3D48 addi.w #$1, d1 */
                a2 += 8u;                           /* 0x0B3D4C adda.l #$8, a2 */
            }

            if (!found && (mode == 0u || mode == 1u)) { /* 0x0B3D6A..0x0B3D7C */
                wr16(m, 0x0041F78Cu, 0x2000u);      /* 0x0B3D7E (no capture reaches it yet, not counted) */
            } else {
                if (!found) {
                    wr32(m, 0x0041F680u, 0xFFFFFFFFu); /* 0x0B3D8A (no capture reaches it yet, not counted) */
                    wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u)); /* 0x0B3D94 (no capture reaches it yet, not counted) */
                }
                if (mode == 0u) {                   /* 0x0B3D9C..0x0B3DFC */
                    ptr_tbl = bit1 ? 0x00132308u : 0x00132504u;
                } else if (mode == 1u) {
                    ptr_tbl = bit1 ? 0x001A4DDCu : 0x001A4FD8u;
                } else {
                    ptr_tbl = bit1 ? 0x00167B9Cu : 0x00167D98u;
                }
                off = (int16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2);
                a2 = rd32(m, ptr_tbl + (uint32_t)(int32_t)off); /* 0x0B3DFC..0x0B3E06 */
                d1 = (uint32_t)d1w * 10u;           /* 0x0B3E08..0x0B3E0C */
                a2 += (uint32_t)(int32_t)(int16_t)d1; /* 0x0B3E0E adda.w d1, a2 */
                wr8(m, 0x0041F855u, rd8(m, a2 + 8u)); /* 0x0B3E10 */
                wr8(m, 0x0041F856u, rd8(m, a2 + 9u)); /* 0x0B3E18 */
                d2w = rd16(m, a2);                  /* 0x0B3E20 */
                wr32(m, 0x0041F694u, a4 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x0B3E22..0x0B3E26 */
            }
        }
    }

    {
        uint32_t sp = r->a[7];                      /* 0x0B3E2C movem.l (a7)+, d0-d2/a0-a4 */
        r->d[0] = rd32(m, sp + 0u);
        r->d[1] = rd32(m, sp + 4u);
        r->d[2] = rd32(m, sp + 8u);
        r->a[0] = rd32(m, sp + 12u);
        r->a[1] = rd32(m, sp + 16u);
        r->a[2] = rd32(m, sp + 20u);
        r->a[3] = rd32(m, sp + 24u);
        r->a[4] = rd32(m, sp + 28u);
        r->a[7] = sp + 36u;                         /* 0x0B3E30 rts */
    }
    return 0;
}
