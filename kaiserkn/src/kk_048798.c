/* ROM 0x048798: scale screen X (D2.w) by parallax factor A5+0x5694[D1.w], offset Y (D3.w) by D1.w, draw via 0x04DBB6, and restore D2/D3.w. */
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
    push_word(m, r, saved_d0w);                                    /* 0x04DBB6 move.w d0,-(a7) */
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
                    r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); /* 0x04DBE6 move.w (a7)+,d0 */
                    r->a[7] += 2u;
                    return Kk_003E3C(m, r);                        /* 0x04DBE8 jmp $3e3c.w */
                }
            }
        } else {
            if (d2s > (int16_t)d1w) {                              /* 0x04DBEC..0x04DBEE cmp.w d1,d2 ; ble.b $4dc02 */
                d0w = (uint16_t)((d0w << 4) + d1w + 0x0140u);      /* 0x04DBF0..0x04DBF4 lsl.w #4,d0 ; add.w d1,d0 ; addi.w #$140,d0 */
                r->d[0] = set_word(r->d[0], d0w);
                if (d2s < (int16_t)d0w) {                          /* 0x04DBF8..0x04DBFA cmp.w d0,d2 ; bge.b $4dc02 */
                    r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); /* 0x04DBFC move.w (a7)+,d0 */
                    r->a[7] += 2u;
                    return Kk_003E3C(m, r);                        /* 0x04DBFE jmp $3e3c.w */
                }
            }
        }
    }

    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                 /* 0x04DC02 move.w (a7)+,d0 */
    r->a[7] += 6u;                                                 /* 0x04DC04 rts */
    return 0;
}

int Kk_048798(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    int32_t prod;
    uint32_t d2;
    uint32_t tmp;
    int rc;

    r->a[3] = (uint32_t)(int32_t)(int16_t)d2w;                     /* 0x048798 movea.w d2,a3 */
    r->a[6] = (uint32_t)(int32_t)(int16_t)d3w;                     /* 0x04879A movea.w d3,a6 */
    r->d[3] = set_word(r->d[3], (uint16_t)(d3w + d1w));            /* 0x04879C add.w d1,d3 */

    prod = (int32_t)(int16_t)d2w * (int32_t)(int16_t)rd16(m, r->a[5] + 0x5694u + (int32_t)(int16_t)d1w * 2); /* 0x04879E muls.w $5694(a5,d1.w*2),d2 */
    prod <<= 4;                                                    /* 0x0487A4 asl.l #$4,d2 */
    d2 = ((uint32_t)prod >> 16) | ((uint32_t)prod << 16);          /* 0x0487A6 swap d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)r->d[6])); /* 0x0487A8 add.w d6,d2 */
    r->d[2] = d2;

    push_long(m, r, 0x000487B0u);                                  /* 0x0487AA jsr $4dbb6.l */
    rc = sKk_04DBB6(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[3] = set_word(r->d[3], (uint16_t)r->a[6]);                /* 0x0487B0 move.w a6,d3 */
    tmp = r->d[2];                                                 /* 0x0487B2 exg.l d2,a3 */
    r->d[2] = r->a[3];
    r->a[3] = tmp;
    r->a[7] += 4u;                                                 /* 0x0487B4 rts */
    return 0;
}
