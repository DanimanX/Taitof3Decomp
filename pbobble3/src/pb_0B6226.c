/* ROM 0x0B6226: animate 6 victory/clear bubble objects via Pb_0B608E and trajectory tables, then tail-branch to 0x0B5E62 / 0x0B5E6A. */
#include "pb_auto.h"

int Pb_0B6226(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint16_t mode;
    int rc;

    push_long(m, r, 0x000B622Au);                   /* 0x0B6226 bsr.w $b608e */
    rc = Pb_0B608E(m, r);
    if (rc < 0) {
        return rc;
    }
    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];
    a0 = r->a[0];
    a1 = r->a[1];
    a2 = r->a[2];

    wr16(m, 0x0041F7CAu, 0u);                       /* 0x0B622A clr.w $41f7ca.l */
    a0 = 0x0041CDF0u;                               /* 0x0B6230 lea.l $41cdf0.l, a0 */
    d0 = set_word(d0, 5u);                          /* 0x0B6236 move.w #$5, d0 */
    d1 = set_word(d1, 0u);                          /* 0x0B623A clr.w d1 */

    for (;;) {
        if (rd16(m, a0 + 0x0Cu) == 0xFFFFu) {       /* 0x0B623C..0x0B6242 cmpi.w #$ffff, $c(a0) ; beq.w $b62e0 */
            goto inc_41f7ca;
        }

        if ((uint16_t)d1 == 0u) {                   /* 0x0B6246..0x0B6248 tst.w d1 ; bne.b $b6292 */
            for (;;) {
                uint8_t tbl_b;
                a2 = 0x000B63EAu;                   /* 0x0B624A lea.l $b63ea.l, a2 */
                d2 = rd8(m, a0);                    /* 0x0B6250..0x0B6252 moveq #$0, d2 ; move.b (a0), d2 */
                d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 4)); /* 0x0B6254 lsl.w #$4, d2 */
                a2 += (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0x0B6256 adda.w d2, a2 */
                tbl_b = rd8(m, a2);                 /* 0x0B6258 move.b (a2), d3 */
                d3 = (d3 & 0xFFFFFF00u) | tbl_b;
                if ((int8_t)tbl_b < 0) {            /* 0x0B625A bmi.w $b626e */
                    wr32(m, a0 + 8u, 0u);           /* 0x0B626E clr.l $8(a0) */
                    goto inc_41f7ca;                /* 0x0B6272 bra.w $b62e0 */
                }
                if (tbl_b >= rd8(m, a0 + 1u)) {     /* 0x0B625E..0x0B6262 cmp.b $1(a0), d3 ; bcc.b $b6276 */
                    wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) + 1u)); /* 0x0B6276 addi.b #$1, $1(a0) */
                    wr16(m, a0 + 2u, rd16(m, a2 + 2u)); /* 0x0B627C move.w $2(a2), $2(a0) */
                    wr16(m, a0 + 4u, rd16(m, a2 + 4u)); /* 0x0B6282 move.w $4(a2), $4(a0) */
                    wr32(m, a0 + 8u, rd32(m, a2 + 8u)); /* 0x0B6288 move.l $8(a2), $8(a0) */
                    goto next_check;                /* 0x0B628E bra.w $b62f0 */
                }
                wr8(m, a0, (uint8_t)(rd8(m, a0) + 1u)); /* 0x0B6264 addi.b #$1, (a0) */
                wr8(m, a0 + 1u, 0u);                /* 0x0B6268 clr.b $1(a0) */
                continue;                           /* 0x0B626C bra.b $b624a */
            }
        } else {
            uint16_t x_val;
            uint16_t y_val;
            int8_t dy;
            int16_t dx;

            d2 = set_word(d2, (uint16_t)((uint16_t)d1 - 1u)); /* 0x0B6292..0x0B6294 move.w d1, d2 ; subi.w #$1, d2 */
            /* DATA 0x0B6328-0x0B633B: 5 trajectory table pointers read by 0x0B6298 movea.l $8e(pc, d2.w*4), a1. */
            a1 = rd32(m, 0x000B6328u + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 4u); /* 0x0B6298, 0x0B629E movea.l $8e(pc, d2.w * 4), a1 ; nop */
            d2 = set_word(d2, rd16(m, a0 + 0x0Cu)); /* 0x0B62A0 move.w $c(a0), d2 */
            dy = (int8_t)rd8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2); /* 0x0B62A4 move.b (a1, d2.w), d2 */
            d2 = set_word(d2, (uint16_t)(int16_t)dy); /* 0x0B62A8 ext.w d2 */
            y_val = (uint16_t)(rd16(m, a0 + 4u) + (uint16_t)d2); /* 0x0B62AA add.w d2, $4(a0) */
            wr16(m, a0 + 4u, y_val);
            if (y_val >= 0x00E0u) {                 /* 0x0B62AE..0x0B62B4 cmpi.w #$e0, $4(a0) ; bcs.b $b62be */
kill_slot:
                wr16(m, a0 + 0x0Cu, 0xFFFFu);       /* 0x0B62B6 move.w #$ffff, $c(a0) */
                goto inc_41f7ca;                    /* 0x0B62BC bra.b $b62e0 */
            }
            dx = (int16_t)rd16(m, 0x000B63DEu + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 2u); /* 0x0B62BE, 0x0B62C4 move.w $11e(pc, d1.w * 2), d2 ; nop */
            d2 = set_word(d2, (uint16_t)dx);
            x_val = (uint16_t)(rd16(m, a0 + 2u) + (uint16_t)dx); /* 0x0B62C6 add.w d2, $2(a0) */
            wr16(m, a0 + 2u, x_val);
            if ((int16_t)x_val < 0) {               /* 0x0B62CA bmi.b $b62d6 */
                if (x_val < 0xFFF0u) {              /* 0x0B62D6..0x0B62DC cmpi.w #$fff0, $2(a0) ; bcs.b $b62b6 */
                    goto kill_slot;
                }
                goto inc_step;                      /* 0x0B62DE bra.b $b62ea */
            } else {
                if (x_val >= 0x0140u) {             /* 0x0B62CC..0x0B62D2 cmpi.w #$140, $2(a0) ; bcs.b $b62ea */
                    goto kill_slot;                 /* 0x0B62D4 bra.b $b62b6 */
                }
            }
