/* ROM 0x053DB2, 0x053F0A: fill 8x8 background tile grid at 0x613000 via 0x053F0A and stamp screen tilemaps via Pb_005430. */
#include "pb_auto.h"

/* Helper for 0x053DC0..0x053F04 / 0x053F1E..0x053FE2: push 16-byte arg frame and call Pb_005430. */
static int draw_tile_053DB2(const f3mem_t *m, f3regs_t *r, uint32_t src, uint32_t dst, uint16_t flags, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, flags);                         /* move.w #flags, -(a7) */
    push_long(m, r, dst);                           /* pea.l/move.l dst, -(a7) */
    push_long(m, r, src);                           /* move.l #src, -(a7) */
    push_long(m, r, ret_pc);                        /* jsr $5430.l */
    rc = Pb_005430(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 0x10u;                               /* lea.l $10(a7), a7 */
    return 0;
}

/* Helper for 0x053F1A..0x053FE6: save D4-D5, compute 0x613000 tilemap address from D4/D5, call Pb_005430, restore D4-D5. */
static int grid_tile_053DB2(const f3mem_t *m, f3regs_t *r, uint32_t src, uint32_t ret_pc)
{
    uint32_t save_sp = r->a[7] - 8u;
    int16_t d4w, d5w;
    int rc;

    r->a[7] = save_sp;                              /* movem.l d4-d5, -(a7) */
    wr32(m, save_sp + 0u, r->d[4]);
    wr32(m, save_sp + 4u, r->d[5]);

    d4w = (int16_t)((int16_t)(uint16_t)r->d[4] << 2); /* asl.w #$2, d4 */
    d5w = (int16_t)((int16_t)(uint16_t)r->d[5] << 7); /* asl.w #$7, d5 */
    d4w = (int16_t)(d4w + d5w);                     /* add.w d5, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)d5w);
    r->d[4] = (uint32_t)(int32_t)d4w + 0x00613000u; /* ext.l d4 ; addi.l #$613000, d4 */

    rc = draw_tile_053DB2(m, r, src, r->d[4], 0x0020u, ret_pc);
    if (rc < 0) {
        return rc;
    }

    r->d[4] = rd32(m, r->a[7] + 0u);                /* movem.l (a7)+, d4-d5 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return 0;
}

/* Helper for 0x053F0A..0x053FF2: fill 8x8 background blocks at 0x613000 via Pb_005430. */
static int sub_053F0A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = 7u;
    uint16_t d6w;
    int rc;

    r->d[7] = set_word(r->d[7], d7w);               /* 0x053F0A move.w #$7, d7 */
    for (;;) {
        r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[7] << 2)); /* 0x053F0E..0x053F10 move.w d7, d4 ; lsl.w #$2, d4 */
        r->d[6] = set_word(r->d[6], 7u);            /* 0x053F12 move.w #$7, d6 */
        for (;;) {
            r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[6] << 2)); /* 0x053F16..0x053F18 move.w d6, d5 ; lsl.w #$2, d5 */

            rc = grid_tile_053DB2(m, r, 0x0016F288u, 0x00053F44u); /* 0x053F1A..0x053F48 */
            if (rc < 0) {
                return rc;
            }
            r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 2u)); /* 0x053F4C addq.w #$2, d4 */

            rc = grid_tile_053DB2(m, r, 0x0016F280u, 0x00053F78u); /* 0x053F4E..0x053F7C */
            if (rc < 0) {
                return rc;
            }
            r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 2u)); /* 0x053F80 addq.w #$2, d5 */

            rc = grid_tile_053DB2(m, r, 0x0016F290u, 0x00053FACu); /* 0x053F82..0x053FB0 */
            if (rc < 0) {
                return rc;
            }
            r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 0xFFFEu)); /* 0x053FB4 addi.w #$fffe, d4 */

            rc = grid_tile_053DB2(m, r, 0x0016F280u, 0x00053FE2u); /* 0x053FB8..0x053FE6 */
            if (rc < 0) {
                return rc;
            }

            d6w = (uint16_t)r->d[6];
            if (d6w == 0u) {                        /* 0x053FEA dbra d6, $53f16 */
                r->d[6] = set_word(r->d[6], 0xFFFFu);
                break;
            }
            r->d[6] = set_word(r->d[6], (uint16_t)(d6w - 1u));
        }
        d7w = (uint16_t)r->d[7];
        if (d7w == 0u) {                            /* 0x053FEE dbra d7, $53f0e */
            r->d[7] = set_word(r->d[7], 0xFFFFu);
            break;
        }
        r->d[7] = set_word(r->d[7], (uint16_t)(d7w - 1u));
    }

    r->a[7] += 4u;                                  /* 0x053FF2 rts */
    return 0;
}

