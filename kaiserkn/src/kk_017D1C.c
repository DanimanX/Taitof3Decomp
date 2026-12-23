/* ROM 0x017D1C: launch fighter A2 special move 0x56 (set velocities D5/D6/D7, play sounds 0x5D and 0xA8, reset physics, call Kk_0076F0) up to first Kk_0066DE frame wait. */
#include "kk_auto.h"

/* ROM 0x017D9C: shared initializer for special moves 0x56..0x5A up to first Kk_0066DE call (0x017E00/0x017E62). */
static int sKk_017D9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00017DA0u);                                  /* 0x017D9C jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x017DA0 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x005Du);                          /* 0x017DA4 move.w #$5d,d0 */
    push_long(m, r, 0x00017DAEu);                                  /* 0x017DA8 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x017DAE movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x017DB2 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00A8u);                          /* 0x017DB6 move.w #$a8,d0 */
    push_long(m, r, 0x00017DC0u);                                  /* 0x017DBA jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x017DC0 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x017DC4 bclr.b #$2,$3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x017DCA clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x017DCE clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x017DD2 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x017DD6 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0002u);                                  /* 0x017DDA move.w #$2,$5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x017DE0 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x017DE4 clr.w $9a(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x017DE8 clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x017DEC move.w #$b,$10(a2) */

    push_long(m, r, 0x00017DF6u);                                  /* 0x017DF2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    if (rd8(m, r->a[4] + 6u) == 0u) {                              /* 0x017DF6..0x017DFA tst.b $6(a4) ; bne.b $17e0a */
        push_long(m, r, r->d[6]);                                  /* 0x017DFC movem.l d5-d6,-(a7) */
        push_long(m, r, r->d[5]);
        push_long(m, r, 0x017E04u);                                /* 0x017E00 jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at 0x017E04 */
        return Kk_017DF4(m, r);                                    /* the script is finished: the loop goes on at 0x017E04 */
    }

    r->pc = 0x017E0Au;
    return Kk_017DF4(m, r);
}

int Kk_017D1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {                                               /* five strengths, one entry each */
    case 0x017D36u:
        r->d[5] = 0x00040000u;                                     /* 0x017D36 move.l #$40000,d5 */
        r->d[6] = 0xFFFFA000u;                                     /* 0x017D3C move.l #$ffffa000,d6 */
        r->d[7] = 0x00060000u;                                     /* 0x017D42 move.l #$60000,d7 */
        wr16(m, a2 + 0x5Au, 0x0057u);                              /* 0x017D48..0x017D4E move.w #$57,$5a(a2) ; bra.b $17d9c */
        return sKk_017D9C(m, r);
    case 0x017D50u:
        r->d[5] = 0x00050000u;                                     /* 0x017D50 move.l #$50000,d5 */
        r->d[6] = 0xFFFFA000u;                                     /* 0x017D56 move.l #$ffffa000,d6 */
        r->d[7] = 0x00080000u;                                     /* 0x017D5C move.l #$80000,d7 */
        wr16(m, a2 + 0x5Au, 0x0058u);                              /* 0x017D62..0x017D68 move.w #$58,$5a(a2) ; bra.b $17d9c */
        return sKk_017D9C(m, r);
    case 0x017D6Au:
        r->d[5] = 0x00040000u;                                     /* 0x017D6A move.l #$40000,d5 */
        r->d[6] = 0xFFFFE000u;                                     /* 0x017D70 move.l #$ffffe000,d6 */
        r->d[7] = 0x00060000u;                                     /* 0x017D76 move.l #$60000,d7 */
        wr16(m, a2 + 0x5Au, 0x0059u);                              /* 0x017D7C..0x017D82 move.w #$59,$5a(a2) ; bra.b $17d9c */
        return sKk_017D9C(m, r);
    case 0x017D84u:
        r->d[5] = 0x00050000u;                                     /* 0x017D84 move.l #$50000,d5 */
        r->d[6] = 0xFFFFE000u;                                     /* 0x017D8A move.l #$ffffe000,d6 */
        r->d[7] = 0x00080000u;                                     /* 0x017D90 move.l #$80000,d7 */
        wr16(m, a2 + 0x5Au, 0x005Au);                              /* 0x017D96 move.w #$5a,$5a(a2) */
        return sKk_017D9C(m, r);
    default: break;
    }

    r->d[5] = 0x00030000u;                                         /* 0x017D1C move.l #$30000,d5 */
    r->d[6] = 0xFFFFA000u;                                         /* 0x017D22 move.l #$ffffa000,d6 */
    r->d[7] = 0x00040000u;                                         /* 0x017D28 move.l #$40000,d7 */
    wr16(m, a2 + 0x5Au, 0x0056u);                                  /* 0x017D2E move.w #$56,$5a(a2) */
    return sKk_017D9C(m, r);                                       /* 0x017D34 bra.b $17d9c */
}
