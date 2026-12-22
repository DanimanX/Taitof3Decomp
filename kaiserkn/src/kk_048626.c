/* ROM 0x048626: draw HUD foreground/background gauge piece for A4/A2 via 0x04DBB6 and tail into Kk_048690. */
#include "kk_auto.h"

/* ROM 0x04DBB6: look up sprite entry D0.w in 0x0A3FC4 table (stride 8), clip against horizontal bounds [D2.w], and tail-call Kk_003E3C if visible. */
static int sKk_04DBB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x000A3FC4u;                                     /* 0x04DBB8 lea.l $a3fc4.l,a0 */
    uint16_t saved_d0w = (uint16_t)r->d[0];                        /* 0x04DBB6 move.w d0,-(a7) */
    int32_t idx = (int32_t)(int16_t)saved_d0w;
    uint16_t d1w = rd16(m, a0 + (uint32_t)(idx * 8 + 4));          /* 0x04DBBE move.w $4(a0,d0.w*8),d1 */
    uint16_t d0w = (uint16_t)(int16_t)(int8_t)rd8(m, rd32(m, a0 + (uint32_t)(idx * 8))); /* 0x04DBC2..0x04DBC6 move.b ([a0,d0.w*8]),d0 ; ext.w d0 */
    int16_t d2s = (int16_t)(uint16_t)r->d[2];

    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], d1w);
    d0w = (uint16_t)(d0w + 1u);                                    /* 0x04DBC8 addq.w #$1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                               /* 0x04DBCA beq.b $4dc02 */
        if ((r->d[5] & 0x0100u) != 0u) {                           /* 0x04DBCC..0x04DBD0 btst #$8,d5 ; beq.b $4dbec */
            d0w = (uint16_t)(-((int16_t)((uint16_t)(d0w << 4) + d1w))); /* 0x04DBD2..0x04DBD6 lsl.w #4,d0 ; add.w d1,d0 ; neg.w d0 */
            r->d[0] = set_word(r->d[0], d0w);
            if (d2s > (int16_t)d0w) {                              /* 0x04DBD8..0x04DBDA cmp.w d0,d2 ; ble.b $4dc02 */
                d1w = (uint16_t)((-(int16_t)d1w) + 0x0140);        /* 0x04DBDC..0x04DBDE neg.w d1 ; addi.w #$140,d1 */
                r->d[1] = set_word(r->d[1], d1w);
                if (d2s < (int16_t)d1w) {                          /* 0x04DBE2..0x04DBE4 cmp.w d1,d2 ; bge.b $4dc02 */
                    r->d[0] = set_word(r->d[0], saved_d0w);        /* 0x04DBE6 move.w (a7)+,d0 */
                    return Kk_003E3C(m, r);                        /* 0x04DBE8 jmp $3e3c.w */
                }
            }
        } else {
            if (d2s > (int16_t)d1w) {                              /* 0x04DBEC..0x04DBEE cmp.w d1,d2 ; ble.b $4dc02 */
                d0w = (uint16_t)((d0w << 4) + d1w + 0x0140u);
                r->d[0] = set_word(r->d[0], d0w);
                if (d2s < (int16_t)d0w) {
                    r->d[0] = set_word(r->d[0], saved_d0w);
                    return Kk_003E3C(m, r);
                }
            }
        }
    }

    r->d[0] = set_word(r->d[0], saved_d0w);                        /* 0x04DC02 move.w (a7)+,d0 */
    r->a[7] += 4u;
    return 0;
}