int Pb_053DB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    int rc;

    switch (entry_pc) {
    case 0x00053DC0u:
        goto L_053DC0; /* impossible test: 0x001FFFFE is ROM (0x0003 != 1) */
    default:
        break;
    }

    push_long(m, r, 0x00053DB6u);                   /* 0x053DB2 bsr.w $53f0a */
    rc = sub_053F0A(m, r);
    if (rc < 0) {
        return rc;
    }

    if (rd16(m, 0x001FFFFEu) == 1u) {               /* 0x053DB6..0x053DBE cmpi.w #$1, $1ffffe.l ; bne.b $53e00 */
L_053DC0:
        rc = draw_tile_053DB2(m, r, 0x0016F298u, 0x00611000u, 0x01A0u, 0x00053DDCu); /* 0x053DC0..0x053DDC */
        if (rc < 0) {
            return rc;
        }
        rc = draw_tile_053DB2(m, r, 0x0016F3BCu, 0x00611780u, 0x01A0u, 0x00053DFCu); /* 0x053DE0..0x053DFC */
        if (rc < 0) {
            return rc;
        }
    }

    rc = draw_tile_053DB2(m, r, 0x0016F3E6u, 0x00612984u, 0x0022u, 0x00053E1Cu); /* 0x053E00..0x053E1C */
    if (rc < 0) {
        return rc;
    }
    rc = draw_tile_053DB2(m, r, 0x0016F3E6u, 0x0061299Cu, 0x0022u, 0x00053E3Cu); /* 0x053E20..0x053E3C */
    if (rc < 0) {
        return rc;
    }
    rc = draw_tile_053DB2(m, r, 0x0016F3E6u, 0x006129B4u, 0x0022u, 0x00053E5Cu); /* 0x053E40..0x053E5C */
    if (rc < 0) {
        return rc;
    }

    if (rd8(m, r->a[5] - 0x0696u) != 0u) {          /* 0x053E60..0x053E64 tst.b -$696(a5) ; beq.b $53ec8 */
        rc = draw_tile_053DB2(m, r, 0x0016F2BAu, 0x00612204u, 0x0021u, 0x00053E82u); /* 0x053E66..0x053E82 */
        if (rc < 0) {
            return rc;
        }
        rc = draw_tile_053DB2(m, r, 0x0016F2BAu, 0x0061221Cu, 0x0021u, 0x00053EA2u); /* 0x053E86..0x053EA2 */
        if (rc < 0) {
            return rc;
        }
        rc = draw_tile_053DB2(m, r, 0x0016F2BAu, 0x00612234u, 0x0021u, 0x00053EC2u); /* 0x053EA6..0x053EC2 */
        if (rc < 0) {
            return rc;
        }
        if (entry_pc != 0u) {
            r->pc = rd32(m, r->a[7]);
        }
        r->a[7] += 4u;                              /* 0x053EC6 rts */
        return 0;
    }

    rc = draw_tile_053DB2(m, r, 0x0016F2BAu, 0x00612210u, 0x0021u, 0x00053EE4u); /* 0x053EC8..0x053EE4 */
    if (rc < 0) {
        return rc;
    }
    rc = draw_tile_053DB2(m, r, 0x0016F2BAu, 0x00612228u, 0x0021u, 0x00053F04u); /* 0x053EE8..0x053F04 */
    if (rc < 0) {
        return rc;
    }
    if (entry_pc != 0u) {
        r->pc = rd32(m, r->a[7]);
    }
    r->a[7] += 4u;                                  /* 0x053F08 rts */
    return 0;
}
