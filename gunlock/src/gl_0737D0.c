/* ROM 0x0737D0: draw up to three copies of the object at A4 (main sprite plus
 * the two shadow/side copies at A4+0x2E0/0x2F0), each positioned from the
 * direction byte table at 0x0737C6 through the 8-way sine lookup helper at
 * 0x048FA0 and the packed vertex script via 0x047E32. */
#include "gl_auto.h"

/* ROM 0x048FA0: 8-way (d0 byte, quadrant) sine/cosine lookup.
 * D0.b selects the angle slice, D1 = radius: D1 = 40*D1, D0 = ((D0+4)&0xF8),
 * the slice handler rotates/negates the byte, EA = 0x49078 + (D0+D1).w, and the
 * two longs there come back in D0/D1 (order and signs per handler). A0 = EA+4.
 * Its jump table at 0x048FB8 has 8 entries: 0x48FD8 0x48FE6 0x48FFA 0x4900E
 * 0x49024 0x4903A 0x49052 0x49066. */
static void s048FA0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = d1w;
    uint32_t ea, v0, v1;
    uint8_t  b;
    int      h;

    d1w = (uint16_t)(d1w << 2);            /* 0x048FA2 lsl.w #2,d1 */
    d1w = (uint16_t)(d1w + d2w);           /* 0x048FA4 add.w d2,d1 */
    d1w = (uint16_t)(d1w << 3);            /* 0x048FA6 lsl.w #3,d1 */

    d0w = (uint16_t)(uint8_t)((uint8_t)d0w + 4u);  /* 0x048FA8 addq.b #4,d0 */
    d0w = (uint16_t)(d0w & 0x00F8u);               /* 0x048FAA andi.w #$f8,d0 */
    h = (int)((d0w >> 5) & 7u);                    /* 0x048FAE..0x048FB2 */

    b = (uint8_t)d0w;
    switch (h) {
    case 0:                                        /* 0x048FD8 */
        break;
    case 1:                                        /* 0x048FE6 */
        b = (uint8_t)(0u - b);                     /* neg.b d0 */
        b = (uint8_t)(b + 0x40u);                  /* addi.b #$40 */
        break;
    case 2:                                        /* 0x048FFA */
        b = (uint8_t)(b - 0x40u);                  /* subi.b #$40 */
        break;
    case 3:                                        /* 0x04900E */
        b = (uint8_t)(0u - b);                     /* neg.b d0 */
        b = (uint8_t)(b + 0x80u);                  /* addi.b #$80 */
        break;
    case 4:                                        /* 0x049024 */
        b = (uint8_t)(b - 0x80u);                  /* subi.b #$80 */
        break;
    case 5:                                        /* 0x04903A */
        b = (uint8_t)(0u - b);                     /* neg.b d0 */
        b = (uint8_t)(b + 0xC0u);                  /* addi.b #$c0 */
        break;
    case 6:                                        /* 0x049052 */
        b = (uint8_t)(b - 0xC0u);                  /* subi.b #$c0 */
        break;
    default:                                       /* 0x049066 */
        b = (uint8_t)(0u - b);                     /* neg.b d0 */
        break;
    }
    d0w = (uint16_t)((d0w & 0xFF00u) | b);
    d0w = (uint16_t)(d0w + d1w);                   /* add.w d1,d0 */
    ea = 0x049078u + (uint32_t)(int32_t)(int16_t)d0w;

    v0 = rd32(m, ea);                              /* move.l (a0)+,... */
    v1 = rd32(m, ea + 4u);                         /* move.l (a0),... */

    switch (h) {
    case 0:                                        /* d0 = [ea], d1 = [ea+4] */
        r->d[0] = v0;
        r->d[1] = v1;
        break;
    case 1:                                        /* d1 = [ea], d0 = [ea+4] */
        r->d[1] = v0;
        r->d[0] = v1;
        break;
    case 2:                                        /* d1 = [ea], d0 = -[ea+4] */
        r->d[1] = v0;
        r->d[0] = (uint32_t)(-(int32_t)v1);
        break;
    case 3:                                        /* d0 = [ea], d1 = [ea+4], -d0 */
        r->d[0] = (uint32_t)(-(int32_t)v0);
        r->d[1] = v1;
        break;
    case 4:                                        /* d0 = [ea], d1 = [ea+4], both neg */
        r->d[0] = (uint32_t)(-(int32_t)v0);
        r->d[1] = (uint32_t)(-(int32_t)v1);
        break;
    case 5:                                        /* d1 = [ea], d0 = [ea+4], both neg */
        r->d[1] = (uint32_t)(-(int32_t)v0);
        r->d[0] = (uint32_t)(-(int32_t)v1);
        break;
    case 6:                                        /* d1 = [ea], d0 = [ea+4], -d1 */
        r->d[1] = (uint32_t)(-(int32_t)v0);
        r->d[0] = v1;
        break;
    default:                                       /* d0 = [ea], d1 = [ea+4], -d1 */
        r->d[0] = v0;
        r->d[1] = (uint32_t)(-(int32_t)v1);
        break;
    }
    r->a[0] = ea + 4u;
    r->a[7] += 4u;                                 /* rts */
}

