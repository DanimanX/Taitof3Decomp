/* ROM 0x028290: task segment; clear VRAM buffers at 0x612000 and 0x613000, unpack tilemaps 0x10A480 and 0x10A50E (x4) via 0x003FBE yielding each frame via 0x000A86, then exit task via 0x000CFE. */
#include "kk_auto.h"

int Kk_028290(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;

    switch (r->pc) {
    case 0x028290u:
        goto L_028290;
    case 0x028298u:
        goto L_028298;
    case 0x0282B2u:
        goto L_0282B2;
    case 0x0282CCu:
        goto L_0282CC;
    case 0x0282F0u:
        goto L_0282F0;
    case 0x02831Cu:
        goto L_02831C;
    default:
        return -1;
    }

L_028290:
    push_word(m, r, 0x0004u);                                      /* 0x028290 move.w #$4, -(a7) */
    push_long(m, r, 0x00028298u);                                  /* 0x028294 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_028298:
    r->a[7] += 2u;                                                 /* 0x028298 addq.l #$2, a7 */
    r->a[0] = 0x00612000u;                                         /* 0x02829A lea.l $612000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0282A0 move.l #$1000, d1 */
    push_long(m, r, 0x000282AAu);                                  /* 0x0282A6 jsr $1fc4.w */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x0282AA move.w #$1, -(a7) */
    push_long(m, r, 0x000282B2u);                                  /* 0x0282AE jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0282B2:
    r->a[7] += 2u;                                                 /* 0x0282B2 addq.l #$2, a7 */
    r->a[0] = 0x00613000u;                                         /* 0x0282B4 lea.l $613000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0282BA move.l #$1000, d1 */
    push_long(m, r, 0x000282C4u);                                  /* 0x0282C0 jsr $1fc4.w */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x0282C4 move.w #$1, -(a7) */
    push_long(m, r, 0x000282CCu);                                  /* 0x0282C8 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0282CC:
    r->a[7] += 2u;                                                 /* 0x0282CC addq.l #$2, a7 */
    push_word(m, r, 0xC4E2u);                                      /* 0x0282CE move.w #$c4e2, -(a7) */
    push_long(m, r, 0x00613750u);                                  /* 0x0282D2 pea.l $613750.l */
    push_long(m, r, 0x0010A480u);                                  /* 0x0282D8 pea.l $10a480.l */
    push_long(m, r, 0x000282E2u);                                  /* 0x0282DE jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 0x0Au;                                              /* 0x0282E2 adda.l #$a, a7 */
    push_word(m, r, 0x0001u);                                      /* 0x0282E8 move.w #$1, -(a7) */
    push_long(m, r, 0x000282F0u);                                  /* 0x0282EC jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0282F0:
    r->a[7] += 2u;                                                 /* 0x0282F0 addq.l #$2, a7 */
    r->d[7] = 0x00000003u;                                         /* 0x0282F2 moveq #$3, d7 */
    r->a[2] = 0x006123D0u;                                         /* 0x0282F4 lea.l $6123d0.l, a2 */

L_0282FA:
    push_word(m, r, 0xC4E4u);                                      /* 0x0282FA move.w #$c4e4, -(a7) */
    push_long(m, r, r->a[2]);                                      /* 0x0282FE move.l a2, -(a7) */
    push_long(m, r, 0x0010A50Eu);                                  /* 0x028300 pea.l $10a50e.l */
    push_long(m, r, 0x0002830Au);                                  /* 0x028306 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 0x0Au;                                              /* 0x02830A adda.l #$a, a7 */
    r->a[2] += 0x0400u;                                            /* 0x028310 lea.l $400(a2), a2 */
    push_word(m, r, 0x0001u);                                      /* 0x028314 move.w #$1, -(a7) */
    push_long(m, r, 0x0002831Cu);                                  /* 0x028318 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_02831C:
    r->a[7] += 2u;                                                 /* 0x02831C addq.l #$2, a7 */
    d7w = (uint16_t)(r->d[7] - 1u);                                /* 0x02831E dbra d7, $282fa */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        goto L_0282FA;
    }

    push_long(m, r, 0x00028326u);                                  /* 0x028322 jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
