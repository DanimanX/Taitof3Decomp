/* ROM 0x050682: task body for screen transition setup (load tilemaps, adjust line/scroll RAM, call 0x04FD3E and 0x04CCD6 palette fade, yield via 0x000A86, then reset transition state and stop/kill/restart tasks). */
#include "kk_auto.h"

/* ROM 0x04CCD6 (inlined up to its first yield at 0x000A86): load palette table for stage A5+0x45AC and yield. */
static int s_04CCD6_to_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2, a3;
    uint16_t d0w, d2w;

    push_long(m, r, r->a[3]);                                      /* 0x04CCD6 movem.l d2-d3/a2-a3, -(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    d0w = rd16(m, r->a[5] + 0x45ACu);                              /* 0x04CCDA move.w $45ac(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a2 = 0x0004CBDCu + (uint32_t)(int32_t)(int16_t)d0w * 8u;       /* 0x04CCDE lea.l $fefc(a16, d0.w*8), a2 (base 0x04CBDC) */
    r->a[2] = a2;
    r->d[2] = 0xFFFFFFFFu;                                         /* 0x04CCE4 moveq #$ff, d2 */
    a3 = a2 + (uint32_t)(int32_t)(int16_t)rd16(m, a2);             /* 0x04CCE6..0x04CCE8 movea.l a2, a3 ; adda.w (a3), a3 */
    r->a[3] = a3;
    r->d[0] = set_word(r->d[0], 0x0E00u);                          /* 0x04CCEA move.w #$e00, d0 */
    push_long(m, r, 0x0004CCF0u);                                  /* 0x04CCEE bsr.b $4cd1a */
    /* 0x04CD1A */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x04CD1A swap d0 */
    d0w = rd16(m, a3);                                             /* 0x04CD1C move.w (a3)+, d0 */
    a3 += 2u;
    r->a[3] = a3;
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {                                        /* 0x04CD1E bmi.b $4cd58 */
        /* 0x04CD58 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x0004CD24u);                                  /* 0x04CD20 jsr $2964.w */
    if (Kk_002964(m, r) < 0) {
        return -1;
    }
    d2w = (uint16_t)r->d[0];                                       /* 0x04CD24 move.w d0, d2 */
    d2w = (uint16_t)(d2w + 1u);                                    /* 0x04CD26 addq.w #$1, d2 */
    d2w = (uint16_t)(d2w >> 5);                                    /* 0x04CD28 lsr.w #$5, d2 */
    d2w = (uint16_t)(d2w - 1u);                                    /* 0x04CD2A subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = set_word(r->d[0], 0x001Fu);                          /* 0x04CD2C move.w #$1f, d0 */
    push_word(m, r, 1u);                                           /* 0x04CD30 move.w #$1, -(a7) */
    push_long(m, r, 0x0004CD38u);                                  /* 0x04CD34 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

static int s_call_task_w(const f3mem_t *m, f3regs_t *r, uint16_t arg, uint32_t ret_pc, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_word(m, r, arg);
    push_long(m, r, ret_pc);
    if (fn(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;
    return 0;
}

static int s_call_task_wl(const f3mem_t *m, f3regs_t *r, uint32_t arg_l, uint16_t arg_w, uint32_t ret_pc, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, arg_l);
    push_word(m, r, arg_w);
    push_long(m, r, ret_pc);
    if (fn(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;
    return 0;
}

int Kk_050682(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a5 = r->a[5];
    uint16_t d0w, d1w;
    uint32_t d0l;

    switch (r->pc) {
    case 0x00050682u: goto L_050682;
    case 0x00050702u: goto L_050702;
    default: return -1;
    }

L_050682:
    push_word(m, r, 0xC464u);                                      /* 0x050682 move.w #$c464, -(a7) */
    push_long(m, r, 0x00611000u);                                  /* 0x050686 pea.l $611000.l */
    push_long(m, r, 0x0010884Eu);                                  /* 0x05068C pea.l $10884e.l */
    push_long(m, r, 0x00050696u);                                  /* 0x050692 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 10u;                                                /* 0x050696 lea.l $a(a7), a7 */

    push_word(m, r, 0xC464u);                                      /* 0x05069A move.w #$c464, -(a7) */
    push_long(m, r, 0x00610FD0u);                                  /* 0x05069E pea.l $610fd0.l */
    push_long(m, r, 0x0010884Eu);                                  /* 0x0506A4 pea.l $10884e.l */
    push_long(m, r, 0x000506AEu);                                  /* 0x0506AA jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 10u;                                                /* 0x0506AE lea.l $a(a7), a7 */

    a0 = 0x0062B000u;                                              /* 0x0506B2 lea.l $62b000.l, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);       /* 0x0506B8 adda.w -$7ef8(a5), a0 */
    d1w = 0x00DFu;                                                 /* 0x0506BC move.w #$df, d1 */
    d0w = (uint16_t)((rd16(m, a0) & 0x3FFFu) | 0x8000u);           /* 0x0506C0..0x0506C6 */
    r->d[0] = set_word(r->d[0], d0w);
    do {
        wr16(m, a0, d0w);                                          /* 0x0506CA move.w d0, (a0)+ */
        a0 += 2u;
        d1w = (uint16_t)(d1w - 1u);                                /* 0x0506CC dbra d1, $506ca */
    } while (d1w != 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1w);

    a0 = 0x00627200u;                                              /* 0x0506D0 lea.l $627200.l, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);       /* 0x0506D6 adda.w -$7ef8(a5), a0 */
    d0w = (uint16_t)(rd16(m, a0) & 0x3FFFu);                       /* 0x0506DA..0x0506DC */
    d1w = d0w;                                                     /* 0x0506E0 move.w d0, d1 */
    d0l = ((uint32_t)d0w << 16) | (uint32_t)d1w;                   /* 0x0506E2..0x0506E4 swap d0 ; move.w d1, d0 */
    r->d[0] = d0l;
    r->d[1] = set_word(r->d[1], d1w);
    wr32(m, a0, d0l); a0 += 4u;                                    /* 0x0506E6 move.l d0, (a0)+ */
    wr32(m, a0, d0l); a0 += 4u;                                    /* 0x0506E8 move.l d0, (a0)+ */
    wr32(m, a0, d0l); a0 += 4u;                                    /* 0x0506EA move.l d0, (a0)+ */
    wr32(m, a0, d0l); a0 += 4u;                                    /* 0x0506EC move.l d0, (a0)+ */
    r->a[0] = a0;

    push_long(m, r, 0x000506F4u);                                  /* 0x0506EE jsr $4fd3e.l */
    if (Kk_04FD3E(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000506FAu);                                  /* 0x0506F4 jsr $4ccd6.l */
    return s_04CCD6_to_yield(m, r);

L_050702:
    r->a[7] += 2u;                                                 /* 0x050702 addq.l #$2, a7 */
    wr16(m, a5 + 0x6158u, 0x7FFFu);                                /* 0x050704 move.w #$7fff, $6158(a5) */
    wr16(m, a5 + 0x6156u, 0u);                                     /* 0x05070A clr.w $6156(a5) */
    wr16(m, a5 + 0x618Au, 0u);                                     /* 0x05070E clr.w $618a(a5) */
    wr16(m, a5 + 0x618Cu, 0xFFFFu);                                /* 0x050712 move.w #$ffff, $618c(a5) */
    wr16(m, a5 + 0x6188u, 0xFFFFu);                                /* 0x050718 move.w #$ffff, $6188(a5) */
    wr8(m, a5 + 0x5EA0u, 0u);                                      /* 0x05071E sf.b $5ea0(a5) */
    wr8(m, a5 + 0x5EA2u, 0u);                                      /* 0x050722 sf.b $5ea2(a5) */
    wr8(m, a5 + 0x5EA1u, 0u);                                      /* 0x050726 sf.b $5ea1(a5) */
    wr8(m, a5 + 0x6176u, 0u);                                      /* 0x05072A sf.b $6176(a5) */
    wr8(m, a5 + 0x6177u, 0u);                                      /* 0x05072E sf.b $6177(a5) */
    if (s_call_task_w(m, r, 0x004Eu, 0x0005073Au, Kk_000C4C) < 0) return -1; /* 0x050732..0x05073A */
    if (s_call_task_w(m, r, 0x000Cu, 0x00050744u, Kk_000C4C) < 0) return -1; /* 0x05073C..0x050744 */
    if (s_call_task_w(m, r, 0x000Du, 0x0005074Eu, Kk_000C4C) < 0) return -1; /* 0x050746..0x05074E */
    if (s_call_task_w(m, r, 0x0057u, 0x00050758u, Kk_000CD2) < 0) return -1; /* 0x050750..0x050758 */
    if (s_call_task_w(m, r, 0x0052u, 0x00050762u, Kk_000CD2) < 0) return -1; /* 0x05075A..0x050762 */
    if (s_call_task_wl(m, r, 0x0004F570u, 0x0053u, 0x00050772u, Kk_000CD2) < 0) return -1; /* 0x050764..0x050772 */
    if (s_call_task_wl(m, r, 0x0004F570u, 0x0054u, 0x00050782u, Kk_000CD2) < 0) return -1; /* 0x050774..0x050782 */
    if (s_call_task_w(m, r, 0x005Au, 0x0005078Cu, Kk_000CD2) < 0) return -1; /* 0x050784..0x05078C */
    if (s_call_task_w(m, r, 0x000Cu, 0x00050796u, Kk_000B98) < 0) return -1; /* 0x05078E..0x050796 */
    if (s_call_task_w(m, r, 0x000Du, 0x000507A0u, Kk_000B98) < 0) return -1; /* 0x050798..0x0507A0 */
    if (s_call_task_w(m, r, 0x0052u, 0x000507AAu, Kk_000B98) < 0) return -1; /* 0x0507A2..0x0507AA */
    if (s_call_task_w(m, r, 0x0057u, 0x0507B4u, Kk_000B98) < 0) return -1;   /* 0x0507AC..0x0507B4 */
    if (s_call_task_w(m, r, 0x005Au, 0x000507BEu, Kk_000B98) < 0) return -1; /* 0x0507B6..0x0507BE */
    r->pc = 0x000507C0u;                                           /* 0x0507C0 rts (EXIT=0507C0) */
    return 0;
}
