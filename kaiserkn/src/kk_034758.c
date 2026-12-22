/* ROM 0x034758: set the defensive input and poll the opponent's state and range. */
#include "kk_auto.h"

/* ROM 0x000A86: save the current task and resume the next runnable task.
 * The captured scheduler path resumes this same stack via the next slot. */
static int resume_task(const f3mem_t *m, f3regs_t *r)
{
    for (unsigned i = 7; i > 0; --i)         /* 0x000A86 movem.l d0-d7/a0-a6,-(sp) */
        push_long(m, r, r->a[i - 1]);
    for (unsigned i = 8; i > 0; --i)
        push_long(m, r, r->d[i - 1]);
    uint32_t saved_sp = r->a[7];
    uint32_t slot = rd32(m, 0x40E162u);      /* 0x000A8A */
    wr32(m, slot, saved_sp);                 /* 0x000A90 */
    if (rd8(m, r->a[5] - 0x1E92u))         /* 0x000A92, 0x000A96 */
        return -1;                          /* 0x000AFE (no capture reaches it yet, not counted) */
    for (;;) {
        slot += 0x1FEu;                     /* 0x000A9A */
        if (slot >= 0x40E162u)              /* 0x000A9E, 0x000AA4 */
            return -1;                      /* 0x000AA6 (no capture reaches it yet, not counted) */
        uint16_t flags = rd16(m, slot);     /* 0x000A52 */
        slot += 2u;
        if (!(flags & 0x8000u))             /* 0x000A54 */
            continue;
        uint32_t next_sp = rd32(m, slot);    /* 0x000A58 */
        if (flags != 0xFFFFu)               /* 0x000A5A, 0x000A5C */
            return -1;                      /* 0x000A72 (no capture reaches it yet, not counted) */
        uint16_t wait = (uint16_t)(rd16(m, next_sp + 0x40u) - 1u);
        wr16(m, next_sp + 0x40u, wait);      /* 0x000A5E */
        if (wait)                          /* 0x000A62 */
            continue;
        if (next_sp != saved_sp)
            return -1;                      /* The resumed task has a different continuation. */
        wr32(m, 0x40E162u, slot);           /* 0x000A66 */
        r->a[7] = next_sp + 60u;            /* 0x000A6C movem restores the saved registers */
        r->a[7] += 4u;                     /* 0x000A70 rts */
        return 0;
    }
}

/* ROM 0x02A8A2: run a fighter update and compute relative X and Y. */
static int poll_fighters(const f3mem_t *m, f3regs_t *r)
{
    do {
        push_word(m, r, 1u);                 /* 0x02A8A2 */
        push_long(m, r, 0x02A8AAu);         /* 0x02A8A6 */
        if (resume_task(m, r) != 0)
            return -1;
        r->a[7] += 2u;                     /* 0x02A8AA */
        uint32_t update = rd32(m, r->a[2] + 0x104u);
        push_long(m, r, 0x02A8B2u);         /* 0x02A8AC */
        if (update != 0x02A770u || Kk_02A770(m, r) != 0)
            return -1;
        push_long(m, r, 0x02A8B6u);         /* 0x02A8B2 */
        if (Kk_02A618(m, r) != 0)
            return -1;
        uint32_t a2 = r->a[2], a3 = r->a[3];
        r->d[7] = rd32(m, a2);             /* 0x02A8B6 */
        r->d[6] = rd32(m, a3);             /* 0x02A8BA */
        if (!(r->d[6] & 0x400u) && (r->d[7] & 0x1000u))
            return -1;                     /* 0x02A83C (no capture reaches it yet, not counted) */
        if (r->d[7] & 0x40000u)
            return -1;                     /* 0x02A7C4 / 0x02A7EE (no capture reaches them yet, not counted) */
        uint16_t dx = (uint16_t)(rd16(m, a3 + 4u) - rd16(m, a2 + 4u)); /* 0x02A8DE, 0x02A8E2 */
        if (rd8(m, a2 + 0xCu) & 1u)        /* 0x02A8E6, 0x02A8EC */
            dx = (uint16_t)-dx;             /* 0x02A8EE */
        r->d[2] = set_word(r->d[2], dx);
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a3 + 8u) - rd16(m, a2 + 8u))); /* 0x02A8F0, 0x02A8F4 */
    } while (r->d[7] & 0x10u);              /* 0x02A8F8, 0x02A8FC */
    r->d[0] = UINT32_MAX;                   /* 0x02A8FE */
    r->a[7] += 4u;                         /* 0x02A900 */
    return 0;
}

