/* ROM 0x0B6284: name entry for player D7 (letter slot D3, entry D6): the
 * input byte A5-0x7918+0x14*D7 moves the letter A5+0x6DCC+D3 through the
 * handlers at 0x0B6450 (4: previous letter, 8: next letter, 0x21..0x3F,
 * with a click sound); bit 4 (button) confirms the letter. Then the eight letters and the three trailing records of
 * the entry's sprite block (*(0x0B670C+4*D6) + 0x34) are redrawn through
 * 0x0B67D0. */
#include "bb_auto.h"

/* the inlined sound gate + jsr 0x0F42E6 (attract demo with sound off only
 * lets 0x8B through) */
static void sound(const f3mem_t *m, f3regs_t *r, uint16_t n, uint32_t ret)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7E62u) == 0u && rd8(m, a5 + 0x21Cu) != 0u && rd8(m, a5 - 0x326Bu) != 2u) {
        wr16(m, r->a[7] - 2u, n);              /* move.w d5,-(a7) ; cmpi.w #$8b,(a7) ; adda.w #2,a7 */
        if (n != 0x008Bu)
            return;
    }
    wr16(m, a5 - 0x32B4u, n);                  /* move.w d5,-$32b4(a5) */
    r->a[7] -= 2u;                             /* move.w d5,-(a7) */
    wr16(m, r->a[7], n);
    push_long(m, r, ret);                      /* jsr 0x0F42E6 */
    Bb_0F42E6(m, r);
    r->a[7] += 2u;                             /* addq.l #2,a7 */
}

/* ROM 0x0B63E2: click sound 0x1B (player 1) / 0x3B (player 2) */
static void h_0B63E2(const f3mem_t *m, f3regs_t *r)
{
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((uint16_t)r->d[7] != 0u ? 0x003Bu : 0x001Bu); /* 0x0B63E2-0x0B63EA */
    sound(m, r, (uint16_t)r->d[5], 0x000B641Au); /* 0x0B63EE-0x0B641A */
    r->a[7] += 4u;                             /* 0x0B641C rts */
}

/* ROM 0x0B63BE: previous letter (0x21 wraps to 0x3F) */
static void h_0B63BE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2;

    push_long(m, r, 0x000B63C2u);              /* 0x0B63BE bsr.w 0x0B63E2 */
    h_0B63E2(m, r);
    d2 = (uint16_t)((uint16_t)r->d[2] - 1u);   /* 0x0B63C2 subq.w #1,d2 */
    if (d2 < 0x21u)                            /* 0x0B63C4 cmpi.w #$21 ; bcc */
        d2 = 0x3Fu;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->a[7] += 4u;                             /* 0x0B63CE rts */
}

/* 0x0B63D0 (no capture reaches it yet, not counted): next letter (0x3F wraps to 0x21) */
static void h_0B63D0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2;

    push_long(m, r, 0x000B63D4u);              /* 0x0B63D0 bsr.w 0x0B63E2 */
    h_0B63E2(m, r);
    d2 = (uint16_t)((uint16_t)r->d[2] + 1u);   /* 0x0B63D4 addq.w #1,d2 */
    if ((int16_t)d2 > 0x3F)                    /* 0x0B63D6 cmpi.w #$3f ; ble */
        d2 = 0x21u;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->a[7] += 4u;                             /* 0x0B63E0 rts */
}

/* ROM 0x0B67D0: draw the 8 letters (A2) of an entry into the sprite records
 * from A0+0x34 (10 bytes apart: glyph long from 0x0B55DC, flag word 6, colour
 * byte 9 = *(0x0B585C+2*D1), or 0x2C/-1 for a non-letter), then recolour the
 * 3 records 0x6E bytes further on. */