int Kk_048626(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d2 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 4u);    /* 0x048626 movem.w $4(a4),d2-d3/d5 */
    uint32_t d3 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 6u);
    uint32_t d5 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 8u);
    uint16_t d2w, d3w, d5w, d6w, d7w, d1w, d0w;
    uint32_t d4;

    d2w = (uint16_t)((uint16_t)d2 - rd16(m, a5 - 0x7EC4u));        /* 0x04862C sub.w -$7ec4(a5),d2 */
    d6w = d2w;                                                     /* 0x048630 move.w d2,d6 */
    d2 = (uint32_t)((int32_t)(int16_t)d2w * 0x1C00);               /* 0x048632 muls.w #$1c00,d2 */
    d2 <<= 4;                                                      /* 0x048636 lsl.l #$4,d2 */
    d2 = (d2 << 16) | (d2 >> 16);                                  /* 0x048638 swap d2 */
    d7w = (uint16_t)d2;                                            /* 0x04863A move.w d2,d7 */
    d2w = (uint16_t)(d7w + 0x00A0u);                               /* 0x04863C addi.w #$a0,d2 */
    d3w = (uint16_t)((uint16_t)d3 - rd16(m, a5 - 0x7ECCu));        /* 0x048640 sub.w -$7ecc(a5),d3 */
    d1w = (uint16_t)(d2w + 7u);                                    /* 0x048644..0x048646 move.w d2,d1 ; addq.w #7,d1 */
    r->d[2] = set_word(d2, d2w);
    r->d[3] = set_word(d3, d3w);
    r->d[5] = d5;
    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);
    if (d1w < 0x0151u) {                                           /* 0x048648..0x04864C subi.w #$151,d1 ; bcc.b $48666 */
        r->d[1] = set_word(r->d[1], (uint16_t)(d1w - 0x0151u));
        r->d[4] = 0x00000060u;                                     /* 0x04864E moveq #$60,d4 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Au));          /* 0x048650 move.w $a(a4),d0 */
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 8u));             /* 0x048654 move.w $8(a4),d5 */
        d2w = (uint16_t)(d2w + rd16(m, a2 + 4u));                  /* 0x048658 add.w $4(a2),d2 */
        r->d[2] = set_word(r->d[2], d2w);
        push_long(m, r, 0x00048662u);                              /* 0x04865C jsr $4dbb6.l */
        if (sKk_04DBB6(m, r) < 0) {
            return -1;
        }
        d2w = (uint16_t)(r->d[2] - rd16(m, a2 + 4u));              /* 0x048662 sub.w $4(a2),d2 */
        r->d[2] = set_word(r->d[2], d2w);
    } else {
        r->d[1] = set_word(r->d[1], (uint16_t)(d1w - 0x0151u));
    }

    d6w = (uint16_t)(d6w + 3u);                                    /* 0x048666 addq.w #$3,d6 */
    d7w = (uint16_t)(d7w + 8u);                                    /* 0x048668 addq.w #$8,d7 */
    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);
    if ((int16_t)(d7w - 8u) >= -8 || (int16_t)d6w <= (int16_t)0xFF60u) {   /* 0x04866A..0x048670 bge.b $486a0 ; cmpi.w #$ff60,d6 ; ble.b $486a0 */
        goto L_0486A0;
    }

    d4 = 0u;                                                       /* 0x048672 moveq #0,d4 */
    r->d[4] = d4;
    d0w = (uint16_t)(d7w - d6w);                                   /* 0x048674..0x048676 move.w d7,d0 ; sub.w d6,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 0) {                                       /* 0x048678 bpl.b $486a0 */
        goto L_0486A0;
    }

    d0w = (uint16_t)(d0w + d0w);                                   /* 0x04867C add.w d0,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d4 = ((uint32_t)(uint8_t)d0w) << 16;                           /* 0x04867A..0x048680 swap d4 ; add.w d0,d0 ; move.b d0,d4 ; swap d4 */
    r->d[4] = d4;

    d0w = (uint16_t)(rd16(m, a4 + 0x0Eu) + rd16(m, a2 + 2u));      /* 0x048682..0x048686 move.w $e(a4),d0 ; add.w $2(a2),d0 */
    d5w = rd16(m, a4 + 0x0Cu);                                     /* 0x04868A move.w $c(a4),d5 */
    d2w = (uint16_t)(d2w + 8u);                                    /* 0x04868E addq.w #$8,d2 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[2] = set_word(r->d[2], d2w);
    return Kk_048690(m, r);

L_0486A0:
    /* 0x0486A0..0x0486D6 (shared tail inside Kk_048690) */
    d6w = (uint16_t)(d6w - 6u);
    r->d[6] = set_word(r->d[6], d6w);
    d7w = (uint16_t)(d7w - 0x0010u);
    r->d[7] = set_word(r->d[7], d7w);
    if ((int16_t)(d7w + 0x0010u) <= 0x0010 || (int16_t)d6w >= 0x00A0) {
        r->a[7] += 4u;
        return 0;
    }
    r->d[4] = 0u;
    d0w = (uint16_t)(d6w - d7w);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 0) {
        r->a[7] += 4u;
        return 0;
    }
    d0w = (uint16_t)(d0w + d0w);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[4] = ((uint32_t)(uint8_t)d0w) << 16;
    d0w = (uint16_t)(rd16(m, a4 + 0x12u) + rd16(m, a2 + 2u));
    r->d[0] = set_word(r->d[0], d0w);
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x10u));
    d2w = (uint16_t)(d2w - 8u + rd16(m, a2 + 4u));
    r->d[2] = set_word(r->d[2], d2w);
    return sKk_04DBB6(m, r);
}
