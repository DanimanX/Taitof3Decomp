/* ROM 0x00ED58: queue BCD score/round packets into the console ring buffer
 * via 0x0F4CEC for each player whose state (A5-0x3280+p) is 2, then set
 * A5+0x200 = 3. */
#include "bb_auto.h"

/* ROM 0x0F4F30: convert 32-bit value into packed BCD pairs and push to ring. */
static int h_0F4F30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t old_a6 = r->a[6];
    uint32_t frame_a6, sv_d2;
    uint32_t a5 = r->a[5], a0;
    uint16_t d0, d2;

    r->a[7] -= 4u;                             /* 0x0F4F30 link.w a6,#0 */
    wr32(m, r->a[7], old_a6);
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;

    sv_d2 = r->d[2];                           /* 0x0F4F34 movem.l d2,-(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], sv_d2);

    d0 = (uint16_t)(rd16(m, frame_a6 + 0x0Cu) << 1); /* 0x0F4F38-0x0F4F3C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    push_word(m, r, d0);                       /* 0x0F4F3E */
    push_word(m, r, 0x0030u);                  /* 0x0F4F40 */
    push_long(m, r, a5 - 0x7226u);             /* 0x0F4F44 */
    push_long(m, r, rd32(m, frame_a6 + 8u));   /* 0x0F4F48 */
    push_long(m, r, 0x000F4F50u);              /* 0x0F4F4C bsr.w 0x0F4FB4 */
    if (Bb_0F4FB4(m, r) < 0)
        return -1;
    r->a[7] += 0x0Cu;                          /* 0x0F4F50 lea $c(a7),a7 */

    a0 = a5 - 0x7226u;                         /* 0x0F4F54 */
    d2 = (uint16_t)(rd16(m, frame_a6 + 0x0Cu) - 1u); /* 0x0F4F58-0x0F4F5C */
    for (;;) {
        uint8_t b0 = (uint8_t)(rd8(m, a0++) - 0x30u); /* 0x0F4F5E-0x0F4F64 */
        uint8_t b1 = (uint8_t)(rd8(m, a0++) - 0x30u); /* 0x0F4F66-0x0F4F68 */
        uint8_t packed = (uint8_t)((b0 << 4) | b1);   /* 0x0F4F6C */

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | packed;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | b1;
        r->a[7] -= 4u;                         /* 0x0F4F6E movem.l a0,-(a7) */
        wr32(m, r->a[7], a0);
        r->a[7] -= 2u;                         /* 0x0F4F72 move.b d0,-(a7) */
        wr8(m, r->a[7], packed);
        push_long(m, r, 0x000F4F78u);          /* 0x0F4F74 bsr.w 0x0F4F8A */
        if (Bb_0F4F8A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0F4F78 addq.l #2,a7 */
        a0 = rd32(m, r->a[7]);                 /* 0x0F4F7A movem.l (a7)+,a0 */
        r->a[7] += 4u;
        if (d2-- == 0u)                        /* 0x0F4F7E dbra d2 */
            break;
    }
    r->a[0] = a0;                              /* a0 is not saved: it ends past the digits pair loop */
    r->d[2] = sv_d2;                           /* 0x0F4F82 movem.l (a7)+,d2 */
    r->a[6] = rd32(m, frame_a6);               /* 0x0F4F86 unlk a6 */
    r->a[7] = sp + 4u;                         /* 0x0F4F88 rts */
    return 0;
}

/* ROM 0x0F4CEC: send framed score + round packet into console ring buffer. */
static int h_0F4CEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t frame_a6;
    uint8_t hdr;
    int16_t w;

    r->a[7] -= 4u;                             /* 0x0F4CEC link.w a6,#0 */
    wr32(m, r->a[7], r->a[6]);
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;

    hdr = (uint8_t)(rd8(m, frame_a6 + 8u) | 0xB8u); /* 0x0F4CF0-0x0F4CF4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | hdr;
    r->a[7] -= 2u;                             /* 0x0F4CF8 move.b d0,-(a7) */
    wr8(m, r->a[7], hdr);
    push_long(m, r, 0x000F4CFEu);              /* 0x0F4CFA bsr.w 0x0F4F8A */
    if (Bb_0F4F8A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                             /* 0x0F4CFE */

    push_word(m, r, 5u);                       /* 0x0F4D00 */
    push_long(m, r, rd32(m, frame_a6 + 0x0Au)); /* 0x0F4D04 */
    push_long(m, r, 0x000F4D0Cu);              /* 0x0F4D08 bsr.w 0x0F4F30 */
    if (h_0F4F30(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0F4D0C */

    w = (int16_t)rd16(m, frame_a6 + 0x0Eu);    /* 0x0F4D0E-0x0F4D12 ext.l d0 */
    push_word(m, r, 2u);                       /* 0x0F4D14 */
    push_long(m, r, (uint32_t)(int32_t)w);     /* 0x0F4D18 */
    push_long(m, r, 0x000F4D1Eu);              /* 0x0F4D1A bsr.w 0x0F4F30 */
    if (h_0F4F30(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0F4D1E */

    r->a[7] -= 2u;                             /* 0x0F4D20 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000F4D28u);              /* 0x0F4D24 bsr.w 0x0F4F8A */
    if (Bb_0F4F8A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                             /* 0x0F4D28 */

    r->a[6] = rd32(m, frame_a6);               /* 0x0F4D2A unlk a6 */
    r->a[7] = sp + 4u;                         /* 0x0F4D2C rts */
    return 0;
}

static int call_0F4CEC(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                       uint32_t score_off, uint8_t player_idx, uint32_t ret_pc)
{
    uint32_t sv[15];
    uint32_t sp = r->a[7];
    int i;

    for (i = 0; i < 8; i++)
        sv[i] = r->d[i];
    for (i = 0; i < 7; i++)
        sv[8 + i] = r->a[i];
    r->a[7] = sp - 60u;                        /* movem.l d0-d7/a0-a6,-(a7) */
    for (i = 0; i < 15; i++)
        wr32(m, r->a[7] + (uint32_t)(i * 4), sv[i]);

    push_word(m, r, rd16(m, a5 + 0x00F4u));    /* move.w $f4(a5),-(a7) */
    push_long(m, r, rd32(m, a5 + score_off));  /* move.l score,-(a7) */
    r->a[7] -= 2u;                             /* move.b #p,-(a7) */
    wr8(m, r->a[7], player_idx);
    push_long(m, r, ret_pc);                   /* jsr 0x0F4CEC */
    if (h_0F4CEC(m, r) < 0)
        return -1;
    r->a[7] = sp - 60u;                        /* addq.l #8,a7 */

    for (i = 0; i < 8; i++)                    /* movem.l (a7)+,d0-d7/a0-a6 */
        r->d[i] = sv[i];
    for (i = 0; i < 7; i++)
        r->a[i] = sv[8 + i];
    r->a[7] = sp;
    wr8(m, a5 + 0x0200u, 3u);                  /* move.b #3,$200(a5) */
    return 0;
}

int Bb_00ED58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x3280u) == 2u) {          /* 0x00ED58 */
        if (call_0F4CEC(m, r, a5, 0x0230u, 0u, 0x0000ED76u) < 0)
            return -1;
    }
    if (rd8(m, a5 - 0x327Fu) == 2u) {          /* 0x00ED82 */
        if (call_0F4CEC(m, r, a5, 0x0234u, 1u, 0x0000EDA0u) < 0)
            return -1;
    }
    r->a[7] += 4u;                             /* 0x00EDAC rts */
    return 0;
}
