/* ROM 0x08CF74: clear A5+0x2F99/0x2F9A and execute negative-tagged setup
 * opcodes (0..2) from A0 until a non-negative word is reached. */
#include "pb_auto.h"

/* ROM 0x08D03E: initialize scrolling column-strip state at A5+0x2F72..0x2F86. */
static int sub_08D03E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 + 0x2F72u, r->d[0]);                 /* 0x08D03E move.l d0,$2f72(a5) */
    wr32(m, a5 + 0x2F7Eu, r->d[1]);                 /* 0x08D042 move.l d1,$2f7e(a5) */
    wr16(m, a5 + 0x2F86u, (uint16_t)r->d[2]);       /* 0x08D046 move.w d2,$2f86(a5) */
    wr32(m, a5 + 0x2F76u, 0u);                      /* 0x08D04A clr.l $2f76(a5) */
    wr32(m, a5 + 0x2F7Au, 0u);                      /* 0x08D04E clr.l $2f7a(a5) */
    wr16(m, a5 + 0x2F82u, 0u);                      /* 0x08D052 clr.w $2f82(a5) */
    wr16(m, a5 + 0x2F84u, 0x0014u);                 /* 0x08D056 move.w #$14,$2f84(a5) */
    r->a[7] += 4u;                                  /* 0x08D05C rts */
    return 0;
}

/* 0x08D182 (no capture reaches it yet, not counted) */
static int sub_08D182(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x2F96u, (uint16_t)r->d[0]);       /* 0x08D182 move.w d0,$2f96(a5) */
    wr16(m, a5 + 0x2F88u, (uint16_t)r->d[1]);       /* 0x08D186 move.w d1,$2f88(a5) */
    wr32(m, a5 + 0x2F8Au, r->d[2]);                 /* 0x08D18A move.l d2,$2f8a(a5) */
    wr32(m, a5 + 0x2F92u, r->d[3]);                 /* 0x08D18E move.l d3,$2f92(a5) */
    wr32(m, a5 + 0x2F8Eu, 0u);                      /* 0x08D192 clr.l $2f8e(a5) */
    r->a[7] += 4u;                                  /* 0x08D196 rts */
    return 0;
}

/* ROM 0x08CF9C: set two word variables via pointer pair table 0x08CFB8[idx]. */
static int sub_08CF9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint16_t idx;
    uint32_t ptr1, ptr2;

    r->a[7] = save_sp;                              /* 0x08CF9C movem.l a1-a2,-(a7) */
    wr32(m, save_sp + 0u, r->a[1]);
    wr32(m, save_sp + 4u, r->a[2]);

    idx = rd16(m, r->a[0]);                         /* 0x08CFA0 move.w (a0)+,d0 */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], idx);

    ptr2 = rd32(m, 0x08CFB8u + 4u + (uint32_t)((int32_t)(int16_t)idx * 8)); /* 0x08CFA6 */
    ptr1 = rd32(m, 0x08CFB8u + (uint32_t)((int32_t)(int16_t)idx * 8));      /* 0x08CFAA */

    wr16(m, ptr1, rd16(m, r->a[0]));                /* 0x08CFAE move.w (a0)+,(a1) */
    r->a[0] += 2u;
    wr16(m, ptr2, rd16(m, r->a[0]));                /* 0x08CFB0 move.w (a0)+,(a2) */
    r->a[0] += 2u;

    r->a[1] = rd32(m, save_sp + 0u);                /* 0x08CFB2 movem.l (a7)+,a1-a2 */
    r->a[2] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                              /* 0x08CFB6 rts */
    return 0;
}

/* ROM 0x08CFD8: configure scrolling column-strip animation via 0x08D03E and set A5+0x2F99. */
static int sub_08CFD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint16_t idx, d2_w;
    uint32_t d0, d1;

    r->a[7] = save_sp;                              /* 0x08CFD8 movem.l d0-d2,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);

    idx = rd16(m, r->a[0]);                         /* 0x08CFDC move.w (a0)+,d0 */
    r->a[0] += 2u;
    d1 = rd32(m, 0x08CFF8u + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x08CFDE */
    d2_w = rd16(m, r->a[0]);                        /* 0x08CFE6 move.w (a0)+,d2 */
    r->a[0] += 2u;
    d0 = rd32(m, r->a[0]);                          /* 0x08CFE8 move.l (a0)+,d0 */
    r->a[0] += 4u;

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2_w);
    push_long(m, r, 0x08CFEEu);                     /* 0x08CFEA bsr.w $8d03e */
    sub_08D03E(m, r);
    wr8(m, a5 + 0x2F99u, 0xFFu);                    /* 0x08CFEE st.b $2f99(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08CFF2 movem.l (a7)+,d0-d2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x08CFF6 rts */
    return 0;
}

/* 0x08D000 (no capture reaches it yet, not counted) */
static int sub_08D000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint16_t d0_w, d1_w;
    uint32_t d2, d3;

    r->a[7] = save_sp;                              /* 0x08D000 movem.l d0-d3,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);

    d0_w = rd16(m, r->a[0]);                        /* 0x08D004 move.w (a0)+,d0 */
    r->a[0] += 2u;
    d1_w = rd16(m, r->a[0]);                        /* 0x08D006 move.w (a0)+,d1 */
    r->a[0] += 2u;
    d2 = rd32(m, r->a[0]);                          /* 0x08D008 move.l (a0)+,d2 */
    r->a[0] += 4u;
    d3 = rd32(m, r->a[0]);                          /* 0x08D00A move.l (a0)+,d3 */
    r->a[0] += 4u;

    r->d[0] = set_word(r->d[0], d0_w);
    r->d[1] = set_word(r->d[1], d1_w);
    r->d[2] = d2;
    r->d[3] = d3;
    push_long(m, r, 0x08D010u);                     /* 0x08D00C bsr.w $8d182 */
    sub_08D182(m, r);
    wr8(m, a5 + 0x2F9Au, 0xFFu);                    /* 0x08D010 st.b $2f9a(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08D014 movem.l (a7)+,d0-d3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x08D018 rts */
    return 0;
}

int Pb_08CF74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x2F99u, 0x00u);                    /* 0x08CF74 sf.b $2f99(a5) */
    wr8(m, a5 + 0x2F9Au, 0x00u);                    /* 0x08CF78 sf.b $2f9a(a5) */

    while ((int16_t)rd16(m, r->a[0]) < 0) {         /* 0x08CF7C..0x08CF7E tst.w (a0) ; bpl.b $8cf8e */
        uint16_t op;
        uint32_t target;

        r->a[0] += 2u;                              /* 0x08CF80 addq.w #$2,a0 */
        op = rd16(m, r->a[0]);                      /* 0x08CF82 move.w (a0)+,d0 */
        r->a[0] += 2u;
        r->d[0] = set_word(r->d[0], op);

        target = rd32(m, 0x08CF90u + (uint32_t)((int32_t)(int16_t)op * 4)); /* 0x08CF84 */
        push_long(m, r, 0x08CF8Au);
        switch (target) {
        case 0x0008CF9Cu:
            sub_08CF9C(m, r);
            break;
        case 0x0008CFD8u:
            sub_08CFD8(m, r);
            break;
        case 0x0008D000u:
            sub_08D000(m, r);
            break;
        default:
            return -1;
        }
    }

    r->a[7] += 4u;                                  /* 0x08CF8E rts */
    return 0;
}
