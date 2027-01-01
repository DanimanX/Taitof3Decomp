/* ROM 0x0B514C: scan CPU AI ray-table trajectories for current step A0+0xA2 and populate candidate buffer 0x41CFF0/0x41DFF0 (exits at 0x0B50F4). */
#include "pb_auto.h"

int Pb_0B514C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint16_t mode = rd16(m, 0x0041F76Eu);
    int flip = ((rd8(m, 0x0041F838u) & 0x02u) != 0u);
    uint32_t a2, a3, a1;
    uint16_t d1w, d3w;
    uint8_t d0b, d2b;

    if (flip) {                                     /* 0x0B514C..0x0B5154 btst.b #1, $41f838.l ; beq.b $b5182 */
        if (mode == 0u) {                           /* 0x0B5156..0x0B515E cmpi.w #0, $41f76e.l ; beq.b $b5172 */
            a2 = 0x001170C0u;                       /* 0x0B5172..0x0B5178 */
        } else if (mode == 1u) {                    /* 0x0B5160..0x0B5168 cmpi.w #1, $41f76e.l ; beq.b $b517a */
            a2 = 0x00180404u;                       /* 0x0B517A..0x0B5180 */
        } else {
            a2 = 0x001540E4u;                       /* 0x0B516A..0x0B5170 */
        }
    } else {
        if (mode == 0u) {                           /* 0x0B5182..0x0B518A cmpi.w #0, $41f76e.l ; beq.b $b519e */
            a2 = 0x001172BCu;                       /* 0x0B519E..0x0B51A4 */
        } else if (mode == 1u) {                    /* 0x0B518C..0x0B5194 cmpi.w #1, $41f76e.l ; beq.b $b51a6 */
            a2 = 0x00180600u;                       /* 0x0B51A6 */
        } else {
            a2 = 0x001542E0u;                       /* 0x0B5196..0x0B519C */
        }
    }

    a3 = rd32(m, 0x000B5AACu + (uint32_t)rd8(m, a0 + 0xD6u) * 4u); /* 0x0B51AC..0x0B51B8 */
    a3 = rd32(m, a3 + (uint32_t)rd8(m, a0 + 0xD0u) * 4u); /* 0x0B51BC..0x0B51C2 */
    d1w = rd8(m, a3++);                             /* 0x0B51C6..0x0B51C8 */
    d2b = rd8(m, a3++);                             /* 0x0B51CA */
    wr16(m, a0 + 0xB4u, (uint16_t)rd8(m, a3++));    /* 0x0B51CC..0x0B51D0 */
    d0b = rd8(m, a3++);                             /* 0x0B51D4 */
    d3w = rd16(m, a0 + 0xA2u);                      /* 0x0B51D6 */

    if (d3w == d1w) {                               /* 0x0B51DA..0x0B51DC cmp.w d1, d3 ; beq.w $b50ea */
        r->d[0] = (uint32_t)d0b;
        r->d[1] = (uint32_t)d1w;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->d[3] = set_word(r->d[3], d3w);
        r->a[2] = a2;
        r->a[3] = a3;
        wr16(m, a0 + 0xA2u, 0u);                    /* 0x0B50EA clr.w $a2(a0) */
        wr16(m, a0 + 0xA0u, (uint16_t)(rd16(m, a0 + 0xA0u) + 1u)); /* 0x0B50EE addi.w #$1, $a0(a0) */
        /* stops at 0x0B50F4 (F3_EXIT=0B50F4 F3_INJECT_ABORT=1), SP stays at entry_SP */
        return 0;
    }

    d0b = rd8(m, a3 + (uint32_t)(int32_t)(int16_t)d3w * 2u); /* 0x0B51E0 move.b (a3, d3.w * 2), d0 */
    {
        int16_t off = (int16_t)((int16_t)(int8_t)(d0b + 0x3Cu) << 4); /* 0x0B51E4..0x0B51EC */
        a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041DFF0u : 0x0041CFF0u; /* 0x0B51EE..0x0B51FE */
        a1 += (uint32_t)(int32_t)off;               /* 0x0B5204 adda.w d1, a1 */
    }
    d1w = (uint16_t)(rd8(m, a3 + 1u + (uint32_t)(int32_t)(int16_t)d3w * 2u) - 1u); /* 0x0B5206..0x0B520C */

    r->d[0] = (uint32_t)d0b;
    r->d[1] = (uint32_t)d1w;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
    r->d[3] = set_word(r->d[3], d3w);
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;

    do {
        uint32_t save_sp = r->a[7] - 20u;           /* 0x0B5210 movem.l d0-d2/a1-a2, -(a7) */
        uint32_t ray;
        uint16_t step = 0u;                         /* 0x0B521E clr.w d1 */
        int hit = 0;

        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->d[2]);
        wr32(m, save_sp + 12u, a1);
        wr32(m, save_sp + 16u, a2);

        wr8(m, a1, (uint8_t)r->d[0]);               /* 0x0B5214 move.b d0, (a1) */
        ray = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)(int8_t)r->d[0] * 4u); /* 0x0B5216..0x0B521C */

        for (;;) {
            uint16_t cell_off = rd16(m, ray);       /* 0x0B5220 move.w (a2), d2 */
            if ((int16_t)cell_off < 0) {            /* 0x0B5222 bmi.w $b5320 */
                break;
            }
            a3 = a4 + (uint32_t)(int32_t)(int16_t)cell_off; /* 0x0B5226..0x0B5228 */
            if ((rd8(m, a3) & 0x80u) != 0u) {       /* 0x0B522A..0x0B522E btst.b #$7, (a3) ; bne.b $b523c */
                hit = 1;
                break;
            }
            step = (uint16_t)(step + 1u);           /* 0x0B5230 addi.w #$1, d1 */
            ray += 8u;                              /* 0x0B5234..0x0B523A adda.l #$8, a2 ; bra.b $b5220 */
        }

        if (!hit) {                                 /* 0x0B5320..0x0B5336 */
            wr8(m, a1 + 1u, 0u);                    /* 0x0B5320 move.b #$0, $1(a1) */
            wr16(m, a1 + 2u, 0u);                   /* 0x0B5326 clr.w $2(a1) */
            wr32(m, a1 + 4u, 0u);                   /* 0x0B532A clr.l $4(a1) */
            wr32(m, a1 + 8u, 0u);                   /* 0x0B532E clr.l $8(a1) */
            wr32(m, a1 + 12u, 0u);                  /* 0x0B5332 clr.l $c(a1) */
        } else {
            uint8_t target_col = rd8(m, a3 + 2u);
            uint16_t slot_off;
            uint32_t a2b;

            if (target_col == 0x21u) {              /* 0x0B523C..0x0B524A */
                wr8(m, a1 + 1u, 3u);
            } else if (rd8(m, a0 + 2u) != target_col) { /* 0x0B524C..0x0B525C */
                wr8(m, a1 + 1u, 2u);
            } else {
                wr8(m, a1 + 1u, 1u);                /* 0x0B525E */
            }
            wr16(m, a1 + 6u, rd16(m, ray + 6u));    /* 0x0B5264 move.w $6(a2), $6(a1) */
            wr16(m, a1 + 8u, rd16(m, ray));         /* 0x0B526A move.w (a2), $8(a1) */
            wr8(m, a1 + 4u, (uint8_t)((((uint16_t)rd8(m, a3 + 5u) << 4) + rd8(m, a3 + 4u)) & 0xFFu)); /* 0x0B526E..0x0B5278 */

            if (flip) {                             /* 0x0B527C..0x0B5284 btst.b #1, $41f838.l ; beq.b $b52b2 */
                if (mode == 0u) {                   /* 0x0B5286..0x0B528E cmpi.w #0, $41f76e.l ; beq.b $b52a2 */
                    a2b = 0x00132308u;              /* 0x0B52A2..0x0B52A8 */
                } else if (mode == 1u) {            /* 0x0B5290..0x0B5298 cmpi.w #1, $41f76e.l ; beq.b $b52aa */
                    a2b = 0x001A4DDCu;              /* 0x0B52AA..0x0B52B0 */
                } else {
                    a2b = 0x00167B9Cu;              /* 0x0B529A..0x0B52A0 */
                }
            } else {
                if (mode == 0u) {                   /* 0x0B52B2..0x0B52BA cmpi.w #0, $41f76e.l ; beq.b $b52ce */
                    a2b = 0x00132504u;              /* 0x0B52CE..0x0B52D4 */
                } else if (mode == 1u) {            /* 0x0B52BC..0x0B52C4 cmpi.w #1, $41f76e.l ; beq.b $b52d6 */
                    a2b = 0x001A4FD8u;              /* 0x0B52D6 */
                } else {
                    a2b = 0x00167D98u;              /* 0x0B52C6..0x0B52CC */
                }
            }
            a2b = rd32(m, a2b + (uint32_t)(int32_t)(int16_t)(int8_t)rd8(m, a1) * 4u); /* 0x0B52DC..0x0B52E4 */
            a2b += (uint32_t)(int32_t)(int16_t)(10u * step); /* 0x0B52E6..0x0B52EC */
            slot_off = rd16(m, a2b);                /* 0x0B52EE..0x0B52F2 */
            wr16(m, a1 + 10u, slot_off);
            a2b = a4 + (uint32_t)(int32_t)(int16_t)slot_off; /* 0x0B52F4..0x0B52F6 */
            wr8(m, a1 + 5u, (uint8_t)((((uint16_t)rd8(m, a2b + 5u) << 4) + rd8(m, a2b + 4u)) & 0xFFu)); /* 0x0B52F8..0x0B5302 */
        }

        r->d[0] = rd32(m, save_sp + 0u);            /* 0x0B5306 movem.l (a7)+, d0-d2/a1-a2 */
        r->d[1] = rd32(m, save_sp + 4u);
        r->d[2] = rd32(m, save_sp + 8u);
        a1 = rd32(m, save_sp + 12u);
        a2 = rd32(m, save_sp + 16u);
        r->a[7] = save_sp + 20u;

        a1 += 0x10u;                                /* 0x0B530A adda.l #$10, a1 */
        r->a[1] = a1;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + (uint8_t)r->d[2]); /* 0x0B5310 add.b d2, d0 */
        d1w = (uint16_t)((uint16_t)r->d[1] - 1u);   /* 0x0B5312 dbra d1, $b5210 */
        r->d[1] = set_word(r->d[1], d1w);
    } while (d1w != 0xFFFFu);

    r->a[3] = a3;
    wr16(m, a0 + 0xA2u, (uint16_t)(rd16(m, a0 + 0xA2u) + 1u)); /* 0x0B5316 addi.w #$1, $a2(a0) */
    /* 0x0B531C bra.w $b50f4: stops at 0x0B50F4 (F3_EXIT=0B50F4 F3_INJECT_ABORT=1), SP stays at entry_SP */
    return 0;
}