void Bb_0B67D0_draw(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, a2 = r->a[2];
    uint16_t d2, d5;
    int i;

    r->a[3] = 0x000B55DCu;                     /* 0x0B67D0 lea */
    d2 = rd16(m, 0x000B585Cu + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u); /* 0x0B67D4 */
    a1 = r->a[0] + 0x34u;                      /* 0x0B67DA-0x0B67DC */
    for (i = 0; i < 8; i++) {                  /* 0x0B67E0 move.w #7,d0 ... dbra */
        wr16(m, a1 + 6u, 6u);                  /* 0x0B67E4 */
        d5 = rd8(m, a2);                       /* 0x0B67EA clr.w ; move.b (a2)+ */
        a2 += 1u;
        if (d5 >= 0x20u) {                     /* 0x0B67EE cmpi.b #$20 ; bcs */
            wr8(m, a1 + 9u, 0x2Cu);            /* 0x0B67F4 */
            wr16(m, a1 + 6u, 0xFFFFu);         /* 0x0B67FA */
        } else {
            wr8(m, a1 + 9u, (uint8_t)d2);      /* 0x0B6802 */
        }
        r->d[5] = rd32(m, 0x000B55DCu + (uint32_t)d5 * 4u); /* 0x0B6806 */
        wr32(m, a1, r->d[5]);                  /* 0x0B680A */
        a1 += 0x0Au;                           /* 0x0B680C */
    }
    a1 += 0x6Eu;                               /* 0x0B6814 */
    for (i = 0; i < 3; i++) {                  /* 0x0B6818 move.w #2,d0 ... dbra */
        wr8(m, a1 + 9u, (uint8_t)d2);          /* 0x0B681C */
        a1 += 0x0Au;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                             /* 0x0B6828 rts */
}

/* ROM 0x0B62D2: confirm the letter: 0x3E = rub out (back one slot, clear it,
 * spawn a sparkle at the cursor), else a sound and state 1 (3 for 0x3F, end) */
static void confirm(const f3mem_t *m, f3regs_t *r, uint32_t slot)
{
    uint32_t a5 = r->a[5], d7 = (uint32_t)(int32_t)(int16_t)r->d[7];
    uint16_t d5;

    wr16(m, a5 + 0x6DC2u + d7 * 2u, 6u);       /* 0x0B62D2 */
    if (rd8(m, slot) != 0x3Eu) {               /* 0x0B62DA cmpi.b #$3e */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, 0x000B643Eu + d7 * 2u); /* 0x0B62E4 */
        sound(m, r, (uint16_t)r->d[5], 0x000B6316u); /* 0x0B62EA-0x0B6316 */
        wr16(m, a5 + 0x6DBEu + d7 * 2u, rd8(m, slot) == 0x3Fu ? 3u : 1u); /* 0x0B6318 / 0x0B6324 / 0x0B63B2 */
        return;
    }
    wr16(m, a5 + 0x6DC2u + d7 * 2u, 0x22u);    /* 0x0B632E */
    d5 = (uint16_t)((uint16_t)r->d[6] << 3);   /* 0x0B6336 move.w d6,d5 ; lsl.w #3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    if ((int16_t)(uint16_t)r->d[3] <= (int16_t)d5) /* 0x0B633A cmp.w d5,d3 ; ble */
        return;
    wr16(m, slot - 1u, 0u);                    /* 0x0B633E clr.w $6dcb(a5,d3.w) */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, 0x000B6446u + d7 * 2u); /* 0x0B6344 */
    sound(m, r, (uint16_t)r->d[5], 0x000B6376u); /* 0x0B634A-0x0B6376 */
    wr16(m, a5 + 0x6DBEu + d7 * 2u, 2u);       /* 0x0B6378 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 + 0x6DCAu + d7); /* 0x0B6380 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[1] & 7u); /* 0x0B6386 andi.w #7 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, 0x000B641Eu + (uint32_t)(uint16_t)r->d[1] * 2u); /* 0x0B638A */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, 0x000B642Eu + d7 * 2u); /* 0x0B6390 */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0134u);  /* 0x0B6396 */
    r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[4]); /* 0x0B639A */
    r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[5]); /* 0x0B639C */
    push_long(m, r, 0x000B63A4u);              /* 0x0B639E jsr 0x0AFC24 */
    {
        Bb_0AFC24(m, r);
        r->a[7] += 6u;                         /* 0x0B63A4 lea 6(a7),a7 */
        if (!(r->sr & 1u))                               /* 0x0B63A8 bcs */
            wr16(m, r->a[3] + 0x2Cu, 0u);      /* 0x0B63AA */
    }
}

int Bb_0B6284(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d1, slot = a5 + 0x6DCCu + (uint32_t)(int32_t)(int16_t)r->d[3];
    uint32_t t;

    d1 = (uint32_t)(uint16_t)r->d[7] * 0x14u;  /* 0x0B6284 move.w d7,d1 ; mulu.w #$14 */
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a5 - 0x7918u + (uint32_t)(int32_t)(int16_t)d1); /* 0x0B628A */
    r->d[1] = d1;
    if (d1 & 0x10u) {                          /* 0x0B6290 btst #4,d1 */
        confirm(m, r, slot);
        goto draw;
    }
    d1 = (d1 & 0xFFFF0000u) | (d1 & 0x0Fu);    /* 0x0B6296 andi.w #$f */
    r->d[1] = d1;
    if ((uint16_t)d1 == 0u)                    /* 0x0B629A beq 0x0B62D0 */
        goto out;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd8(m, slot); /* 0x0B629C clr.w d2 ; move.b */
    t = rd32(m, 0x000B6450u + (uint32_t)(uint16_t)d1 * 4u); /* 0x0B62A4 jsr ([$b6450,pc,d1.w*4]) */
    push_long(m, r, 0x000B62AAu);
    switch (t) {
    case 0x000B6272u: r->a[7] += 4u; break;    /* bare rts */
    case 0x000B63BEu: h_0B63BE(m, r); break;
    case 0x000B63D0u: h_0B63D0(m, r); break;
    default: return -1;
    }
    wr8(m, slot, (uint8_t)r->d[2]);            /* 0x0B62AA */
draw:                                          /* 0x0B62B0 */
    r->a[0] = rd32(m, 0x000B670Cu + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u);
    r->a[2] = a5 + 0x6DCCu + (uint32_t)(int32_t)(int16_t)r->d[6] * 8u; /* 0x0B62B6 */
    r->d[0] = rd32(m, a5 + 0x6D6Cu + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u); /* 0x0B62BC */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 + 0x6DFCu + (uint32_t)(int32_t)(int16_t)r->d[6]); /* 0x0B62C2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[1] & 7u); /* 0x0B62C8 andi.w #7 */
    push_long(m, r, 0x000B62D0u);              /* 0x0B62CC bsr.w 0x0B67D0 */
    Bb_0B67D0_draw(m, r);
out:
    r->a[7] += 4u;                             /* 0x0B62D0 rts */
    return 0;
}
