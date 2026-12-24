/* ROM 0x050510: timed sound-effect task: yields 0x22, 0x14, and 0x28 frames between three calls to 0x096D0A(0x1ED),
 * then deletes itself via 0x000CFE. */
#include "kk_auto.h"

int Kk_050510(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x050510u: break;
    case 0x050518u: goto L_050518;
    case 0x05052Eu: goto L_05052E;
    case 0x050544u: goto L_050544;
    default: return -1;
    }

    push_word(m, r, 0x0022u);                                        /* 0x050510 move.w #$22,-(a7) */
    push_long(m, r, 0x00050518u);                                    /* 0x050514 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_050518:
    r->a[7] += 2u;                                                   /* 0x050518 addq.l #$2,a7 */
    push_word(m, r, 0x01EDu);                                        /* 0x05051A move.w #$1ed,-(a7) */
    push_long(m, r, 0x00050524u);                                    /* 0x05051E jsr $96d0a.l */
    if (Kk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                   /* 0x050524 addq.l #$2,a7 */
    push_word(m, r, 0x0014u);                                        /* 0x050526 move.w #$14,-(a7) */
    push_long(m, r, 0x0005052Eu);                                    /* 0x05052A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_05052E:
    r->a[7] += 2u;                                                   /* 0x05052E addq.l #$2,a7 */
    push_word(m, r, 0x01EDu);                                        /* 0x050530 move.w #$1ed,-(a7) */
    push_long(m, r, 0x0005053Au);                                    /* 0x050534 jsr $96d0a.l */
    if (Kk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                   /* 0x05053A addq.l #$2,a7 */
    push_word(m, r, 0x0028u);                                        /* 0x05053C move.w #$28,-(a7) */
    push_long(m, r, 0x00050544u);                                    /* 0x050540 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_050544:
    r->a[7] += 2u;                                                   /* 0x050544 addq.l #$2,a7 */
    push_word(m, r, 0x01EDu);                                        /* 0x050546 move.w #$1ed,-(a7) */
    push_long(m, r, 0x00050550u);                                    /* 0x05054A jsr $96d0a.l */
    if (Kk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                   /* 0x050550 addq.l #$2,a7 */
    push_long(m, r, 0x00050556u);                                    /* 0x050552 jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
