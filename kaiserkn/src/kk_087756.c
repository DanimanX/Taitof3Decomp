/* ROM 0x087756: scripted sprite intro/cutscene task using Kk_087874 and yielding each frame via 0x000A86. */
#include "kk_auto.h"

/* ROM 0x087514: initialize 4-byte script pointer at A2 to A0-4 and countdown at A2+4 to 0. */
static void sKk_087514(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] -= 4u;                                                 /* 0x087514 subq.l #$4, a0 */
    wr32(m, r->a[2], r->a[0]);                                     /* 0x087516 move.l a0, (a2) */
    wr16(m, r->a[2] + 4u, 0u);                                     /* 0x087518 clr.w $4(a2) */
    r->a[7] += 4u;                                                 /* 0x08751C rts */
}

int Kk_087756(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x087756u: goto L_087756;
    case 0x08775Eu: goto L_08775E;
    case 0x087798u: goto L_087798;
    case 0x087804u: goto L_087804;
    case 0x087840u: goto L_087840;
    case 0x087870u: goto L_087870;
    default: return -1;
    }

L_087756:
    /* 0x087756 (no capture reaches it yet, not counted) */
    push_word(m, r, 0x003Cu);                                      /* 0x087756 move.w #$3c, -(a7) */
    push_long(m, r, 0x0008775Eu);                                  /* 0x08775A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_08775E:
    r->a[7] += 2u;                                                 /* 0x08775E addq.l #$2, a7 */
    push_long(m, r, r->a[6]);                                      /* 0x087760 link.w a6, #$ffe0 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x20u;
    wr32(m, r->a[6] - 0x20u, 0x01600000u);                         /* 0x087764 move.l #$1600000, -$20(a6) */
    wr32(m, r->a[6] - 0x1Cu, 0x00300000u);                         /* 0x08776C move.l #$300000, -$1c(a6) */
    wr32(m, r->a[6] - 0x18u, 0u);                                  /* 0x087774 clr.l -$18(a6) */
    r->a[0] = 0x000878AAu;                                         /* 0x087778 lea.l $878aa(pc), a0 */
    r->a[2] = r->a[6] - 6u;                                        /* 0x08777C lea.l -$6(a6), a2 */
    push_long(m, r, 0x00087784u);                                  /* 0x087780 jsr $87514(pc) */
    sKk_087514(m, r);
