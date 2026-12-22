/* ROM 0x048728: handler of the object A2 (record A4) set up at 0x04870A: it shakes when hit ((a2) set) and at the end ($1(a2) = 0) breaks (0x0487E6) into the pieces of 0x048532 */
#include "kk_auto.h"

/* ROM 0x096D0A: gate sound-command dispatch on A5+0x1398 bit 7 or A5+0x3156 bit 6, tailing into Kk_096D1A. */
static int sound_096D0A(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) < 0 || (rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u)
        return Kk_096D1A(m, r);
    r->a[7] += 4u;
    return 0;
}


/* ROM 0x048766 */
static int sKk_048766(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    w = (uint16_t)((r->d[6] & 0xFFFFu) + 0x00A0u);      /* 0x048766 addi.w #$a0,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;

    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x04u); /* 0x04876A movem.w 4(a4),d2-d3/d5 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x06u);
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x08u);

    w = (uint16_t)((r->d[2] & 0xFFFFu) - rd16(m, a5 - 0x7EC4u)); /* 0x048770 sub.w -$7ec4(a5),d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | w;
    w = (uint16_t)((r->d[3] & 0xFFFFu) - rd16(m, a5 - 0x7ECCu)); /* 0x048774 sub.w -$7ecc(a5),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | w;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x0Cu);     /* 0x048778 move.w $c(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x0Eu);                               /* 0x04877C move.l $e(a4),d4 */
    push_long(m, r, 0x048784u);                                  /* 0x048780 jsr $48798(pc) */
    if (Kk_048798(m, r) != 0) return -1;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x12u);     /* 0x048784 move.w $12(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x14u);                               /* 0x048788 move.l $14(a4),d4 */
    push_long(m, r, 0x048790u);                                  /* 0x04878C jsr $48798(pc) */
    if (Kk_048798(m, r) != 0) return -1;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x18u);     /* 0x048790 move.w $18(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x1Au);                               /* 0x048794 move.l $1a(a4),d4 */
    return Kk_048798(m, r);                                      /* 0x048798 fallthrough */
}


/* ROM 0x048532: throw the 11 pieces of a broken wall */
static int sKk_048532(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->a[1] = 0x000483FEu;                                             /* 0x048532 lea.l $483fe(pc), a1 */
    r->a[3] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x048536 movea.w d0, a3 */
    r->d[5] = r->d[1];                                                 /* 0x048538 move.l d1, d5 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                    /* 0x04853A move.w d2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x00A0u)); /* 0x04853C..0x048540 subi.w #$a0, d0 ; bmi.b $48548 */
    if ((int16_t)r->d[0] < 0) goto L_048548;
    r->a[1] = 0x00048498u;                                             /* 0x048542 lea.l $48498(pc), a1 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                       /* 0x048546 swap d5 */
L_048548:
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[2]);                    /* 0x048548 move.w d2, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + rd16(m, a5 + 0x616Au))); /* 0x04854A add.w $616a(a5), d6 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                       /* 0x04854E swap d6 */
    r->d[6] = set_word(r->d[6], 0u);                                   /* 0x048550 clr.w d6 */
    r->d[4] = 0u;                                                      /* 0x048552 moveq #$0, d4 */
    r->d[7] = 7u;                                                      /* 0x048554 moveq #$7, d7 */
    push_long(m, r, 0x0004855Au);                                      /* 0x048556 jsr $4855e(pc) */
    if (Kk_04855E(m, r) < 0) return -1;
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                       /* 0x04855A swap d5 */
    r->d[7] = 2u;                                                      /* 0x04855C moveq #$2, d7 */
