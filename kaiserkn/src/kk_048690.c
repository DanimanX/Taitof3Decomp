/* ROM 0x048690: draw HUD bar/gauge foreground and background sprite pieces for A2/A4 via bounds-checked helper 0x04DBB6 -> Kk_003E3C. */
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
            /* 0x04DBD2 (no capture reaches it yet, not counted) */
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
            /* 0x04DBEC (no capture reaches it yet, not counted) */
            if (d2s > (int16_t)d1w) {
                d0w = (uint16_t)((d0w << 4) + d1w + 0x0140u);
                r->d[0] = set_word(r->d[0], d0w);
                if (d2s < (int16_t)d0w) {
                    r->d[0] = set_word(r->d[0], saved_d0w);
                    return Kk_003E3C(m, r);
                }
            }
        }
    }

    /* 0x04DC02 (no capture reaches it yet, not counted) */
    r->d[0] = set_word(r->d[0], saved_d0w);
    r->a[7] += 4u;
    return 0;
}

int Kk_048690(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint16_t a2_w4 = rd16(m, a2 + 4u);
    uint16_t d2w, d6w, d7w, d0w;
    uint32_t d4;

    d2w = (uint16_t)(r->d[2] + a2_w4);                             /* 0x048690 add.w $4(a2),d2 */
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x0004869Au);                                  /* 0x048694 jsr $4dbb6.l */
    if (sKk_04DBB6(m, r) < 0) {
        return -1;
    }

    d2w = (uint16_t)(r->d[2] - a2_w4 - 8u);                        /* 0x04869A..0x04869E sub.w $4(a2),d2 ; subq.w #$8,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d6w = (uint16_t)(r->d[6] - 6u);                                /* 0x0486A0 subq.w #$6,d6 */
    r->d[6] = set_word(r->d[6], d6w);
    d7w = (uint16_t)(r->d[7] - 0x0010u);                           /* 0x0486A2 subi.w #$10,d7 */
    r->d[7] = set_word(r->d[7], d7w);
    if ((int16_t)(d7w + 0x0010u) <= 0x0010) {                                       /* 0x0486A6 ble.b $486d6 */
        r->a[7] += 4u;                                             /* 0x0486D6 rts */
        return 0;
    }
    /* 0x0486A8 (no capture reaches it yet, not counted) */
    if ((int16_t)d6w >= 0x00A0) {
        r->a[7] += 4u;
        return 0;
    }

    d4 = 0u;
    r->d[4] = d4;
    d0w = (uint16_t)(d6w - d7w);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 0) {
        r->a[7] += 4u;
        return 0;
    }

    d0w = (uint16_t)(d0w + d0w);
    d4 = ((uint32_t)(uint8_t)d0w) << 16;
    r->d[4] = d4;

    d0w = (uint16_t)(rd16(m, a4 + 0x12u) + rd16(m, a2 + 2u));
    r->d[0] = set_word(r->d[0], d0w);
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x10u));
    d2w = (uint16_t)(d2w - 8u + a2_w4);
    r->d[2] = set_word(r->d[2], d2w);
    return sKk_04DBB6(m, r);
}
