/* ROM 0x025E6A: attract-mode screen task; clears layers, spawns/resumes tasks 0x03/0x14/0x15/0x3A, waits for A5+0x40ED < 0, then tears down and yields. */
#include "kk_auto.h"

/* ROM 0x0025CA: mask D1/2 words at A0 with 0xFE00. */
static int sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt;

    r->d[0] = set_word(r->d[0], 0xFE00u);                          /* 0x0025CA move.w #$fe00, d0 */
    r->d[1] >>= 1;                                                 /* 0x0025CE lsr.l #$1, d1 */
    cnt = (uint16_t)((uint16_t)r->d[1] - 1u);                      /* 0x0025D0 subq.w #$1, d1 */
    do {
        wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) & 0xFE00u));  /* 0x0025D2 and.w d0, (a0)+ */
        r->a[0] += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x0025D4 dbra d1, $25d2 */
    } while (cnt != 0xFFFFu);
    r->d[1] = set_word(r->d[1], cnt);
    r->a[7] += 4u;                                                 /* 0x0025D8 rts */
    return 0;
}

/* ROM 0x0024D6: clear 0x1000 bytes at 0x610000 and fill 0x200 bytes at 0x62A000 with 0x003F. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                        /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x0024FE: clear 0x1000 bytes at 0x611000 and fill 0x200 bytes at 0x62A200 with 0x003F. */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                         /* 0x0024FE lea.l $611000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x002504 move.l #$1000, d1 */
    push_long(m, r, 0x00002510u);                                  /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A200u;                                         /* 0x002510 lea.l $62a200.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002516 move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x00251C move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                        /* 0x002520 jmp $1fc6.l */
}

/* ROM 0x002526: clear 0x1000 bytes at 0x612000, fill 0x62A400 with 0x3F, mask 0x624400, fill 0x628400+(A5-0x7EF8) with 0x80. */
static int sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;                                         /* 0x002526 lea.l $612000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x00252C move.l #$1000, d1 */
    push_long(m, r, 0x00002538u);                                  /* 0x002532 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A400u;                                         /* 0x002538 lea.l $62a400.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x00253E move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x002544 move.w #$3f, d0 */
    push_long(m, r, 0x0000254Eu);                                  /* 0x002548 jsr $1fc6.l */
    if (Kk_001FC6(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x00624400u;                                         /* 0x00254E lea.l $624400.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002554 move.l #$200, d1 */
    push_long(m, r, 0x0000255Eu);                                  /* 0x00255A jsr $25ca(pc) */
    if (sKk_0025CA(m, r) < 0) {
        return -1;
    }
    r->a[0] = (uint32_t)((int32_t)0x00628400u + (int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u)); /* 0x00255E..0x002564 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x002568 move.w #$80, d0 */
    r->d[1] = 0x000001C0u;                                         /* 0x00256C move.l #$1c0, d1 */
    return Kk_001FC6(m, r);                                        /* 0x002572 jmp $1fc6.l */
}

/* ROM 0x00262A: clear tilemap/layer buffers via 0x0024D6, 0x0024FE, 0x002526, 0x002578, 0x0025DA. */
static int sKk_00262A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000262Eu);                                  /* 0x00262A jsr $24d6(pc) */
    if (sKk_0024D6(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00002632u);                                  /* 0x00262E jsr $24fe(pc) */
    if (sKk_0024FE(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00002636u);                                  /* 0x002632 jsr $2526(pc) */
    if (sKk_002526(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0000263Au);                                  /* 0x002636 jsr $2578(pc) */
    if (Kk_002578(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0000263Eu);                                  /* 0x00263A jsr $25da(pc) */
    if (Kk_0025DA(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x00263E bra.b $265c -> rts */
    return 0;
}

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
    push_long(m, r, 0x025E6Eu);                                    /* 0x025E6A jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) return -1;
    push_long(m, r, 0x025E72u);                                    /* 0x025E6E jsr $262a.w */
    if (sKk_00262A(m, r) < 0) return -1;
    push_long(m, r, 0x025E76u);                                    /* 0x025E72 jsr $268e.w */
    if (Kk_00268E(m, r) < 0) return -1;
    push_long(m, r, 0x025E7Au);                                    /* 0x025E76 jsr $3d2.w */
    if (Kk_0003D2(m, r) < 0) return -1;
    push_long(m, r, 0x025E80u);                                    /* 0x025E7A jsr $276a.l */
    if (Kk_00276A(m, r) < 0) return -1;
    push_word(m, r, 1u);                                           /* 0x025E80 move.w #$1,-(a7) */
    push_long(m, r, 0x025E88u);                                    /* 0x025E84 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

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
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) != 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                 /* 0x025EB6 addq.l #$2,a7 */

    push_long(m, r, 0x000278CCu);                                  /* 0x025EB8 move.l #$278cc,-(a7) */
    push_word(m, r, 0x0015u);                                      /* 0x025EBE move.w #$15,-(a7) */
    push_long(m, r, 0x00025EC6u);                                  /* 0x025EC2 jsr $c56.w */
    if (Kk_000C56(m, r) != 0) return -1;
    r->a[7] += 6u;                                                 /* 0x025EC6 addq.l #$6,a7 */

    push_word(m, r, 0x0015u);                                      /* 0x025EC8 move.w #$15,-(a7) */
    push_long(m, r, 0x00025ED0u);                                  /* 0x025ECC jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) != 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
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
