/* ROM 0x15C564: object state step entered on the caller's Z flag.  Z clear
 * re-arms the object at state 0x15C7E2 and stages six spawn records (0x11D
 * 0x121 0x123 0x120 0x124 0x126) through 0x00393C, then weighs the tiles
 * (0x15033C) and tail-jumps into 0x003AAC; Z set decrements +0x56 and, only
 * once that counter ran out, stages four records (0x11D 0x123 0x126 0x124),
 * re-arms at 0x15C2D4 and ticks 0x14F2E0 before 0x003AAC. */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

/* 0x15033C: add the object's tile weight (ROM long table 0x783C indexed by
 * +0x5A - 0x101) to the accumulator at (A5-0x842, or A5+0x9A)+0x62, doubled
 * when the 0x15039A probe is negative and again when bit 7 of *(A4+4)+0x10 is
 * set; bit 5 of that byte skips the whole body. */
static void s_15033c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, a1, d0, d1;
    int probe;

    /* 0x15033C movem.l d0/a1,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[0]);
    a0 = rd32(m, a4 + 0x0004u);                     /* 0x150340 movea.l $4(a4),a0 */
    r->a[0] = a0;
    a1 = a5 - 0x0842u;                              /* 0x150344 lea.l -$842(a5),a1 */
    r->a[1] = a1;
    if ((rd8(m, a0 + 0x0010u) & 0x20u) != 0u) {     /* 0x150348 btst.b #$5,$10(a0) */
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x150394 movem.l (a7)+,d0/a1 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->a[7] += 4u;                              /* 0x150398 rts */
        return;
    }
    if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u) {     /* 0x150350 btst.b #$3,$10(a0) */
        a1 = a5 + 0x009Au;                          /* 0x150358 lea.l $9a(a5),a1 */
        r->a[1] = a1;
    }
    a0 = 0x0000783Cu;                               /* 0x15035C lea.l $783c.l,a0 */
    r->a[0] = a0;
    d0 = 0u;                                        /* 0x150362 moveq #0,d0 */
    d0 = set_word(d0, rd16(m, a4 + 0x005Au));       /* 0x150364 move.w $5a(a4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x0101u)); /* 0x150368 subi.w #$101 */
    r->d[0] = d0;
    d1 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x15036C */
    r->d[1] = d1;
    d0 = set_word(d0, rd16(m, a4 + 0x004Au));       /* 0x150370 move.w $4a(a4),d0 */
    r->d[0] = d0;
    push_long(m, r, a0);                            /* 0x150374 movem.l a0,-(a7) */
    push_long(m, r, 0x15037Cu);                     /* 0x150378 bsr.w $15039a */
    (void)Ea_15039A(m, r);
    probe = (r->d[0] != 0u);
    r->a[0] = rd32(m, r->a[7]);                     /* 0x15037C movem.l (a7)+,a0 */
    r->a[7] += 4u;
    if (probe)                                      /* 0x150380 beq.w $150386 */
        r->d[1] = r->d[1] << 1;                     /* 0x150384 asl.l #1,d1 */
    if ((rd8(m, r->a[0] + 0x0010u) & 0x80u) != 0u)  /* 0x150386 btst.b #$7,$10(a0) */
        r->d[1] = r->d[1] << 1;                     /* 0x15038E asl.l #1,d1 */
    wr32(m, r->a[1] + 0x0062u,                       /* 0x150390 add.l d1,$62(a1) */
         rd32(m, r->a[1] + 0x0062u) + r->d[1]);
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x150394 movem.l (a7)+,d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x150398 rts */
}

/* One staged spawn record: -0x60C6 = D3.w, -0x60C4 = D1.w, -0x60C2 = id, then
 * jsr 0x393C (plus the type initialiser its table dispatch reaches). */
static void stage_record(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint16_t id)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[3]);
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, id);
    push_long(m, r, ret);
    if (Ea_00393C(m, r) != 0) ea_callee_bailed = 1;
}

