/* ROM 0x083396: Aim at the selected player and clamp the heading. */
#include "gl_auto.h"

/* ROM 0x03A8EA: Return the nearest active player's record in A1. */
static int sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint8_t b;

    r->d[0] = rd32(m, r->a[4] + 0x08u);                  /* 0x03A8EA movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    b = rd8(m, a5 - 0x34EEu);                            /* 0x03A8F0 move.b -$34ee(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
    /* 0x03A8F4..0x03A900 (no capture reaches a single-player exit yet, not counted). */
    if (b == 0u) {                                       /* 0x03A8F4 beq.b $3a92a */
        r->a[1] = a5 - 0x34ECu;                          /* 0x03A92A lea.l -$34ec(a5),a1 */
        r->a[7] = sp + 4u;                               /* 0x03A92E rts */
        return 0;
    }
    if ((b & 0x02u) == 0u) {                             /* 0x03A8F6 btst.b #$1 ; 0x03A8FA beq */
        r->a[1] = a5 - 0x34ECu;
        r->a[7] = sp + 4u;
        return 0;
    }
    if ((b & 0x01u) == 0u) {                             /* 0x03A8FC btst.b #$0 ; 0x03A900 beq */
        r->a[1] = a5 - 0x33ECu;                          /* 0x03A930 */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x03A902 movem.l d0-d1,-(a7) ; 0x03A906 movem.l -$34e4(a5),d2-d3 */
    r->a[7] = sp - 8u;
    wr32(m, sp - 8u, r->d[0]);
    wr32(m, sp - 4u, r->d[1]);
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);                        /* 0x03A90C jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x03A912 move.w d1,d4 */
    r->d[0] = rd32(m, sp - 8u);                          /* 0x03A914 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, sp - 4u);
    r->a[7] = sp;
    r->d[2] = rd32(m, a5 - 0x33E4u);                     /* 0x03A918 movem.l -$33e4(a5),d2-d3 */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);                        /* 0x03A91E jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) {        /* 0x03A924 cmp.w d4,d1 ; 0x03A926 bls */
        r->a[1] = a5 - 0x33ECu;                          /* 0x03A930 */
    } else {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[4]; /* 0x03A928 move.w d4,d1 */
        r->a[1] = a5 - 0x34ECu;                          /* 0x03A92A */
    }
    r->a[7] = sp + 4u;                                   /* 0x03A934 rts */
    return 0;
}

int Gl_083396(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    push_long(m, r, 0x08339Cu);                         /* 0x083396 jsr */
    if (sGl_03A8EA(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 8u);                         /* 0x08339C move.l */
    r->d[1] = rd32(m, a4 + 0xCu);                       /* 0x0833A0 move.l */
    r->d[0] += 0x4800u;                                 /* 0x0833A4 addi.l */
    r->d[1] -= 0x1E00u;                                 /* 0x0833AA addi.l */
    r->d[2] = rd32(m, r->a[1] + 8u);                    /* 0x0833B0 move.l */
    r->d[3] = rd32(m, r->a[1] + 0xCu);                  /* 0x0833B4 move.l */
    push_long(m, r, 0x0833BEu);                         /* 0x0833B8 jsr */
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    const uint8_t heading = (uint8_t)r->d[0];
    wr8(m, a4 + 0xACu, heading);                        /* 0x0833BE move.b */
    wr8(m, a4 + 0xADu, 0u);                             /* 0x0833C2 sf */
    r->d[0] &= 0xFFFF00FFu;                             /* 0x0833C6 andi.w */
    if (heading < 0x98u)                               /* 0x0833CA cmpi, 0x0833CE bpl */
        wr8(m, a4 + 0xACu, 0x98u);                     /* 0x0833D0 move.b */
    else if (heading >= 0xCCu)                         /* 0x0833D8 cmpi, 0x0833DC bmi */
        wr8(m, a4 + 0xACu, 0xCCu);                     /* 0x0833DE move.b */
    r->a[7] += 4u;                                     /* 0x0833D6 / 0x0833E4 rts */
    return 0;
}
