/* ROM 0x028058: task segment; attract/intro sequence fading palette via 0x0028AA, setting audio/state globals, spawning 4 tasks (id 0x3A) via 0x000C56, yielding via 0x000A86, then exiting via 0x000CFE. */
#include "kk_auto.h"

int Kk_028058(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x028058u:
        goto L_028058;
    case 0x028060u:
        goto L_028060;
    case 0x02807Au:
        goto L_02807A;
    case 0x0280D0u:
        goto L_0280D0;
    default:
        return -1;
    }

L_028058:
    push_word(m, r, 0x0050u);                                      /* 0x028058 move.w #$50, -(a7) */
    push_long(m, r, 0x00028060u);                                  /* 0x02805C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_028060:
    r->a[7] += 2u;                                                 /* 0x028060 addq.l #$2, a7 */
    r->d[0] = 0x9200001Fu;                                         /* 0x028062 move.l #$9200001f, d0 */
    r->d[1] = 0x20030020u;                                         /* 0x028068 move.l #$20030020, d1 */
    push_long(m, r, 0x00028072u);                                  /* 0x02806E jsr $28aa.w */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0056u);                                      /* 0x028072 move.w #$56, -(a7) */
    push_long(m, r, 0x0002807Au);                                  /* 0x028076 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_02807A:
    r->a[7] += 2u;                                                 /* 0x02807A addq.l #$2, a7 */
    wr8(m, a5 + 0x40DBu, 0xB5u);                                   /* 0x02807C move.b #$b5, $40db(a5) */
    wr16(m, a5 + 0x40E0u, 0x4300u);                                /* 0x028082 move.w #$4300, $40e0(a5) */

    push_long(m, r, 0x00028176u);                                  /* 0x028088 move.l #$28176, -(a7) */
    push_word(m, r, 0x003Au);                                      /* 0x02808E move.w #$3a, -(a7) */
    push_long(m, r, 0x00028096u);                                  /* 0x028092 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x028096 addq.l #$6, a7 */

    push_long(m, r, 0x01028176u);                                  /* 0x028098 move.l #$1028176, -(a7) */
    push_word(m, r, 0x003Au);                                      /* 0x02809E move.w #$3a, -(a7) */
    push_long(m, r, 0x000280A6u);                                  /* 0x0280A2 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x0280A6 addq.l #$6, a7 */

    push_long(m, r, 0x000280EAu);                                  /* 0x0280A8 move.l #$280ea, -(a7) */
    push_word(m, r, 0x003Au);                                      /* 0x0280AE move.w #$3a, -(a7) */
    push_long(m, r, 0x000280B6u);                                  /* 0x0280B2 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x0280B6 addq.l #$6, a7 */

    push_long(m, r, 0x00028130u);                                  /* 0x0280B8 move.l #$28130, -(a7) */
    push_word(m, r, 0x003Au);                                      /* 0x0280BE move.w #$3a, -(a7) */
    push_long(m, r, 0x000280C6u);                                  /* 0x0280C2 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x0280C6 addq.l #$6, a7 */

    push_word(m, r, 0x003Cu);                                      /* 0x0280C8 move.w #$3c, -(a7) */
    push_long(m, r, 0x000280D0u);                                  /* 0x0280CC jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0280D0:
    r->a[7] += 2u;                                                 /* 0x0280D0 addq.l #$2, a7 */
    r->d[0] = 0x1200001Fu;                                         /* 0x0280D2 move.l #$1200001f, d0 */
    r->d[1] = 0x20030090u;                                         /* 0x0280D8 move.l #$20030090, d1 */
    r->a[0] = 0x000290C2u;                                         /* 0x0280DE lea.l $290c2(pc), a0 */
    push_long(m, r, 0x000280E6u);                                  /* 0x0280E2 jsr $28aa.w */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000280EAu);                                  /* 0x0280E6 jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