int Ea_15C564(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    uint32_t a4 = r->a[4];
    uint32_t d1, d2, d3;
    /* 0x15C564 is the fall-through of the 0x15C542 driver block (it only got
     * its own entry because MAME executed a PC there), so the bne.w branches on
     * the CCR the caller left - the Z flag of 0x15C55E's btst.b #6,$10(a0).
     * That CCR is part of the entry register file: r->sr.  A capture that
     * records SR without a PC column (F3_SRCOL=1 without F3_EXITPC) is parsed by
     * tests/test_fn.c into r->pc and leaves r->sr 0, so take the CCR from
     * wherever the runner put it. */
    if ((((r->sr != 0u) ? r->sr : r->pc) & 0x4u) != 0u) {
        /* 0x15C568 subq.w #1,$56(a4) ; moveq #0,d0 ; bra $15c58c */
        wr16(m, a4 + 0x0056u, (uint16_t)(rd16(m, a4 + 0x0056u) - 1u));
        r->d[0] = 0u;
        /* 0x15C58C bne.w $15c622 - D0 = 0, so not taken */
        if ((int16_t)rd16(m, a4 + 0x0056u) > 0)     /* 0x15C590 tst.w ; bgt */
            goto txt_14f2e0;
        /* 0x15C598..0x15C5AA: D3 = w[+46], D1 = w[+4A] - (1 + w[*(A4+8)])*4 */
        d3 = set_word(r->d[3], rd16(m, a4 + 0x0046u));
        d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));
        r->a[1] = rd32(m, a4 + 0x0008u);
        d2 = set_word(r->d[2], rd16(m, r->a[1]));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 2));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - (uint16_t)d2));
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        stage_record(m, r, 0x15C5C0u, 0x011Du);     /* 0x15C5B4 */
        stage_record(m, r, 0x15C5D4u, 0x0123u);     /* 0x15C5C8 */
        stage_record(m, r, 0x15C5E8u, 0x0126u);     /* 0x15C5DC */
        stage_record(m, r, 0x15C5FCu, 0x0124u);     /* 0x15C5F0 */
        push_long(m, r, 0x15C602u);                 /* 0x15C5FC jsr $15033c */
        s_15033c(m, r);
        wr32(m, a4 + 0x001Cu, 0x0015C2D4u);         /* 0x15C602 */
        r->a[0] = a4 + 0x0034u;                     /* 0x15C60A lea.l $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);             /* 0x15C60E */
        wr16(m, a4 + 0x0044u, 0u);                  /* 0x15C612 clr.w $44(a4) */
    } else {
        /* 0x15C570: re-arm at 0x15C7E2; D0 = 1 makes 0x15C58C's bne.w taken. */
        wr32(m, a4 + 0x001Cu, 0x0015C7E2u);         /* 0x15C570 */
        r->a[0] = a4 + 0x0034u;                     /* 0x15C578 lea.l $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);             /* 0x15C57C */
        wr16(m, a4 + 0x0044u, 0u);                  /* 0x15C580 clr.w $44(a4) */
        wr16(m, a4 + 0x0056u, 0u);                  /* 0x15C584 move.w #0,$56(a4) */
        r->d[0] = 1u;                               /* 0x15C58A moveq #1,d0 */
        /* 0x15C622 now carries on at 0x15C622: D3, D1 as in the other arm */
        d3 = set_word(r->d[3], rd16(m, a4 + 0x0046u));
        d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));
        r->a[1] = rd32(m, a4 + 0x0008u);
        d2 = set_word(r->d[2], rd16(m, r->a[1]));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 2));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - (uint16_t)d2));
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        stage_record(m, r, 0x15C64Au, 0x011Du);     /* 0x15C63E */
        stage_record(m, r, 0x15C65Eu, 0x0121u);     /* 0x15C652 */
        stage_record(m, r, 0x15C672u, 0x0123u);     /* 0x15C666 */
        stage_record(m, r, 0x15C686u, 0x0120u);     /* 0x15C67A */
        stage_record(m, r, 0x15C69Au, 0x0124u);     /* 0x15C68E */
        stage_record(m, r, 0x15C6AEu, 0x0126u);     /* 0x15C6A2 */
        push_long(m, r, 0x15C6B4u);                 /* 0x15C6AE jsr $15033c */
        s_15033c(m, r);
        { int ea_rc = (Ea_003AAC(m, r)); return ea_callee_bailed ? -1 : ea_rc; }                     /* 0x15C6B4 jmp $3aac.l */
    }

txt_14f2e0:
    push_long(m, r, 0x15C61Cu);                     /* 0x15C616 jsr $14f2e0 */
    (void)Ea_14F2E0(m, r);
    { int ea_rc = (Ea_003AAC(m, r)); return ea_callee_bailed ? -1 : ea_rc; }                         /* 0x15C61C jmp $3aac.l */
}
