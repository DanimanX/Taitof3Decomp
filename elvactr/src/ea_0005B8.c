/* ROM 0x0005B8: queue a 0xD0-family serial command with a ten-character field. */
#include "ea_auto.h"
#include <stdbool.h>

/* divu.w #imm,dn */
static void h_divu(const f3mem_t *m, uint32_t *dn, uint16_t divisor)
{
    (void)m;
    uint32_t q = *dn / divisor;
    uint32_t rm = *dn % divisor;
    if (q > 0xFFFFu)
        return;                                  /* overflow: Dn unchanged */
    *dn = (rm << 16) | q;
}

static void format_decimal(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t a6, a0, d5, d7;
    uint32_t d4;
    uint16_t d1, d2, d3;

    push_long(m, r, r->a[6]);                    /* 0x0007A6+4 link.w a6,#$0 */
    a6 = r->a[7];
    push_movem(m, r, 0x01BEu);                   /* movem.l d1-d5/d7/a0,-(a7) */
    d7 = rd32(m, a6 + 0x08u);                    /* move.l $8(a6),d7 */
    a0 = rd32(m, a6 + 0x0Cu);                    /* movea.l $c(a6),a0 */
    d1 = rd16(m, a6 + 0x10u);                    /* move.w $10(a6),d1 */
    d2 = rd16(m, a6 + 0x12u);                    /* move.w $12(a6),d2 */

    h_divu(m, &d7, 0x2710u);                     /* divu.w #$2710,d7 */
    d5 = d7 & 0xFFFFu;                           /* clr.l d5 ; move.w d7,d5 */
    d7 &= 0xFFFF0000u;                           /* clr.w d7 */
    d7 = (d7 << 16) | (d7 >> 16);                /* swap d7 */
    d3 = 8;                                      /* moveq #$8,d3 */
    d4 = 1000;                                   /* move.l #$3e8,d4 */

L_DIV:
    h_divu(m, &d5, d4);                          /* divu.w d4,d5 */
    if ((uint16_t)d5 > 0u)                       /* cmpi.w #$0,d5 ; bhi */
        goto L_EMIT;
    if (d3 <= 1)                                 /* cmpi.w #$1,d3 ; ble */
        goto L_EMIT;
    d3--;                                        /* subq.w #$1,d3 */
    if (d3 != 4) {                               /* cmpi.w #$4,d3 ; bne */
        h_divu(m, &d4, 10u);                     /* divu.w #$a,d4 */
        d4 &= 0xFFFFu;                           /* andi.l #$ffff,d4 */
        d5 &= 0xFFFF0000u;                       /* clr.w d5 */
        d5 = (d5 << 16) | (d5 >> 16);            /* swap d5 */
        goto L_DIV;
    }
    d4 = 1000;                                   /* move.l #$3e8,d4 */
    d5 = d7;                                     /* move.l d7,d5 */
    goto L_DIV;

L_EMIT:
    d2 = (uint16_t)(d2 - d3);                    /* sub.w d3,d2 */
    while ((int16_t)d2 > 0) {                    /* cmpi.w #$0,d2 ; ble */
        wr8(m, a0, (uint8_t)d1); a0++;           /* move.b d1,(a0)+ */
        d2--;                                    /* subq.w #$1,d2 */
    }

L_DIGIT:
    d5 = (d5 & 0xFFFF0000u) | ((uint16_t)(d5 | 0x30u));  /* ori.w #$30,d5 */
    wr8(m, a0, (uint8_t)d5); a0++;               /* move.b d5,(a0)+ */
    if (d3 <= 1)                                 /* cmpi.w #$1,d3 ; ble */
        goto L_END;
    d3--;                                        /* subq.w #$1,d3 */
    if (d3 != 4) {                               /* cmpi.w #$4,d3 ; bne */
        h_divu(m, &d4, 10u);                     /* divu.w #$a,d4 */
        d4 &= 0xFFFFu;
        d5 &= 0xFFFF0000u;
        d5 = (d5 << 16) | (d5 >> 16);
    } else {
        d4 = 1000;                               /* move.l #$3e8,d4 */
        d5 = d7;                                 /* move.l d7,d5 */
    }
    h_divu(m, &d5, d4);                          /* divu.w d4,d5 */
    goto L_DIGIT;

L_END:
    wr8(m, a0, 0u);                              /* move.b #$0,(a0)+ */
    a0++;

    /* movem.l (a7)+,d1-d5/d7/a0 ; unlk a6 ; rts */
    r->d[1] = rd32(m, a6 - 28u);
    r->d[2] = rd32(m, a6 - 24u);
    r->d[3] = rd32(m, a6 - 20u);
    r->d[4] = rd32(m, a6 - 16u);
    r->d[5] = rd32(m, a6 - 12u);
    r->d[7] = rd32(m, a6 - 8u);
    r->a[0] = rd32(m, a6 - 4u);
    r->a[6] = rd32(m, a6);                       /* unlk */
    r->a[7] = sp + 4u;                           /* rts pops the caller's PC */
}

