/* ROM 0x0557DA: post-match scenery: draw it, wait a frame, start the task 0x05576C and wait 16 frames (yields) */
#include "kk_auto.h"

int Kk_0557DA(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x000557DAu: goto L_0557DA;
    case 0x000557FEu: goto L_0557FE;
    case 0x00055818u: goto L_055818;
    case 0x000557E2u: goto L_0557E2;
    case 0x000557EEu: goto L_0557EE;
    case 0x000557F2u: goto L_0557F2;
    default: goto L_0557DA;
    }

L_0557DA:
    push_long(m, r, r->a[0]);                                          /* 0x0557DA movem.l d0/a0, -(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x000557E2u);                                      /* 0x0557DE jsr $555b4(pc) */
    if (Kk_0555B4(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0557E2:
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0557E2 movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    push_long(m, r, r->a[0]);                                          /* 0x0557E6 movem.l d0/a0, -(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x000557EEu);                                      /* 0x0557EA jsr $55606(pc) */
    if (Kk_055606(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0557EE:
    push_long(m, r, 0x000557F2u);                                      /* 0x0557EE jsr $5572c(pc) */
    if (Kk_05572C(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0557F2:
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0557F2 movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    push_word(m, r, 0x0001u);                                          /* 0x0557F6 move.w #$1, -(a7) */
    push_long(m, r, 0x000557FEu);                                      /* 0x0557FA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0557FE:
    r->a[7] += 2u;                                                     /* 0x0557FE addq.l #$2, a7 */
    push_long(m, r, 0x0005576Cu);                                      /* 0x055800 move.l #$5576c, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x055806 move.w #$3, -(a7) */
    push_long(m, r, 0x0005580Eu);                                      /* 0x05580A jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x05580E addq.l #$6, a7 */
    push_word(m, r, 0x0010u);                                          /* 0x055810 move.w #$10, -(a7) */
    push_long(m, r, 0x00055818u);                                      /* 0x055814 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055818:
    r->a[7] += 2u;                                                     /* 0x055818 addq.l #$2, a7 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05581A rts  */
    return 0;
}
