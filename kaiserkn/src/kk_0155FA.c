/* ROM 0x0155FA: run fighter AI check, cancel to 0x0153A4 if A2+1 bit 5 is set, else check close throw (0x007A58), play sound 0xAD, pick animation 0x21 or 0x17 by forward distance > 0x48, and tail-jump to 0x005B72. */
#include "kk_auto.h"

/* ROM 0x007A58: check whether the grounded opponent can be thrown. */
static int check_ground_throw(const f3mem_t *m, f3regs_t *r)
{
    uint32_t fighter = r->a[2];
    uint32_t target = rd32(m, fighter + 0x6Cu);                /* 0x007A58 */
    uint8_t flags = rd8(m, target);
    r->a[3] = target;
    if ((flags & 0x80u) ||                                    /* 0x007A5C..0x007A62 */
        ((flags & 0x10u) && rd16(m, target + 0x1Au)) ||      /* 0x007A64..0x007A70 */
        ((uint16_t)r->d[1] != 3u && (rd8(m, target + 1u) & 4u)) || /* 0x007A72..0x007A7E */
        (flags & 4u) || rd16(m, target + 0xA6u))             /* 0x007A80..0x007A8C */
        goto reject;

    uint16_t mode = (uint16_t)r->d[1];
    if ((int16_t)mode < 2) {                                 /* 0x007A8E..0x007A90, 0x007AC8..0x007ACC */
        uint8_t direction = (uint8_t)(~rd8(m, fighter + 0x67u) & 0xFu);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | direction;       /* 0x007A92..0x007A98, 0x007ACE..0x007AD4 */
        if (direction != 4u && direction != 8u)              /* 0x007A9C..0x007AA6, 0x007AD8..0x007AE2 */
            goto reject;
    }
    uint8_t facing;
    if (mode == 0u) {
        facing = (uint8_t)r->d[1] == 8u;                     /* 0x007AA0..0x007AA6 */
    } else {
        uint16_t dx = rd16(m, fighter + 4u) - rd16(m, target + 4u);
        r->d[2] = set_word(r->d[2], dx);                     /* 0x007AE6..0x007AEA */
        facing = (int16_t)dx >= 0;                           /* 0x007AEE */
    }
    wr8(m, fighter + 0xCu, (rd8(m, fighter + 0xCu) & 0xFEu) | facing); /* 0x007AA8 / 0x007AB8 / 0x007AF0 */
    wr8(m, target + 0x84u, (rd8(m, target + 0x84u) & 0xFEu) | (facing ^ 1u)); /* 0x007AAE / 0x007ABE / 0x007AF6 */

    push_word(m, r, rd16(m, target + 0x14u));                 /* 0x007B4A */
    push_long(m, r, 0x007B52u);                              /* 0x007B4E */
    if (Kk_000B98(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x007B52 */
    push_word(m, r, 0x10u);                                  /* 0x007B54 */
    push_long(m, r, 0x007B5Cu);                              /* 0x007B58 */
    if (Kk_000B56(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x007B5C */
    wr8(m, fighter + 2u, rd8(m, fighter + 2u) & 0xEFu);      /* 0x007B5E */
    wr16(m, target + 0x12u, 0x10u);                          /* 0x007B64 */
    if (rd16(m, target + 0x14u) != 6u)                       /* 0x007B6A..0x007B70 */
        wr16(m, target + 0x12u, 0x12u);                      /* 0x007B72 */
    uint32_t scripts = rd32(m, 0x08B250u + (uint32_t)((int16_t)r->d[0] * 4)); /* 0x007B76..0x007B7C */
    uint16_t character = rd16(m, target + 0x56u);             /* 0x007B80 */
    r->d[0] = set_word(r->d[0], character);
    r->a[1] = rd32(m, scripts + (uint32_t)((int16_t)character * 4)); /* 0x007B84 */
    r->a[7] += 4u;                                          /* 0x007B88 */
    return 0;

reject:
    r->d[0] = UINT32_MAX;                                   /* 0x007A54 */
    r->a[7] += 4u;                                          /* 0x007A56 */
    return 0;
}

int Kk_0155FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int16_t dist;

    if ((rd8(m, a2 + 0u) & 0x80u) != 0u) {                         /* 0x0155FA..0x015600 btst.b #$7,$0(a2) ; bne.w $158f6 */
        r->pc = 0x0158F6u;                                     /* goes on in the file of 0x0158F6 */
        return 0;
    }

    push_long(m, r, 0x00015608u);                                  /* 0x015604 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x015608..0x01560E btst.b #$5,$1(a2) ; beq.b $1561a */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x015610 bclr.b #$5,$1(a2) */
        { r->pc = 0x0153A4u; return 0; }                                                  /* 0x015616 bra.w $153a4 (tail jump, stack untouched) */
    }

    push_long(m, r, 0x0001561Eu);                                  /* 0x01561A jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    dist = (int16_t)(uint16_t)r->d[0];                             /* 0x01561E..0x015622 cmpi.w #$44,d0 ; bgt.b $15632 */
    if (dist <= 0x0044) {
        r->d[0] = 0x0Eu;                                           /* 0x015624 moveq #$e,d0 */
        r->d[1] = 0u;                                              /* 0x015626 moveq #$0,d1 */
        push_long(m, r, 0x0001562Cu);                              /* 0x015628 jsr $7a58.w */
        if (check_ground_throw(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x01562C..0x01562E tst.w d0 ; bpl.w $161d8 */
            r->pc = 0x0161D8u;                                     /* the throw: another routine (stack untouched) */
            return 0;
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x015632 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x015636 move.w #$ad,d0 */
    push_long(m, r, 0x00015640u);                                  /* 0x01563A jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015640 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00015648u);                                  /* 0x015644 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0001564Cu);                                  /* 0x015648 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    dist = (int16_t)(uint16_t)r->d[0];                             /* 0x01564C..0x015650 cmpi.w #$48,d0 ; ble.b $1565c */
    if (dist > 0x0048) {
        wr16(m, a2 + 0x5Au, 0x0021u);                              /* 0x015652 move.w #$21,$5a(a2) */
        return Kk_005B7A(m, r);                                    /* 0x015658 jmp $5b72.w (same as 0x005B7A: moveq #4,d7 ; bra $5b7c) */
    }

    wr16(m, a2 + 0x5Au, 0x0017u);                                  /* 0x01565C move.w #$17,$5a(a2) */
    return Kk_005B7A(m, r);                                        /* 0x015662 jmp $5b72.w (same as 0x005B7A: moveq #4,d7 ; bra $5b7c) */
}
