/* ROM 0x09A6EE: initialise/watch state entry: record the object's position in
 * the A5+0x68E6 spawn table for state 0/1, load the state descriptor from the
 * table at 0x9A66E (word 0x46, pointers 0x60/0x64/0x68), clear the velocity,
 * then convert the object position through 0x02A0D4, test the collision layers
 * (0x030798) and dispatch the state's sprite-queue routine through 0x64(A4). */
#include "gl_auto.h"

/* 0x02A0D4: D2 = word at A5-0x40FC; D0 /= D2, D1 = (D1 - long A5-0x4100) / D2 */
static void sub_02A0D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t d2;
    int32_t d0, d1, q;

    d2 = (int16_t)rd16(m, a5 - 0x40FCu);           /* 0x02A0D4 move.w -$40fc(a5),d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | ((uint32_t)d2 & 0xFFFFu);

    if (d2 != 0) {                                  /* 0x02A0D8 divs.w d2,d0 */
        d0 = (int32_t)r->d[0];
        q = d0 / d2;
        if (q >= -0x8000 && q <= 0x7FFF)
            r->d[0] = ((uint32_t)(d0 % d2) << 16) | ((uint32_t)q & 0xFFFFu);
    }

    d1 = (int32_t)(r->d[1] - rd32(m, a5 - 0x4100u)); /* 0x02A0DA sub.l -$4100(a5),d1 */
    r->d[1] = (uint32_t)d1;

    if (d2 != 0) {                                  /* 0x02A0DE divs.w d2,d1 */
        q = d1 / d2;
        if (q >= -0x8000 && q <= 0x7FFF)
            r->d[1] = ((uint32_t)(d1 % d2) << 16) | ((uint32_t)q & 0xFFFFu);
    }

    r->a[7] += 4u;                                  /* 0x02A0E0 rts */
}

/* 0x09B01A: jsr $30880 ; clr.w (a4) ; rts (shared epilogue) */
static void epilogue_09B01A(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;                     /* 0x030880 lea.l $3c(a4),a0 */
    push_long(m, r, 0x00030884u);
    Gl_030884(m, r);
    wr16(m, r->a[4], 0u);                          /* 0x09B020 clr.w (a4) */
    r->a[7] += 4u;                                 /* 0x09B022 rts */
}