/* ROM 0x033A20: test for opponent states 6, 7, and 8. */
static int opponent_recovering(const f3mem_t *m, f3regs_t *r)
{
    uint16_t state = rd16(m, r->a[3] + 0x5Cu);
    r->a[7] += 4u;                         /* 0x033A38 */
    return state == 6u || state == 7u || state == 8u; /* 0x033A20, 0x033A2A, 0x033A32 */
}

static int entry_034758(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[2] + 0x134u, r->a[0]);      /* 0x034758 */
    do {
        push_long(m, r, 0x034762u);          /* 0x03475C */
        if (Kk_02A770(m, r) != 0)
            return -1;
        wr16(m, r->a[2] + 0x58u, 0u);        /* 0x034762 */
        push_long(m, r, 0x03476Cu);          /* 0x034766 */
        if (poll_fighters(m, r) != 0)
            return -1;
        uint16_t state = rd16(m, r->a[3] + 0x5Cu);
        if (rd16(m, r->a[3] + 0x5Au) == 0x37u || state == 0xBu) /* 0x03476C, 0x034772, 0x034780, 0x034786 */
            return -1;                      /* 0x035B8C (no capture reaches it yet, not counted) */
        if (state == 6u)                    /* 0x034776, 0x03477C */
            return -1;                      /* 0x034FC6 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x034790u);          /* 0x03478A */
        if (opponent_recovering(m, r) || !(r->d[6] & 0x80000000u)) /* 0x034790, 0x034792, 0x034796 */
            break;
        if (!(rd32(m, r->a[3] + 0x3Cu) & 0x80000000u)) /* 0x034798, 0x03479C */
            continue;
        r->a[0] = rd32(m, r->a[2] + 0x134u); /* 0x03479E */
        if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u) || /* 0x0347A2, 0x0347A6 */
            (uint16_t)r->d[3] > rd16(m, r->a[0] + 4u))    /* 0x0347A8, 0x0347AC */
            continue;
        r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));    /* 0x0347AE, 0x0347B0 */
        return -1;                                      /* 0x02A96A (no capture reaches it yet, not counted) */
    } while (1);
    r->a[7] += 4u;                         /* 0x0347B8 */
    return 0;
}

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x033A20: Z set when the opponent state A3+0x5C is 6, 7 or 8. */
static int s_033A20(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, r->a[3] + 0x5Cu);
    r->a[7] += 4u;                                                 /* 0x033A38 rts */
    return st == 6u || st == 7u || st == 8u;                       /* 0x033A20..0x033A32 */
}

int Kk_034758(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03476Cu: goto L_03476C;
    case 0x0347CCu: goto L_0347CC;
    case 0x03481Cu: goto L_03481C;   /* other entry of this span */
    case 0x034900u: goto L_034900;   /* other entry of this span */
    case 0x0347B8u: goto L_0347B8;
    case 0x0347FAu: goto L_0347FA;
    default: return entry_034758(m, r);
    }

L_03475C:
    push_long(m, r, 0x034762u);                                        /* 0x03475C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x034762 clr.w $58(a2) */
    push_long(m, r, 0x03476Cu);                                        /* 0x034766 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03476C:
    if (rd16(m, r->a[3] + 0x5Au) == 0x37u) return leave(r, 0x035B8Cu); /* 0x03476C cmpi.w #$37, $5a(a3); 0x034772 beq.w $35b8c */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x034FC6u);    /* 0x034776 cmpi.w #$6, $5c(a3); 0x03477C beq.w $34fc6 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x035B8Cu);  /* 0x034780 cmpi.w #$b, $5c(a3); 0x034786 beq.w $35b8c */
    push_long(m, r, 0x034790u);                                        /* 0x03478A jsr $33a20.l */
    if (!s_033A20(m, r)) {                                             /* 0x034790 beq.b $347b8 */
        if ((r->d[6] & 0x80000000u) != 0u) {                           /* 0x034792 btst.b #$1f, d6; 0x034796 beq.b $347b8 */
            if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_03475C; /* 0x034798 tst.l $3c(a3); 0x03479C bpl.b $3475c */
            r->a[0] = rd32(m, r->a[2] + 0x134u);                       /* 0x03479E movea.l $134(a2), a0 */
            if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) goto L_03475C; /* 0x0347A2 cmp.w $2(a0), d2; 0x0347A6 bhi.b $3475c */
            if ((uint16_t)r->d[3] > rd16(m, r->a[0] + 4u)) goto L_03475C; /* 0x0347A8 cmp.w $4(a0), d3; 0x0347AC bhi.b $3475c */
            r->d[0] = set_word(r->d[0], 0u);                           /* 0x0347AE clr.w d0 */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));             /* 0x0347B0 move.w (a0), d0 */
            push_long(m, r, 0x0347B8u);                                /* 0x0347B2 jsr $2a96a.l */
            r->pc = 0x02A96Au;
            if (Kk_02A96A(m, r) < 0) return -1;
            if (r->pc == 0x000A86u) return 0;
            r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
        }
    }
