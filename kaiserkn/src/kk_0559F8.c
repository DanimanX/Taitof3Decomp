/* ROM 0x0559F8: initialize fighter scroll offsets, set palette/sprite state and sound cue, and yield across three task frames (0x0559F8..0x055A7C). */
#include "kk_auto.h"

/* ROM 0x0557DA: update fighter effect/scroll helpers and yield one frame via jsr $A86. */
static int sKk_0557DA(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 8u;                                                 /* 0x0557DA movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    push_long(m, r, 0x000557E2u);                                  /* 0x0557DE jsr $555b4(pc) */
    if (Kk_0555B4(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x0557E2 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] -= 8u;                                                 /* 0x0557E6 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    push_long(m, r, 0x000557EEu);                                  /* 0x0557EA jsr $55606(pc) */
    if (Kk_055606(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000557F2u);                                  /* 0x0557EE jsr $5572c(pc) */
    if (Kk_05572C(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x0557F2 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    push_word(m, r, 0x0001u);                                      /* 0x0557F6 move.w #$1,-(a7) */
    push_long(m, r, 0x000557FEu);                                  /* 0x0557FA jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_0559F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w, d3w;

    switch (r->pc) {
    case 0x0559F8u: goto L_0559F8;
    case 0x055A28u: goto L_055A28;
    case 0x055A66u: goto L_055A66;
    default: return -1;
    }

L_0559F8:
    d2w = (uint16_t)(rd16(m, a5 + 0x33D0u) - rd16(m, a5 + 0x616Au)); /* 0x0559F8..0x0559FC move.w $33d0(a5),d2 ; sub.w $616a(a5),d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = (uint16_t)(rd16(m, a5 + 0x33D4u) - rd16(m, a5 + 0x616Eu)); /* 0x055A00..0x055A04 move.w $33d4(a5),d3 ; sub.w $616e(a5),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    wr16(m, a5 + 0x632Cu, d2w);                                    /* 0x055A08 move.w d2,$632c(a5) */
    wr16(m, a5 + 0x633Au, d2w);                                    /* 0x055A0C move.w d2,$633a(a5) */
    wr16(m, a5 + 0x6330u, d3w);                                    /* 0x055A10 move.w d3,$6330(a5) */
    wr16(m, a5 + 0x633Eu, d3w);                                    /* 0x055A14 move.w d3,$633e(a5) */
    r->a[1] = a5 + 0x31CCu;                                        /* 0x055A18 lea.l $31cc(a5),a1 */
    push_long(m, r, 0x00055A20u);                                  /* 0x055A1C jsr $56a52(pc) */
    if (Kk_056A52(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x055A20 move.w #$1,-(a7) */
    push_long(m, r, 0x00055A28u);                                  /* 0x055A24 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_055A28:
    r->a[7] += 2u;                                                 /* 0x055A28 addq.l #$2,a7 */
    push_long(m, r, 0x00055A2Eu);                                  /* 0x055A2A jsr $5696c(pc) */
    if (Kk_05696C(m, r) < 0) {
        return -1;
    }
    r->a[0] = a5 + 0x33CCu;                                        /* 0x055A2E lea.l $33cc(a5),a0 */
    push_long(m, r, 0x00055A38u);                                  /* 0x055A32 jsr $5625c.l */
    if (Kk_05625C(m, r) < 0) {
        return -1;
    }
    wr16(m, a5 + 0x6352u, 0x0050u);                                /* 0x055A38 move.w #$50,$6352(a5) */
    r->d[0] = 0x84600010u;                                         /* 0x055A3E move.l #$84600010,d0 */
    push_long(m, r, 0x00055A4Au);                                  /* 0x055A44 jsr $290a.l */
    if (Kk_00290A(m, r) < 0) {
        return -1;
    }
    r->a[0] = r->a[3];                                             /* 0x055A4A movea.l a3,a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;                     /* 0x055A4C move.b #$ff,d0 */
    push_long(m, r, 0x00055A54u);                                  /* 0x055A50 jsr $55468(pc) */
    if (Kk_055468(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00055A5Au);                                  /* 0x055A54 jsr $5551c.l */
    if (Kk_05551C(m, r) < 0) {
        return -1;
    }
    wr16(m, a5 + 0x6354u, (uint16_t)r->d[1]);                      /* 0x055A5A move.w d1,$6354(a5) */
    push_word(m, r, 0x0006u);                                      /* 0x055A5E move.w #$6,-(a7) */
    push_long(m, r, 0x00055A66u);                                  /* 0x055A62 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_055A66:
    r->a[7] += 2u;                                                 /* 0x055A66 addq.l #$2,a7 */
    push_word(m, r, 0x0007u);                                      /* 0x055A68 move.w #$7,-(a7) */
    push_long(m, r, 0x00055A70u);                                  /* 0x055A6C jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                 /* 0x055A70 addq.l #$2,a7 */
    r->a[0] = r->a[3];                                             /* 0x055A72 movea.l a3,a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;                     /* 0x055A74 move.b #$ff,d0 */
    push_long(m, r, 0x00055A7Cu);                                  /* 0x055A78 jsr $557da(pc) */
    return sKk_0557DA(m, r);
}