int Gl_09A6EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0, d0;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x43u); /* 0x09A6EE move.b $43(a4),d0 */
    if ((r->d[0] & 0xFFu) < 2u) {                  /* 0x09A6F2 cmpi.b #$2,d0 ; bcc */
        a0 = a5 + 0x68E6u;                         /* 0x09A6F8 lea.l $68e6(a5),a0 */
        if ((r->d[0] & 0xFFu) != 0u)               /* 0x09A6FC tst.b d0 ; beq */
            a0 += 0x10u;                           /* 0x09A700 lea.l $10(a0),a0 */
        r->d[0] = 0u;                              /* 0x09A704 moveq #$0,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u); /* 0x09A706 */
        a0 += ((uint32_t)(int32_t)(int16_t)r->d[0] * 4u);       /* 0x09A70A (a0,d0.w*4) */
        wr32(m, a0, rd32(m, a4 + 0x14u));
    }

    r->d[0] = 0u;                                  /* 0x09A710 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x43u); /* 0x09A712 */
    d0 = (uint16_t)(r->d[0] + r->d[0]);            /* 0x09A716 add.w d0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d0 = (uint16_t)(d0 + d0);                      /* 0x09A718 add.w d0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    a0 = 0x0009A66Eu + d0 * 4u;                    /* 0x09A71A lea.l $9A66E(,d0.w*4),a0 */
    a0 += 2u;                                      /* 0x09A720 addq.w #$2,a0 */

    wr16(m, a4 + 0x46u, rd16(m, a0));              /* 0x09A722 move.w (a0)+,$46(a4) */
    a0 += 2u;
    wr32(m, a4 + 0x60u, rd32(m, a0));              /* 0x09A726 move.l (a0)+,$60(a4) */
    a0 += 4u;
    wr32(m, a4 + 0x64u, rd32(m, a0));              /* 0x09A72A move.l (a0)+,$64(a4) */
    a0 += 4u;
    wr32(m, a4 + 0x68u, rd32(m, a0));              /* 0x09A72E move.l (a0)+,$68(a4) */

    wr16(m, a4 + 0x36u, 0u);                       /* 0x09A732 clr.w $36(a4) */
    r->d[0] = 0u;                                  /* 0x09A736 moveq #$0,d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                  /* 0x09A738 move.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, r->d[0]);                  /* 0x09A73C move.l d0,$1c(a4) */
    wr32(m, a4 + 0x20u, r->d[0]);                  /* 0x09A740 move.l d0,$20(a4) */
    wr16(m, a4 + 0x24u, 0u);                       /* 0x09A744 clr.w $24(a4) */
    wr16(m, a4 + 0x26u, 0x0120u);                  /* 0x09A748 move.w #$120,$26(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x43u); /* 0x09A74E */
    r->d[0] = (r->d[0] & 0xFFFFFFFEu);             /* 0x09A752 bclr.b #$0,d0 */
    if ((r->d[0] & 0xFFu) == 6u)                   /* 0x09A756 cmpi.b #$6,d0 ; beq.w */
        return -1;                                 /* 0x09A7FC not implemented */

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09A75E move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x14u);                 /* 0x09A762 move.l $14(a4),d1 */

    push_long(m, r, 0x09A76Cu);                    /* 0x09A766 jsr $2A0D4 */
    sub_02A0D4(m, r);

    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);        /* 0x09A76C movem.w d0-d1,$48(a4) */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x43u); /* 0x09A772 */
    r->d[0] = (r->d[0] & 0xFFFFFFFEu);             /* 0x09A776 bclr.b #$0,d0 */
    if ((r->d[0] & 0xFFu) == 2u) {                 /* 0x09A77A cmpi.b #$2,d0 ; beq.w $9a862 */
        /* 0x09A862: state 2 pre-step; normally falls back to 0x09A78A */
        wr16(m, a4 + 0x70u, 0xFFFFu);              /* 0x09A862 move.w #$ffff,$70(a4) */
        wr32(m, a4 + 0x04u, 0x0009A870u);          /* 0x09A868 move.l #$9a870,$4(a4) */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x70u); /* 0x09A870 */
        if ((r->d[4] & 0x8000u) == 0u)             /* 0x09A874 bpl.b $9a8a2 */
            return -1;                             /* 0x09A8A2 not implemented */
        if ((r->d[4] & 0xFFFFu) == 0xFFFEu)        /* 0x09A876 ; beq.w $9a78a */
            goto test_layers;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x26u); /* 0x09A87E */
        if ((int16_t)r->d[0] >= 0x003C)            /* 0x09A882 bge.w $9a78a */
            goto test_layers;
        if ((int16_t)r->d[0] <= (int16_t)0xFFD0)    /* 0x09A88E ble.w $9a89e */
            return -1;                             /* 0x09A89E not implemented */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x3Cu); /* 0x09A892 */
        r->d[0] |= rd8(m, a4 + 0x3Eu);             /* 0x09A896 or.b $3e(a4),d0 */
        if ((r->d[0] & 0xFFu) != 0u)               /* 0x09A89A beq.w $9a78a */
            return -1;                             /* 0x09A89E not implemented */
    } else {
        wr32(m, a4 + 0x04u, 0x0009A78Au);          /* 0x09A782 move.l #$9a78a,$4(a4) */
    }

test_layers:

    push_long(m, r, 0x09A790u);                    /* 0x09A78A jsr $30798 */
    Gl_030798(m, r);

    if ((r->d[1] & 0xFFFFu) != 0u)                 /* 0x09A790 bne.w $9a7ce */
        return -1;                                 /* 0x09A7CE not implemented */

    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x09A794 move.w $46(a4),d3 */
    r->d[0] = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u);   /* 0x09A798/0x09A79C */
    wr32(m, a4 + 0x0Cu, r->d[0]);                  /* 0x09A7A0 move.l d0,$c(a4) */

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x09A7A4 movem.w $48(a4) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);

    r->a[0] = rd32(m, a4 + 0x60u);                 /* 0x09A7AA movea.l $60(a4),a0 */

    /* 0x09A7AE jsr ([$64,a4]) */
    a0 = rd32(m, a4 + 0x64u);
    if (a0 == 0x0002A454u) {
        push_long(m, r, 0x09A7B4u);
        Gl_02A454(m, r);
    } else if (a0 == 0x0002A494u) {
        push_long(m, r, 0x09A7B4u);
        Gl_02A494(m, r);
    } else {
        return -1;
    }

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x09A7B4 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    if ((int16_t)(uint16_t)r->d[1] > (int16_t)0xFF48) { /* 0x09A7BA cmpi.w #$ff48,d1 ; ble */
        r->d[4] = 0u;                              /* 0x09A7C2 moveq #$0,d4 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0003u; /* 0x09A7C4 move.w #$3,d2 */
        Gl_03058A(m, r);                           /* 0x09A7C8 jmp $3058a.l */
        return 0;
    }

    epilogue_09B01A(m, r);
    return 0;
}
