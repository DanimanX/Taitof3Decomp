/* ROM 0x0402C6: end-of-round/match sound-cue task: pick sound id 0x200/0x20C/0x20D from player-alive/round state, wait 10 frames, store id at A5+0x13AC, play via 0x096D0A, and exit task via 0x000CFE. */
#include "kk_auto.h"

static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 + 0x1398u) & 0x80u) == 0u &&                      /* 0x096D0A tst.b $1398(a5); 0x096D0E bmi.b $96d1a */
        (rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {                      /* 0x096D10 btst.b #6,$3156(a5); 0x096D16 bne.b $96d1a */
        r->a[7] += 4u;                                               /* 0x096D18 rts */
        return 0;
    }
    return Kk_096D1A(m, r);                                          /* 0x096D1A */
}

int Kk_0402C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0402C6u: break;
    case 0x040300u: goto L_040300;
    default: return -1;
    }

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 + 0x4558u);       /* 0x0402C6 move.w $4558(a5),d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 + 0x4559u);        /* 0x0402CA move.b $4559(a5),d1 */
    if ((uint16_t)r->d[1] == 0x0101u) {                              /* 0x0402CE cmpi.w #$101,d1; 0x0402D2 beq.b $402e8 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0200u;                 /* 0x0402E8 move.w #$200,d0; 0x0402EC bra.b $402f8 */
    } else if (rd8(m, a5 + 0x4558u) == 0u ||                         /* 0x0402D4 tst.b $4558(a5); 0x0402D8 beq.b $402ee */
               rd8(m, a5 + 0x4559u) == 0u) {                         /* 0x0402DA tst.b $4559(a5); 0x0402DE beq.b $402ee */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x020Cu;                 /* 0x0402EE move.w #$20c,d0; 0x0402F2 bra.b $402f8 */
    } else if (rd16(m, a5 + 0x13A6u) > 9u) {                         /* 0x0402E0 cmpi.w #$9,$13a6(a5); 0x0402E6 bhi.b $402f4 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x020Du;                 /* 0x0402F4 move.w #$20d,d0 */
    } else {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0200u;                 /* 0x0402E8 move.w #$200,d0; 0x0402EC bra.b $402f8 */
    }
    push_word(m, r, 0x000Au);                                        /* 0x0402F8 move.w #$a,-(a7) */
    push_long(m, r, 0x00040300u);                                    /* 0x0402FC jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_040300:
    r->a[7] += 2u;                                                   /* 0x040300 addq.l #2,a7 */
    wr16(m, a5 + 0x13ACu, (uint16_t)r->d[0]);                        /* 0x040302 move.w d0,$13ac(a5) */
    push_word(m, r, (uint16_t)r->d[0]);                              /* 0x040306 move.w d0,-(a7) */
    push_long(m, r, 0x0004030Eu);                                    /* 0x040308 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                   /* 0x04030E addq.l #2,a7 */
    push_long(m, r, 0x00040314u);                                    /* 0x040310 jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
