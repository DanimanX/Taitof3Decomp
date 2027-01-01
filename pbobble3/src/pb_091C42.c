/* ROM 0x091C42: select player/character palette and portrait table entries, fade in 3 palettes via 002FF4, save state to (A4), and advance (A6) to 91CE0. */
#include "pb_auto.h"

/* partial 0x002FF4: C-callable palette fade-in wrapper from 0x0031FA via Pb_002F00; returns slot pointer in D0. */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 16u;

    wr32(m, a6_frame, r->a[6]);                     /* 0x002FF4 link.w a6, #$0 */
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                              /* 0x002FF8 movem.l d1-d2/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[1] = rd32(m, a6_frame + 8u);               /* 0x002FFC movea.l $8(a6), a1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a6_frame + 0x0Cu) << 6)); /* 0x003000,0x003010 */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 0x0Eu)); /* 0x003004 move.w $e(a6), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a6_frame + 0x10u)); /* 0x003008 move.w $10(a6), d2 */
    r->a[0] = 0x000031FAu;                          /* 0x00300C lea.l $31fa(pc), a0 */

    push_long(m, r, 0x00003016u);                   /* 0x003012 jsr $2f00(pc) */
    if (Pb_002F00(m, r) < 0) return -1;

    r->d[0] = r->a[0];                              /* 0x003016 move.l a0, d0 */
    r->d[1] = rd32(m, save_sp + 0u);                /* 0x003018 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x00301C unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x00301E rts */
    return 0;
}

int Pb_091C42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = 0u;                               /* 0x091C42 moveq #$0, d0 */
    uint32_t a0, a1, a2, a3, d5, d6;
    int32_t idx;
    int rc;

    d0 = (d0 & 0xFFFFFF00u) | rd8(m, 0x0041F85Eu);  /* 0x091C44 move.b $41f85e.l, d0 */
    d0 = set_word(d0, (uint16_t)(d0 - 1u));         /* 0x091C4A subq.w #$1, d0 */
    idx = (int32_t)(int16_t)(uint16_t)d0;

    a0 = 0x00091E4Cu;                               /* 0x091C4C lea.l $91e4c.l, a0 */
    a3 = rd32(m, a0 + (uint32_t)(idx * 4));         /* 0x091C52 movea.l (a0, d0.w * 4), a3 */

    a0 = 0x00091E00u;                               /* 0x091C56 lea.l $91e00.l, a0 */
    a1 = rd32(m, a0 + (uint32_t)(idx * 4));         /* 0x091C5C movea.l (a0, d0.w * 4), a1 */

    a0 = 0x00091DB4u;                               /* 0x091C60 lea.l $91db4.l, a0 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, rd32(m, a0 + (uint32_t)(idx * 4))); /* 0x091C66 move.b ([a0, d0.w * 4]), d0 */
    idx = (int32_t)(int16_t)(uint16_t)d0;

    a2 = rd32(m, a1 + (uint32_t)(idx * 4));         /* 0x091C6A movea.l (a1, d0.w * 4), a2 */

    a0 = 0x00091DE0u;                               /* 0x091C6E lea.l $91de0.l, a0 */
    d6 = rd32(m, a0 + (uint32_t)(idx * 4));         /* 0x091C74 move.l (a0, d0.w * 4), d6 */

    a0 = 0x00091DC0u;                               /* 0x091C78 lea.l $91dc0.l, a0 */
    a1 = a0 + (uint32_t)(idx * 4);                  /* 0x091C7E lea.l (a0, d0.w * 4), a1 */
    d5 = set_word(r->d[5], (uint16_t)d0);           /* 0x091C82 move.w d0, d5 */

    r->d[0] = d0;
    r->d[5] = d5;
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;

    push_word(m, r, 0x0010u);                       /* 0x091C84 move.w #$10, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x091C88 move.w #$6, -(a7) */
    push_word(m, r, 0x01A8u);                       /* 0x091C8C move.w #$1a8, -(a7) */
    push_long(m, r, 0x00085BF4u);                   /* 0x091C90 move.l #$85bf4, -(a7) */
    push_long(m, r, 0x00091C9Cu);                   /* 0x091C96 jsr $2ff4.l */
    if ((rc = sub_002FF4(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x091C9C lea.l $a(a7), a7 */

    push_word(m, r, 0x0010u);                       /* 0x091CA0 move.w #$10, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x091CA4 move.w #$6, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x091CA8 move.w #$20, -(a7) */
    push_long(m, r, 0x000882B4u);                   /* 0x091CAC move.l #$882b4, -(a7) */
    push_long(m, r, 0x00091CB8u);                   /* 0x091CB2 jsr $2ff4.l */
    if ((rc = sub_002FF4(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x091CB8 lea.l $a(a7), a7 */

    push_word(m, r, 0x0010u);                       /* 0x091CBC move.w #$10, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x091CC0 move.w #$6, -(a7) */
    push_word(m, r, 0x01AAu);                       /* 0x091CC4 move.w #$1aa, -(a7) */
    push_long(m, r, a2);                            /* 0x091CC8 move.l a2, -(a7) */
    push_long(m, r, 0x00091CD0u);                   /* 0x091CCA jsr $2ff4.l */
    if ((rc = sub_002FF4(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x091CD0 lea.l $a(a7), a7 */

    wr32(m, r->a[4] + 0x00u, r->d[5]);              /* 0x091CD4 movem.l d5-d6/a1-a3, (a4) */
    wr32(m, r->a[4] + 0x04u, r->d[6]);
    wr32(m, r->a[4] + 0x08u, r->a[1]);
    wr32(m, r->a[4] + 0x0Cu, r->a[2]);
    wr32(m, r->a[4] + 0x10u, r->a[3]);
    wr32(m, r->a[6], 0x00091CE0u);                  /* 0x091CD8 move.l #$91ce0, (a6) */
    r->a[7] += 4u;                                  /* 0x091CDE rts */
    return 0;
}
