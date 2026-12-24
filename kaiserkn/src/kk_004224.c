/* ROM 0x004224: task segment; pre-fight/title-screen wait task (0x004224 entry, 0x00425C input-wait loop, 0x0042A0 post-wait setup).
 * 0x0042CC / 0x0042D4: where the screen set-up tasks 0x03F906 / 0x03F64E return to after their own yields.
 * Exits: r->pc = 0x000A86 (yield), 0x00434A or 0x0043A4 (start of the match). */
#include "kk_auto.h"

typedef int (*routine_t)(const f3mem_t *, f3regs_t *);

static int call(const f3mem_t *m, f3regs_t *r, uint32_t next, routine_t routine)
{
    push_long(m, r, next);
    return routine(m, r);
}

static int call_word(const f3mem_t *m, f3regs_t *r, uint16_t arg, uint32_t next, routine_t routine)
{
    push_word(m, r, arg);
    if (call(m, r, next, routine) < 0) return -1;
    r->a[7] += 2u;
    return 0;
}

int Kk_004224(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint32_t a0, a1;

    switch (r->pc) {
    case 0x004234u: goto L_004234;
    case 0x004244u: goto L_004244;
    case 0x004224u:
        goto L_004224;
    case 0x00426Au:
        d0w = (uint16_t)r->d[0];
        goto L_00426A;
    case 0x00425Cu:
        goto L_00425C;
    case 0x0042A0u:
        goto L_0042A0;
    case 0x0042CCu:
        goto L_0042DA;                                             /* 0x0042CC bra.b $42da */
    case 0x0042D4u:
        goto L_0042D4;
    default:
        return -1;
    }

L_004224:
    if (call(m, r, 0x004228u, Kk_005016) < 0) return -1;           /* 0x004224 jsr $5016(pc) */
    if (rd8(m, a5 + 0x13CBu) == 0u) {                              /* 0x004228, 0x00422C */
        if (call(m, r, 0x004234u, Kk_029792) < 0) return -1;       /* 0x00422E jsr $29792.l */
    }
L_004234:
    wr8(m, a5 + 0x1398u, 1u);                                      /* 0x004234 move.b #$1,$1398(a5) */
    wr8(m, a5 + 0x13CEu, 0u);                                      /* 0x00423A sf.b $13ce(a5) */
    {
        int rc = call(m, r, 0x004244u, Kk_00282E);                 /* 0x00423E jsr $282e.l */
        if (rc < 0) return -1;
        if (rc != 0) return 0;                                     /* it yielded: DMA queue full */
    }
L_004244:
    if (rd16(m, a5 - 0x1E8Cu) != 0u)                               /* 0x004244 tst.w -$1e8c(a5) */
        goto L_00428C;                                             /* 0x004248 bne.b $428c */
    if (call_word(m, r, 2u, 0x004252u, Kk_000C4C) < 0) return -1;  /* 0x00424A, 0x00424E, 0x004252 */

L_004254:
    push_word(m, r, 1u);                                           /* 0x004254 move.w #$1,-(a7) */
    push_long(m, r, 0x0000425Cu);                                  /* 0x004258 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00425C:
    r->a[7] += 2u;                                                 /* 0x00425C addq.l #$2,a7 */
    d0w = 0u;                                                      /* 0x00425E moveq #$0,d0 */
    r->d[0] = 0u;
    if (rd16(m, 0x1FFFFEu) == 2u) {                                /* 0x004260..0x004268 cmpi.w #$2,$1ffffe.l ; bne.b $427a */
        /* The game never gets here: the region word is 3 in this ROM set (captured by entering at 0x00426A). */
L_00426A:
        d0w |= rd16(m, a5 - 0x1E68u);                              /* 0x00426A or.w -$1e68(a5),d0 */
        d0w |= rd16(m, a5 - 0x1E66u);                              /* 0x00426E or.w -$1e66(a5),d0 */
        d0w |= rd16(m, a5 - 0x1E64u);                              /* 0x004272 or.w -$1e64(a5),d0 */
        d0w |= rd16(m, a5 - 0x1E62u);                              /* 0x004276 or.w -$1e62(a5),d0 */
    }
    d0w |= rd16(m, a5 - 0x1E8Cu);                                  /* 0x00427A or.w -$1e8c(a5),d0 */
    d0w |= rd16(m, a5 - 0x1E8Au);                                  /* 0x00427E or.w -$1e8a(a5),d0 */
    d0w |= rd16(m, a5 - 0x1E88u);                                  /* 0x004282 or.w -$1e88(a5),d0 */
    d0w |= rd16(m, a5 - 0x1E86u);                                  /* 0x004286 or.w -$1e86(a5),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x00428A beq.b $4254 */
        goto L_004254;
    }

