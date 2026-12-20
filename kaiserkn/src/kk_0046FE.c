/* ROM 0x0046FE: clear transition scroll bar/overlay, reset player timer fields, and invoke 0x00532C across task frames. */
#include "kk_auto.h"

static int yield_0046FE(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x00532C: set transition flags, draw overlay via Kk_003E3C, and yield one frame. */
static int sKk_00532C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x13CCu, 0xFFu);                                   /* 0x00532C st.b $13cc(a5) */
    wr8(m, a5 + 0x13CEu, 0xFFu);                                   /* 0x005330 st.b $13ce(a5) */
    wr8(m, a5 + 0x13CFu, 0x00u);                                   /* 0x005334 sf.b $13cf(a5) */
    r->d[0] = set_word(r->d[0], 0x1383u);                          /* 0x005338 move.w #$1383,d0 */
    r->d[2] = set_word(r->d[2], 0x00A0u);                          /* 0x00533C move.w #$a0,d2 */
    r->d[3] = 0x00000018u;                                         /* 0x005340 moveq #$18,d3 */
    r->d[4] = 0x000000FFu;                                         /* 0x005342 move.l #$ff,d4 */
    r->d[5] = set_word(r->d[5], 0x034Au);                          /* 0x005348 move.w #$34a,d5 */
    push_long(m, r, 0x00005350u);                                  /* 0x00534C jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0)
        return -1;
    return yield_0046FE(m, r, 0x0001u, 0x00005358u);               /* 0x005350..0x005354 */
}

int Kk_0046FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;
    uint32_t a0;

    switch (r->pc) {
    case 0x0046FEu: goto L_0046FE;
    case 0x004744u: goto L_004744;
    default: return -1;
    }

L_0046FE:
    r->a[7] += 2u;                                                 /* 0x0046FE addq.l #$2,a7 */
    push_long(m, r, 0x0000531Cu);                                  /* 0x004700 move.l #$531c,-(a7) */
    push_word(m, r, 0x0003u);                                      /* 0x004706 move.w #$3,-(a7) */
    push_long(m, r, 0x0000470Eu);                                  /* 0x00470A jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                 /* 0x00470E addq.l #$6,a7 */
    push_long(m, r, 0x00004714u);                                  /* 0x004710 jsr $5226(pc) */
    if (Kk_005226(m, r) < 0)
        return -1;
    a0 = 0x00626200u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x004714..0x00471A */
    d0w = 0x00DFu;                                                 /* 0x00471E move.w #$df,d0 */
    d1w = 0x00F0u;                                                 /* 0x004722 move.w #$f0,d1 */
    for (;;) {
        wr16(m, a0, d1w);                                          /* 0x004726 move.w d1,(a0)+ */
        a0 += 2u;
        d0w = (uint16_t)(d0w - 1u);                                /* 0x004728 dbra d0,$4726 */
        if (d0w == 0xFFFFu)
            break;
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    wr16(m, a5 + 0x31CCu + 0xE4u, 0u);                             /* 0x00472C..0x004730 */
    r->a[0] = a5 + 0x33CCu;                                        /* 0x004734 lea.l $33cc(a5),a0 */
    wr16(m, r->a[0] + 0xE4u, 0u);                                  /* 0x004738 clr.w $e4(a0) */
    return yield_0046FE(m, r, 0x0001u, 0x00004744u);               /* 0x00473C..0x004740 */

L_004744:
    r->a[7] += 2u;                                                 /* 0x004744 addq.l #$2,a7 */
    push_long(m, r, 0x0000474Au);                                  /* 0x004746 jsr $532c(pc) */
    return sKk_00532C(m, r);
}