L_04855E:
    r->d[0] = rd32(m, r->a[1]); r->a[1] += 4u;                         /* 0x04855E movem.l (a1)+, d0-d2 */
    r->d[1] = rd32(m, r->a[1]); r->a[1] += 4u;
    r->d[2] = rd32(m, r->a[1]); r->a[1] += 4u;
    r->d[3] = r->d[5];                                                 /* 0x048562 move.l d5, d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1]));                     /* 0x048564 move.w (a1)+, d3 */
    r->a[1] += 2u;
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->a[3])); /* 0x048566 add.w a3, d3 */
    r->d[2] += r->d[6];                                                /* 0x048568 add.l d6, d2 */
    push_long(m, r, 0x0004856Eu);                                      /* 0x04856A jsr $4d1ce(pc) */
    r->pc = 0x0004D1CEu;
    if (Kk_04D1CE(m, r) < 0) return -1;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04856E dbra d7, $4855e */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04855E;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x048572 rts  */
    return 0;
}


/* ROM 0x048762: draw the object with its first layer at x + D6 */
static int sKk_048762(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xAu));               /* 0x048762 move.w $a(a4),d0 */
    return sKk_048766(m, r);
}



/* The code itself: 1 = left at a wait (jsr $a86), 0 = left with an rts. */
static int run(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00048728u: goto L_048728;
    default: return -1;
    }
L_048728:
    r->a[4] = rd32(m, r->a[2] - 0x8u);                                  /* 0x048728 movea.l -$8(a2),a4 */
    r->d[6] = 0u;                                                       /* 0x04872C moveq #$0,d6 */
    if (rd8(m, r->a[2]) == 0u) goto L_048752;                           /* 0x04872E tst.b (a2); 0x048730 beq $48752 */
    if (rd8(m, r->a[2] + 0x1u) == 0u) goto L_0487E6;                    /* 0x048734 tst.b $1(a2); 0x048738 beq $487e6 */
    push_word(m, r, 0x01EDu);                                           /* 0x04873C move.w #$1ed,-(a7) */
    push_long(m, r, 0x00048746u); if (sound_096D0A(m, r) < 0) return -1; /* 0x048740 jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x048746 addq.l #2,a7 */
    wr8(m, r->a[2], 0u);                                                /* 0x048748 sf (a2) */
    wr16(m, r->a[2] + 0x2u, 0x0006u);                                   /* 0x04874A move.w #$6,$2(a2) */
    return sKk_048762(m, r);                                           /* 0x048750 bra $48762 */
L_048752:
    r->d[6] = set_word(r->d[6], rd16(m, r->a[2] + 0x2u));               /* 0x048752 move.w $2(a2),d6 */
    if ((uint16_t)r->d[6] == 0u) return sKk_048762(m, r);              /* 0x048756 beq $48762 */
    if ((int16_t)(uint16_t)r->d[6] >= 0) goto L_04875C;                 /* 0x048758 bpl $4875c */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x04875A addq.w #1,d6 */
L_04875C:
    r->d[6] = set_word(r->d[6], (uint16_t)(0u - (uint16_t)r->d[6]));    /* 0x04875C neg.w d6 */
    wr16(m, r->a[2] + 0x2u, (uint16_t)r->d[6]);                         /* 0x04875E move.w d6,$2(a2) */
    return sKk_048762(m, r);
L_0487E6:
    wr32(m, r->a[2] - 0xCu, 0x000487B6u);                               /* 0x0487E6 move.l #$487b6,-$c(a2) */
    push_long(m, r, 0x000487F2u); if (Kk_0483B8(m, r) < 0) return -1;   /* 0x0487EE jsr $483b8(pc) */
    push_long(m, r, 0x000487F6u); if (sKk_048762(m, r) < 0) return -1;  /* 0x0487F2 jsr $48762(pc) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1Eu));              /* 0x0487F6 move.w $1e(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x8u));               /* 0x0487FA move.w $8(a4),d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x0487FE swap d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x8u));               /* 0x048800 move.w $8(a4),d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->a[3]);                     /* 0x048804 move.w a3,d2 */
    return sKk_048532(m, r);                                           /* 0x048806 bra $48532 */
}

int Kk_048728(const f3mem_t *m, f3regs_t *r)
{
    const int rc = run(m, r);

    if (rc < 0) return -1;
    if (rc == 0) r->pc = rd32(m, r->a[7] - 4u);      /* where the rts went */
    return 0;
}