L_00428C:
    wr8(m, a5 + 0x1398u, 0xFFu);                                   /* 0x00428C st.b $1398(a5) */
    wr8(m, a5 + 0x30C1u, 0xFFu);                                   /* 0x004290 st.b $30c1(a5) */
    if (call(m, r, 0x004298u, Kk_000D0C) < 0) return -1;           /* 0x004294 jsr $d0c.w: stop the other tasks */
    push_word(m, r, 1u);                                           /* 0x004298 move.w #$1,-(a7) */
    push_long(m, r, 0x0042A0u);                                    /* 0x00429C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0042A0:
    r->a[7] += 2u;                                                 /* 0x0042A0 addq.l #$2,a7 */
    if (call_word(m, r, 0x47u, 0x0042AAu, Kk_000CD2) < 0) return -1; /* 0x0042A2, 0x0042A6, 0x0042AA */
    wr16(m, a5 + 0x13A6u, 1u);                                     /* 0x0042AC move.w #$1,$13a6(a5) */
    wr8(m, a5 + 0x13C9u, 0u);                                      /* 0x0042B2 sf.b $13c9(a5) */
    wr8(m, a5 + 0x13CAu, 0u);                                      /* 0x0042B6 sf.b $13ca(a5) */
    if (call(m, r, 0x0042C0u, Kk_096F9E) < 0) return -1;           /* 0x0042BA jsr $96f9e.l */
    if (rd8(m, a5 + 0x13CBu) == 0u) {                              /* 0x0042C0, 0x0042C4 */
        r->pc = 0x03F906u;                                         /* both screens yield before they return */
        return call(m, r, 0x0042CCu, Kk_03F906);                   /* 0x0042C6 jsr $3f906.l */
    }
    r->pc = 0x03F64Eu;
    return call(m, r, 0x0042D4u, Kk_03F64E);                       /* 0x0042CE jsr $3f64e.l */

L_0042D4:
    wr16(m, a5 + 0x13A6u, 2u);                                     /* 0x0042D4 move.w #$2,$13a6(a5) */
L_0042DA:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3156u) & 3u);       /* 0x0042DA, 0x0042DE */
    wr16(m, a5 + 0x13BCu, (uint16_t)r->d[0]);                      /* 0x0042E2 move.w d0,$13bc(a5) */
    wr16(m, a5 + 0x13BEu, 0u);                                     /* 0x0042E6 clr.w $13be(a5) */
    wr8(m, a5 + 0x13CDu, 0u);                                      /* 0x0042EA sf.b $13cd(a5) */
    wr8(m, a5 + 0x13CFu, 0u);                                      /* 0x0042EE sf.b $13cf(a5) */
    wr16(m, a5 + 0x13BEu, rd16(m, a5 + 0x13C0u));                  /* 0x0042F2 move.w $13c0(a5),$13be(a5) */
    r->d[0] = 0x1080001Fu;                                         /* 0x0042F8 move.l #$1080001f,d0 */
    if (call(m, r, 0x004302u, Kk_0027B4) < 0) return -1;           /* 0x0042FE jsr $27b4.w */
    r->a[0] = a0 = a5 + 0x31CCu;                                   /* 0x004302 lea.l $31cc(a5),a0: player 1 */
    r->a[1] = a1 = a5 + 0x33CCu;                                   /* 0x004306 lea.l $33cc(a5),a1: player 2 */
    wr8(m, a0 + 0xF2u, 0u);                                        /* 0x00430A clr.b $f2(a0) */
    wr8(m, a0 + 0xF3u, 0u);                                        /* 0x00430E clr.b $f3(a0) */
    wr8(m, a0 + 0xF4u, 0u);                                        /* 0x004312 clr.b $f4(a0) */
    wr8(m, a1 + 0xF2u, 0u);                                        /* 0x004316 clr.b $f2(a1) */
    wr8(m, a1 + 0xF3u, 0u);                                        /* 0x00431A clr.b $f3(a1) */
    wr8(m, a1 + 0xF4u, 0u);                                        /* 0x00431E clr.b $f4(a1) */
    wr32(m, a0 + 0xE0u, 0u);                                       /* 0x004322 clr.l $e0(a0) */
    wr32(m, a1 + 0xE0u, 0u);                                       /* 0x004326 clr.l $e0(a1) */
    wr16(m, a0 + 0xE6u, 0u);                                       /* 0x00432A clr.w $e6(a0) */
    wr16(m, a1 + 0xE6u, 0u);                                       /* 0x00432E clr.w $e6(a1) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Bu);      /* 0x004332 move.b $139b(a5),d0 */
    r->pc = 0x0043A4u;
    if ((uint8_t)r->d[0] == 0u)                                    /* 0x004336 beq.b $43a4 */
        return 0;
    if (rd8(m, a5 + 0x139Cu) != (uint8_t)r->d[0])                  /* 0x004338, 0x00433C bne.b $43a4 */
        return 0;
    wr16(m, a0 + 0xE2u, 1u);                                       /* 0x00433E move.w #$1,$e2(a0): both players joined */
    wr16(m, a1 + 0xE2u, 1u);                                       /* 0x004344 move.w #$1,$e2(a1) */
    r->pc = 0x00434Au;
    return 0;
}
