/* ROM 0x1373CE: per-frame wrapper - runs 0x138376, then the two scroll-record
 * advance blocks of 0x1383A0, then 0x137368 (velocity integration) and
 * 0x138176. No register is saved; the final state is whatever the callees
 * leave, with rts popping the caller's PC.
 *
 *   1373CE  bsr.w 0x138376
 *   1373D2  bsr.w 0x1383A0   (inlined here as ea_1383A0)
 *   1373D6  bsr.b 0x137368
 *   1373D8  bsr.w 0x138176
 *   1373DC  rts
 */
#include "ea_auto.h"

/* 0x1383A0: advance the two scroll records at A4 while the matching bit of the
 * byte at A5-0x6105 is set and its enable word (A5-0x842 / A5+0x9A) is
 * negative. Each record decrements its countdown; on expiry it reloads three
 * words from the 0x13840E lookup and bumps its index. Clobbers D0-D3 only. */
static void ea_1383A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v;
    int16_t s;

    /* 0x1383A0 btst.b #$0,-$6105(a5) ; 0x1383A6 beq.w $1383d6 */
    if ((rd8(m, r->a[5] - 0x6105u) & 0x01u) != 0u) {
        /* 0x1383AA tst.w -$842(a5) ; 0x1383AE bge.w $1383d6 */
        if ((int16_t)rd16(m, r->a[5] - 0x0842u) < 0) {
            /* 0x1383B2 subq.w #1,$38(a4) ; 0x1383B6 bgt.w $1383d6 */
            s = (int16_t)(rd16(m, a4 + 0x0038u) - 1u);
            wr16(m, a4 + 0x0038u, (uint16_t)s);
            if (s <= 0) {
                /* 0x1383BA move.w -$7f4(a5),d1 */
                v = rd16(m, r->a[5] - 0x07F4u);
                r->d[1] = (r->d[1] & 0xFFFF0000u) | v;
                /* 0x1383BE move.w $34(a4),d0 */
                v = rd16(m, a4 + 0x0034u);
                r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
                /* 0x1383C2 bsr.w $13840e */
                push_long(m, r, 0x001383C6u);
                (void)Ea_13840E(m, r);
                /* 0x1383C6 addq.w #1,$34(a4) */
                wr16(m, a4 + 0x0034u, (uint16_t)(rd16(m, a4 + 0x0034u) + 1u));
                /* 0x1383CA move.w d1,$36(a4) */
                wr16(m, a4 + 0x0036u, (uint16_t)r->d[1]);
                /* 0x1383CE move.w d2,$38(a4) */
                wr16(m, a4 + 0x0038u, (uint16_t)r->d[2]);
                /* 0x1383D2 add.w d3,$32(a4) */
                wr16(m, a4 + 0x0032u,
                     (uint16_t)(rd16(m, a4 + 0x0032u) + (uint16_t)r->d[3]));
            }
        }
    }

    /* 0x1383D6 btst.b #$1,-$6105(a5) ; 0x1383DC beq.w $13840c */
    if ((rd8(m, r->a[5] - 0x6105u) & 0x02u) != 0u) {
        /* 0x1383E0 tst.w $9a(a5) ; 0x1383E4 bge.w $13840c */
        if ((int16_t)rd16(m, r->a[5] + 0x009Au) < 0) {
            /* 0x1383E8 subq.w #1,$42(a4) ; 0x1383EC bgt.w $13840c */
            s = (int16_t)(rd16(m, a4 + 0x0042u) - 1u);
            wr16(m, a4 + 0x0042u, (uint16_t)s);
            if (s <= 0) {
                /* 0x1383F0 move.w $e8(a5),d1 */
                v = rd16(m, r->a[5] + 0x00E8u);
                r->d[1] = (r->d[1] & 0xFFFF0000u) | v;
                /* 0x1383F4 move.w $3e(a4),d0 */
                v = rd16(m, a4 + 0x003Eu);
                r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
                /* 0x1383F8 bsr.w $13840e */
                push_long(m, r, 0x001383FCu);
                (void)Ea_13840E(m, r);
                /* 0x1383FC addq.w #1,$3e(a4) */
                wr16(m, a4 + 0x003Eu, (uint16_t)(rd16(m, a4 + 0x003Eu) + 1u));
                /* 0x138400 move.w d1,$40(a4) */
                wr16(m, a4 + 0x0040u, (uint16_t)r->d[1]);
                /* 0x138404 move.w d2,$42(a4) */
                wr16(m, a4 + 0x0042u, (uint16_t)r->d[2]);
                /* 0x138408 add.w d3,$3c(a4) */
                wr16(m, a4 + 0x003Cu,
                     (uint16_t)(rd16(m, a4 + 0x003Cu) + (uint16_t)r->d[3]));
            }
        }
    }
    /* 0x13840C rts */
}

int Ea_1373CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x001373D2u);                      /* 0x1373CE bsr.w $138376 */
    (void)Ea_138376(m, r);

    push_long(m, r, 0x001373D6u);                      /* 0x1373D2 bsr.w $1383a0 */
    ea_1383A0(m, r);

    push_long(m, r, 0x001373D8u);                      /* 0x1373D6 bsr.b $137368 */
    (void)Ea_137368(m, r);

    push_long(m, r, 0x001373DCu);                      /* 0x1373D8 bsr.w $138176 */
    (void)Ea_138176(m, r);

    r->a[7] = sp + 4u;                                 /* 0x1373DC rts */
    return 0;
}