int Gl_0737D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    if ((rd16(m, a4 + 0x0036u) & 0x8000u) != 0u) { /* 0x0737D0 tst.w $36(a4) / bmi */
        r->a[7] += 4u;                             /* 0x073888 rts */
        return 0;
    }

    /* 0x0737D8: D0 = zero-extended byte of the direction table at 0x737C6 */
    w = rd16(m, a4 + 0x016Eu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;         /* move.w $16e(a4),d0 */
    r->d[0] = rd8(m, 0x0737C6u + (uint32_t)(int32_t)(int16_t)w); /* move.b (d0,pc),d0 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x0737E0 move.b d0,d5 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0022u;   /* 0x0737E2 move.w #$22,d1 */

    push_long(m, r, 0x0737ECu);                    /* 0x0737E6 jsr 0x48FA0 */
    s048FA0(m, r);

    r->d[0] += rd32(m, a4 + 0x0008u);              /* 0x0737EC add.l $8(a4),d0 */
    r->d[1] += rd32(m, a4 + 0x000Cu);              /* 0x0737F0 add.l $c(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x0010u);               /* 0x0737F4 move.l $10(a4),d2 */
    if (r->d[2] != 0u)                             /* 0x0737F8 beq */
        r->d[2] += 0x00000200u;                    /* 0x0737FA addi.l #$200,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x073800 */
    r->a[3] = a4 + 0x02D0u;                        /* 0x073804 lea.l $2d0(a4),a3 */

    push_long(m, r, 0x07380Eu);                    /* 0x073808 jsr 0x47E32 */
    if (Gl_047E32(m, r) < 0)
        return -1;

    if (rd8(m, a4 + 0x0070u) == 0u) {              /* 0x07380E tst.b $70(a4) / beq */
        r->a[7] += 4u;                             /* 0x073888 rts */
        return 0;
    }

    r->d[4] = 0u;                                  /* 0x073814 moveq #0,d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u); /* 0x073816 move.b $44(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((r->d[4] & 0xFFFFu) + 0x0060u); /* 0x07381A */
    if ((r->d[4] & 0xFFFFu) > 0x00FFu)             /* 0x07381E cmpi.w #$ff / bls */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x00FFu;   /* 0x073824 move.w #$ff,d4 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (r->d[4] & 0xFFFFu); /* 0x073828 move.w d4,d7 */

    r->d[2] = rd32(m, a4 + 0x0010u);               /* 0x07382A move.l $10(a4),d2 */
    if (r->d[2] != 0u)                             /* 0x07382E beq */
        r->d[2] += 0x00000400u;                    /* 0x073830 addi.l #$400,d2 */

    r->d[0] = rd32(m, a4 + 0x0180u);               /* 0x073836 movem.l $180(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0184u);
    r->d[0] -= 0x00000E00u;                        /* 0x07383C subi.l #$e00,d0 */
    r->d[1] -= 0x00002000u;                        /* 0x073842 subi.l #$2000,d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x073848 */
    r->d[5] = 0x00000070u;                         /* 0x07384C moveq #$70,d5 */
    r->a[3] = a4 + 0x02E0u;                        /* 0x07384E lea.l $2e0(a4),a3 */

    push_long(m, r, 0x073858u);                    /* 0x073852 jsr 0x47E32 */
    if (Gl_047E32(m, r) < 0)
        return -1;

    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[7] & 0xFFFFu); /* 0x073858 move.w d7,d4 */

    r->d[2] = rd32(m, a4 + 0x0010u);               /* 0x07385A move.l $10(a4),d2 */
    if (r->d[2] != 0u)                             /* 0x07385E beq */
        r->d[2] += 0x00000400u;                    /* 0x073860 addi.l #$400,d2 */

    r->d[0] = rd32(m, a4 + 0x0190u);               /* 0x073866 movem.l $190(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0194u);
    r->d[0] += 0x00000E00u;                        /* 0x07386C addi.l #$e00,d0 */
    r->d[1] -= 0x00002000u;                        /* 0x073872 subi.l #$2000,d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x073878 */
    r->d[5] = 0x00000010u;                         /* 0x07387C moveq #$10,d5 */
    r->a[3] = a4 + 0x02F0u;                        /* 0x07387E lea.l $2f0(a4),a3 */

    return Gl_047E32(m, r);                        /* 0x073882 jmp 0x47E32 (tail) */
}