L_0347B8:
    return rts(m, r);                                                  /* 0x0347B8 rts */
L_0347C2:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0347C2 clr.w $58(a2) */
    push_long(m, r, 0x0347CCu);                                        /* 0x0347C6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0347CC:
    push_long(m, r, 0x0347D2u);                                        /* 0x0347CC jsr $33a20.l */
    if (!s_033A20(m, r)) {                                             /* 0x0347D2 beq.b $347fa */
        if ((r->d[6] & 0x80000000u) != 0u) {                           /* 0x0347D4 btst.b #$1f, d6; 0x0347D8 beq.b $347fa */
            r->a[1] = rd32(m, r->a[2] + 0x12Eu);                       /* 0x0347DA movea.l $12e(a2), a1 */
            if ((int16_t)r->d[2] > (int16_t)rd16(m, r->a[1] + 2u)) goto L_0347C2; /* 0x0347DE cmp.w $2(a1), d2; 0x0347E2 bgt.b $347c2 */
            r->d[0] = set_word(r->d[0], 0u);                           /* 0x0347E4 clr.w d0 */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));             /* 0x0347E6 move.w (a1), d0 */
            r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);               /* 0x0347E8 swap d0 */
            r->a[0] = rd32(m, r->a[2] + 0x134u);                       /* 0x0347EA movea.l $134(a2), a0 */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));             /* 0x0347EE move.w (a0), d0 */
            r->d[1] = rd32(m, r->a[0] + 2u);                           /* 0x0347F0 move.l $2(a0), d1 */
            push_long(m, r, 0x0347FAu);                                /* 0x0347F4 jsr $2aa50.l */
            r->pc = 0x02AA50u;
            if (Kk_02AA50(m, r) < 0) return -1;
            if (r->pc == 0x000A86u) return 0;
            r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
        }
    }
L_0347FA:
    return rts(m, r);                                                  /* 0x0347FA rts */
L_03481C:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x03481C clr.w $138(a2) */
    r->a[0] = 0x034828u;                                               /* 0x034820 lea.l $34828(pc), a0 */
    /* DATA 0x034828-0x0348FF: table read by 0x0341F4: 6 weight entries of 16 words + jump target (last one all 0x00FF); 0x034900 is code again */
    return leave(r, 0x0341F4u);                                        /* 0x034824 bra.w $341f4 */
L_034900:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x034900 clr.w $138(a2) */
    push_long(m, r, 0x03490Au);                                        /* 0x034904 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x03490A bmi.w $34918 */
        wr16(m, r->a[2] + 0x13Au, 0x60u);                              /* 0x03490E move.w #$60, $13a(a2) */
        return leave(r, 0x0337C8u);                                    /* 0x034914 bra.w $337c8 */
    }
    if ((uint16_t)r->d[2] >= 0x6Cu) {                                  /* 0x034918 cmpi.w #$6c, d2; 0x03491C bcs.b $34926 */
        if ((uint16_t)r->d[2] < 0xA0u) goto L_03492E;                  /* 0x03491E cmpi.w #$a0, d2; 0x034922 bcs.b $3492e */
        goto L_034936;                                                 /* 0x034924 bra.b $34936 */
    }
    r->a[0] = 0x03493Eu;                                               /* 0x034926 lea.l $3493e(pc), a0 */
    /* DATA 0x03493E-0x034A39: table read by 0x0341F4: 7 entries of 16 words + jump target; the next table starts at 0x034A3A */
    return leave(r, 0x0341F4u);                                        /* 0x03492A bra.w $341f4 */
L_03492E:
    r->a[0] = 0x034A3Au;                                               /* 0x03492E lea.l $34a3a(pc), a0 */
    return leave(r, 0x0341F4u);                                        /* 0x034932 bra.w $341f4 */
L_034936:
    r->a[0] = 0x034AEEu;                                               /* 0x034936 lea.l $34aee(pc), a0 */
    return leave(r, 0x0341F4u);                                        /* 0x03493A bra.w $341f4 */
}