inc_step:
            wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + 1u)); /* 0x0B62EA addi.w #$1, $c(a0) */
            goto next_check;
        }

inc_41f7ca:
        wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0B62E0 addi.w #$1, $41f7ca.l */
        /* 0x0B62E8 bra.b $b62f0 */

next_check:
        if (rd16(m, 0x0041F774u) == 4u) {           /* 0x0B62F0..0x0B62F8 cmpi.w #$4, $41f774.l ; beq.b $b6318 */
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[2] = a2;
            if (rd16(m, 0x0041F7CAu) == 1u) {       /* 0x0B6318..0x0B6320 cmpi.w #$1, $41f7ca.l ; beq.w $b5e62 */
                goto tail_b5e62;
            }
            goto tail_b5e6a;                        /* 0x0B6324 bra.w $b5e6a */
        }
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0B62FA addi.w #$1, d1 */
        a0 += 0x10u;                                /* 0x0B62FE adda.l #$10, a0 */
        {
            uint16_t next_d0 = (uint16_t)((uint16_t)d0 - 1u); /* 0x0B6304 dbra d0, $b623c */
            d0 = set_word(d0, next_d0);
            if (next_d0 == 0xFFFFu) {
                break;
            }
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;

    if (rd16(m, 0x0041F7CAu) < 6u) {                /* 0x0B6308..0x0B6310 cmpi.w #$6, $41f7ca.l ; bcs.w $b5e6a */
        goto tail_b5e6a;
    }
    goto tail_b5e62;                                /* 0x0B6314 bra.w $b5e62 */

tail_b5e62:
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0B5E62 addi.w #$1, $41f774.l */

tail_b5e6a:
    mode = rd16(m, 0x0041F76Cu);                    /* 0x0B5E6A..0x0B5E7C cmpi.w #$3 / #$2, $41f76c.l */
    if (mode == 3u || mode == 2u) {
        /* 0x0B5E84 jmp $a1ba0.l (no capture reaches it yet, not counted) */
        return -1;
    }
    return Pb_0A0F26(m, r);                        /* 0x0B5E7E jmp $a0f26.l */
}