/* 0x00077C: append the byte pushed at 4(SP) to the 128-byte sound cue ring at
 * A5-0x8000 (0x400000), indexed by A5-0x7F80 (0x400080). The ring is full when
 * the next index equals the read index A5-0x7F7E (0x400082); D0 = 1 when the
 * byte was queued, 0 when it was dropped. */
static void queue_byte(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint16_t idx;

    r->a[0] = a5 - 0x8000u;                              /* 0x00077C lea -$8000(a5),a0 */
    d0 = set_word(d0, rd16(m, a5 - 0x7F80u));            /* 0x000780 move.w -$7f80(a5),d0 */
    idx = (uint16_t)d0;
    wr8(m, (a5 - 0x8000u) + (uint32_t)(int32_t)(int16_t)idx,
        rd8(m, r->a[7] + 4u));                           /* 0x000784 move.b $4(a7),(a0,d0.w) */
    d0 = set_word(d0, (uint16_t)(idx + 1u));             /* 0x00078A addq.w #1,d0 */
    if ((uint16_t)d0 == 0x0080u)                         /* 0x00078C cmpi.w #$80 */
        d0 = 0u;                                         /* 0x000792 moveq #0,d0 */
    if ((uint16_t)d0 == rd16(m, a5 - 0x7F7Eu)) {         /* 0x000794 cmp.w -$7f7e(a5),d0 */
        d0 = 0u;                                         /* 0x00079A moveq #0,d0 (full) */
    } else {
        wr16(m, a5 - 0x7F80u, (uint16_t)d0);             /* 0x00079E */
        d0 = 1u;                                         /* 0x0007A2 moveq #1,d0 */
    }
    r->d[0] = d0;
    r->a[7] += 4u;                                       /* 0x0007A4 rts */
}

/* 0x000722: format a decimal value and queue packed pairs of digits. */
static void queue_decimal(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    push_long(m, r, r->d[2]);

    /* 0x00072A: pass value, scratch buffer, fill byte and field width. */
    uint32_t scratch = r->a[5] - 0x7F7Cu;
    uint16_t pairs = rd16(m, r->a[6] + 12u);
    r->d[0] = set_word(r->d[0], (uint16_t)(pairs * 2u));
    push_word(m, r, (uint16_t)r->d[0]);
    push_word(m, r, 0x30u);
    push_long(m, r, scratch);
    push_long(m, r, rd32(m, r->a[6] + 8u));
    push_long(m, r, 0x000742u);
    format_decimal(m, r);
    r->a[7] += 12u;

    /* 0x000746: read two ASCII digits per output byte. */
    r->a[0] = scratch;
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, r->a[6] + 12u) - 1u));
    do {
        uint8_t high = (uint8_t)(rd8(m, r->a[0]++) - 0x30u);
        uint8_t low = (uint8_t)(rd8(m, r->a[0]++) - 0x30u);
        uint8_t packed = (uint8_t)((high << 4) | low);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | low;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | packed;
        push_long(m, r, r->a[0]);
        r->a[7] -= 2u;
        wr8(m, r->a[7], packed);
        push_long(m, r, 0x00076Au);
        queue_byte(m, r);
        r->a[0] = rd32(m, r->a[7] + 2u);
        r->a[7] += 6u;
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));
    } while ((uint16_t)r->d[2] != 0xFFFFu);

    /* 0x000774: restore D2 and unlink. */
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] = r->a[6];
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

int Ea_0005B8(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0005B8: link and queue the command byte. */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    uint8_t cmd = rd8(m, r->a[6] + 8u) | 0xD0u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | cmd;
    r->a[7] -= 2u;
    wr8(m, r->a[7], cmd);
    push_long(m, r, 0x0005CAu);
    queue_byte(m, r);
    r->a[7] += 2u;

    /* 0x0005CC: emit characters until NUL, then pad at 0x0005F6. */
    r->d[1] = 9u;
    r->a[0] = rd32(m, r->a[6] + 10u);
    bool padding = false;
    do {
        uint8_t ch = 0;
        if (!padding)
            ch = rd8(m, r->a[0]++);
        if (ch == 0)
            padding = true;
        r->d[0] = (uint32_t)(int32_t)(int16_t)((r->d[0] & 0xFF00u) |
                                              (padding ? 0x20u : ch));
        if (!padding)
            push_long(m, r, r->a[0]);
        push_long(m, r, r->d[1]);
        push_word(m, r, 1u);
        push_long(m, r, r->d[0]);
        push_long(m, r, padding ? 0x00060Au : 0x0005E8u);
        queue_decimal(m, r);
        r->d[1] = rd32(m, r->a[7] + 6u);
        r->a[7] += 10u;
        if (!padding) {
            r->a[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
    } while ((uint16_t)r->d[1] != 0xFFFFu);

    /* 0x000614: queue the terminator and unlink. */
    r->a[7] -= 2u;
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00061Cu);
    queue_byte(m, r);
    r->a[7] = r->a[6];
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 8u;
    return 0;
}
