/* ROM 0x025E6A: attract-mode screen task; clears layers, spawns/resumes tasks 0x03/0x14/0x15/0x3A, waits for A5+0x40ED < 0, then tears down and yields. */
#include "kk_auto.h"

int Kk_025E6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x025E6Au:
        goto L_025E6A;
    case 0x025E88u:
        goto L_025E88;
    case 0x025EDAu:
        goto L_025EDA;
    case 0x025EF4u:
        goto L_025EF4;
    default:
        return -1;
    }

L_025E6A:
    /* 0x025E6A..0x025E84 (no capture reaches it yet, not counted) */
    return -1;

L_025E88:
    r->a[7] += 2u;                                                 /* 0x025E88 addq.l #$2,a7 */
    wr8(m, a5 + 0x40EDu, 0u);                                      /* 0x025E8A sf.b $40ed(a5) */

    push_long(m, r, 0x00025F66u);                                  /* 0x025E8E move.l #$25f66,-(a7) */
    push_word(m, r, 0x0003u);                                      /* 0x025E94 move.w #$3,-(a7) */
    push_long(m, r, 0x00025E9Cu);                                  /* 0x025E98 jsr $c56.w */
    if (Kk_000C56(m, r) != 0) return -1;
    r->a[7] += 6u;                                                 /* 0x025E9C addq.l #$6,a7 */

    push_long(m, r, 0x00029508u);                                  /* 0x025E9E move.l #$29508,-(a7) */
    push_word(m, r, 0x0014u);                                      /* 0x025EA4 move.w #$14,-(a7) */
    push_long(m, r, 0x00025EACu);                                  /* 0x025EA8 jsr $c56.w */
    if (Kk_000C56(m, r) != 0) return -1;
    r->a[7] += 6u;                                                 /* 0x025EAC addq.l #$6,a7 */

    push_word(m, r, 0x0014u);                                      /* 0x025EAE move.w #$14,-(a7) */
    push_long(m, r, 0x00025EB6u);                                  /* 0x025EB2 jsr $b98.w */
    if (Kk_000B98(m, r) != 0) return -1;
    r->a[7] += 2u;                                                 /* 0x025EB6 addq.l #$2,a7 */

    push_long(m, r, 0x000278CCu);                                  /* 0x025EB8 move.l #$278cc,-(a7) */
    push_word(m, r, 0x0015u);                                      /* 0x025EBE move.w #$15,-(a7) */
    push_long(m, r, 0x00025EC6u);                                  /* 0x025EC2 jsr $c56.w */
    if (Kk_000C56(m, r) != 0) return -1;
    r->a[7] += 6u;                                                 /* 0x025EC6 addq.l #$6,a7 */

    push_word(m, r, 0x0015u);                                      /* 0x025EC8 move.w #$15,-(a7) */
    push_long(m, r, 0x00025ED0u);                                  /* 0x025ECC jsr $b98.w */
    if (Kk_000B98(m, r) != 0) return -1;
    r->a[7] += 2u;                                                 /* 0x025ED0 addq.l #$2,a7 */

    push_word(m, r, 1u);                                           /* 0x025ED2 move.w #$1,-(a7) */
    push_long(m, r, 0x00025EDAu);                                  /* 0x025ED6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_025EDA:
    r->a[7] += 2u;                                                 /* 0x025EDA addq.l #$2,a7 */
    push_long(m, r, 0x00026252u);                                  /* 0x025EDC move.l #$26252,-(a7) */
    push_word(m, r, 0x003Au);                                      /* 0x025EE2 move.w #$3a,-(a7) */
    push_long(m, r, 0x00025EEAu);                                  /* 0x025EE6 jsr $c4c.w */
    if (Kk_000C4C(m, r) != 0) return -1;
    r->a[7] += 6u;                                                 /* 0x025EEA addq.l #$6,a7 */

L_025EEC:
    push_word(m, r, 1u);                                           /* 0x025EEC move.w #$1,-(a7) */
    push_long(m, r, 0x00025EF4u);                                  /* 0x025EF0 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_025EF4:
    r->a[7] += 2u;                                                 /* 0x025EF4 addq.l #$2,a7 */
    if ((int8_t)rd8(m, a5 + 0x40EDu) >= 0) {                       /* 0x025EF6..0x025EFA tst.b $40ed(a5) ; bpl.b $25eec */
        goto L_025EEC;
    }

    push_long(m, r, 0x00025F02u);                                  /* 0x025EFC jsr $276a.l */
    if (Kk_00276A(m, r) < 0) return -1;
    push_word(m, r, 0x0005u);                                      /* 0x025F02 move.w #$5,-(a7) */
    push_long(m, r, 0x00025F0Au);                                  /* 0x025F06 jsr $b56.w */
    r->pc = 0x00000B56u;
    if (Kk_000B56(m, r) < 0) {                                     /* the task killed itself: it leaves through 0x000A86 */
        r->pc = 0x00000A86u;
        return 0;
    }
    r->pc = 0x00025F0Au;                                           /* back at 0x025F0A, translated in kk_025F0A.c */
    return 0;
}
