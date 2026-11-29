/* ROM 0x1373BC: per-object update - bump the two A5 counters and A4+0xC, then
 * run the 0x1373CE chain (animation step 0x138376, backdrop layer 0x1383A0,
 * velocity integrate 0x137368, explosion sprite 0x138176):
 *
 *   1373BC  addq.w #1,$1c0c(a5) ; addq.w #1,-$7f06(a5) ; addq.w #1,$c(a4)
 *   1373C8  bsr.w $1373ce ; 1373CC rts
 *   1373CE  bsr.w $138376 ; bsr.w $1383a0 ; bsr.b $137368 ; bsr.w $138176 ; rts
 *
 * Only the three counters and whatever the callees touch change; the routine
 * itself leaves every register under the callees' control.
 */
#include "ea_auto.h"

/* ROM 0x1383A0: per-player backdrop layer (bit 0 -> A5-0x842 gate, A4+0x32..,
 * bit 1 -> A5+0x9A gate, A4+0x3C..): while the frame countdown expires, look
 * one word up in the 0x13840E three-axis table and re-arm the record. */
static int s_1383a0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t v;

    /* 0x1383A0 btst.b #0,-$6105(a5) ; 0x1383A6 beq.w $1383D6 */
    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u) {
        /* 0x1383AA tst.w -$842(a5) ; 0x1383AE bge.w $1383D6 */
        if ((int16_t)rd16(m, a5 - 0x0842u) < 0) {
            /* 0x1383B2 subq.w #1,$38(a4) ; 0x1383B6 bgt.w $1383D6 */
            v = (uint16_t)(rd16(m, a4 + 0x0038u) - 1u);
            wr16(m, a4 + 0x0038u, v);
            if ((int16_t)v <= 0) {
                r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x07F4u)); /* 0x1383BA */
                r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0034u)); /* 0x1383BE */
                push_long(m, r, 0x001383C6u);                       /* 0x1383C2 bsr.w $13840e */
                (void)Ea_13840E(m, r);
                v = (uint16_t)(rd16(m, a4 + 0x0034u) + 1u);         /* 0x1383C6 */
                wr16(m, a4 + 0x0034u, v);
                wr16(m, a4 + 0x0036u, (uint16_t)r->d[1]);           /* 0x1383CA */
                wr16(m, a4 + 0x0038u, (uint16_t)r->d[2]);           /* 0x1383CE */
                v = (uint16_t)(rd16(m, a4 + 0x0032u) + (uint16_t)r->d[3]); /* 0x1383D2 add.w d3,$32(a4) */
                wr16(m, a4 + 0x0032u, v);
            }
        }
    }

    /* 0x1383D6 btst.b #1,-$6105(a5) ; 0x1383DC beq.w $13840C */
    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u) {
        /* 0x1383E0 tst.w $9a(a5) ; 0x1383E4 bge.w $13840C */
        if ((int16_t)rd16(m, a5 + 0x009Au) < 0) {
            /* 0x1383E8 subq.w #1,$42(a4) ; 0x1383EC bgt.w $13840C */
            v = (uint16_t)(rd16(m, a4 + 0x0042u) - 1u);
            wr16(m, a4 + 0x0042u, v);
            if ((int16_t)v <= 0) {
                r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x00E8u)); /* 0x1383F0 */
                r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x003Eu)); /* 0x1383F4 */
                push_long(m, r, 0x001383FCu);                       /* 0x1383F8 bsr.w $13840e */
                (void)Ea_13840E(m, r);
                v = (uint16_t)(rd16(m, a4 + 0x003Eu) + 1u);         /* 0x1383FC */
                wr16(m, a4 + 0x003Eu, v);
                wr16(m, a4 + 0x0040u, (uint16_t)r->d[1]);           /* 0x138400 */
                wr16(m, a4 + 0x0042u, (uint16_t)r->d[2]);           /* 0x138404 */
                v = (uint16_t)(rd16(m, a4 + 0x003Cu) + (uint16_t)r->d[3]); /* 0x138408 add.w d3,$3c(a4) */
                wr16(m, a4 + 0x003Cu, v);
            }
        }
    }

    r->a[7] = sp + 4u;                                  /* 0x13840C rts */
    return 0;
}

/* ROM 0x1373CE: the four-step object update chain. */
static int s_1373ce(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x001373D2u);                       /* 0x1373CE bsr.w $138376 */
    (void)Ea_138376(m, r);

    push_long(m, r, 0x001373D6u);                       /* 0x1373D2 bsr.w $1383a0 */
    (void)s_1383a0(m, r);

    push_long(m, r, 0x001373D8u);                       /* 0x1373D6 bsr.b $137368 */
    (void)Ea_137368(m, r);

    push_long(m, r, 0x001373DCu);                       /* 0x1373D8 bsr.w $138176 */
    (void)Ea_138176(m, r);

    r->a[7] = sp + 4u;                                  /* 0x1373DC rts */
    return 0;
}

int Ea_1373BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t v;

    v = (uint16_t)(rd16(m, a5 + 0x1C0Cu) + 1u);         /* 0x1373BC addq.w #1,$1c0c(a5) */
    wr16(m, a5 + 0x1C0Cu, v);
    v = (uint16_t)(rd16(m, a5 - 0x7F06u) + 1u);         /* 0x1373C0 addq.w #1,-$7f06(a5) */
    wr16(m, a5 - 0x7F06u, v);
    v = (uint16_t)(rd16(m, a4 + 0x000Cu) + 1u);         /* 0x1373C4 addq.w #1,$c(a4) */
    wr16(m, a4 + 0x000Cu, v);

    push_long(m, r, 0x001373CCu);                       /* 0x1373C8 bsr.w $1373ce */
    (void)s_1373ce(m, r);

    r->a[7] = sp + 4u;                                  /* 0x1373CC rts */
    return 0;
}