L_087784:
    wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + 0x00040000u); /* 0x087784 addi.l #$40000, -$20(a6) */
    push_long(m, r, 0x00087790u);                                  /* 0x08778C jsr $87874(pc) */
    if (Kk_087874(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x087790 move.w #$1, -(a7) */
    push_long(m, r, 0x00087798u);                                  /* 0x087794 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_087798:
    r->a[7] += 2u;                                                 /* 0x087798 addq.l #$2, a7 */
    if ((int16_t)rd16(m, r->a[6] - 0x20u) <= 0x01D0) {             /* 0x08779A..0x0877A0 cmpi.w #$1d0, -$20(a6) ; ble.b $87784 */
        goto L_087784;
    }
    wr16(m, r->a[6] - 0x20u, 0x01D0u);                             /* 0x0877A2 move.w #$1d0, -$20(a6) */
    wr8(m, a5 + 0x760Cu, 0x10u);                                   /* 0x0877A8 move.b #$10, $760c(a5) */
    r->a[0] = 0x000878B4u;                                         /* 0x0877AE lea.l $878b4(pc), a0 */
    r->a[2] = r->a[6] - 6u;                                        /* 0x0877B2 lea.l -$6(a6), a2 */
    push_long(m, r, 0x000877BAu);                                  /* 0x0877B6 jsr $87514(pc) */
    sKk_087514(m, r);
    wr32(m, r->a[6] - 0x18u, 0x00060000u);                         /* 0x0877BA move.l #$60000, -$18(a6) */
L_0877C2:
    {
        uint32_t d0 = rd32(m, r->a[6] - 0x18u) - 0x00003800u;      /* 0x0877C2..0x0877C6 */
        wr32(m, r->a[6] - 0x18u, d0);                              /* 0x0877CC move.l d0, -$18(a6) */
        uint32_t d1 = rd32(m, r->a[6] - 0x1Cu) + d0;               /* 0x0877D0..0x0877D4 */
        if ((int32_t)d1 <= 0x00300000) {                           /* 0x0877D6..0x0877DC */
            d1 = 0x00300000u;                                      /* 0x0877DE */
        }
        wr32(m, r->a[6] - 0x1Cu, d1);                              /* 0x0877E4 move.l d1, -$1c(a6) */
        r->d[0] = d0;
        r->d[1] = d1;
    }
    push_long(m, r, 0x000877ECu);                                  /* 0x0877E8 jsr $87874(pc) */
    if (Kk_087874(m, r) < 0) {
        return -1;
    }
    {
        uint16_t d0w = (uint16_t)(rd16(m, r->a[6] - 0x1Cu) - 0x0030u); /* 0x0877EC..0x0877F0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a5 + 0x31D4u, d0w);                                /* 0x0877F4 move.w d0, $31d4(a5) */
        wr16(m, a5 + 0x33D4u, d0w);                                /* 0x0877F8 move.w d0, $33d4(a5) */
    }
    push_word(m, r, 1u);                                           /* 0x0877FC move.w #$1, -(a7) */
    push_long(m, r, 0x00087804u);                                  /* 0x087800 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_087804:
    r->a[7] += 2u;                                                 /* 0x087804 addq.l #$2, a7 */
    if ((int32_t)rd32(m, r->a[6] - 0x1Cu) > 0x00300000) {          /* 0x087806..0x08780E cmpi.l #$300000, -$1c(a6) ; bgt.b $877c2 */
        goto L_0877C2;
    }
    r->d[7] = 0u;                                                  /* 0x087810 moveq #$0, d7 */
    r->a[0] = 0x000878D6u;                                         /* 0x087812 lea.l $878d6(pc), a0 */
    r->a[2] = r->a[6] - 6u;                                        /* 0x087816 lea.l -$6(a6), a2 */
    push_long(m, r, 0x0008781Eu);                                  /* 0x08781A jsr $87514(pc) */
    sKk_087514(m, r);
L_08781E:
    push_long(m, r, 0x00087822u);                                  /* 0x08781E jsr $87874(pc) */
    if (Kk_087874(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[7] == 0u &&                                 /* 0x087822..0x087824 tst.w d7 ; bne.b $87838 */
        rd32(m, r->a[6] - 6u) >= 0x00087912u) {                    /* 0x087826..0x08782E cmpi.l #$87912, -$6(a6) ; bcs.b $87838 */
        r->d[7] = 0xFFFFFFFFu;                                     /* 0x087830 moveq #$ff, d7 */
        wr8(m, a5 + 0x760Cu, 0x20u);                               /* 0x087832 move.b #$20, $760c(a5) */
    }
    push_word(m, r, 1u);                                           /* 0x087838 move.w #$1, -(a7) */
    push_long(m, r, 0x00087840u);                                  /* 0x08783C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_087840:
    r->a[7] += 2u;                                                 /* 0x087840 addq.l #$2, a7 */
    if (rd32(m, r->a[6] - 6u) < 0x00087916u) {                     /* 0x087842..0x08784A cmpi.l #$87916, -$6(a6) ; bcs.b $8781e */
        goto L_08781E;
    }
    r->d[7] = 0xFFFFC000u;                                         /* 0x08784C move.l #$ffffc000, d7 */
L_087852:
    if ((int32_t)r->d[7] < (int32_t)0xFFFFE000u) {                 /* 0x087852..0x087858 cmpi.l #$ffffe000, d7 ; bge.b $87864 */
        uint32_t d0 = (uint32_t)((int32_t)r->d[7] >> 5);           /* 0x08785A..0x08785C move.l d7, d0 ; asr.l #$5, d0 */
        r->d[0] = d0;
        r->d[7] -= d0;                                             /* 0x08785E sub.l d0, d7 */
        wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + r->d[7]); /* 0x087860 add.l d7, -$20(a6) */
    }
    push_long(m, r, 0x00087868u);                                  /* 0x087864 jsr $87874(pc) */
    if (Kk_087874(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x087868 move.w #$1, -(a7) */
    push_long(m, r, 0x00087870u);                                  /* 0x08786C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_087870:
    r->a[7] += 2u;                                                 /* 0x087870 addq.l #$2, a7 */
    goto L_087852;                                                 /* 0x087872 bra.b $87852 */
}
