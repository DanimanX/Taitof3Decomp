/* ROM 0x042AC2: player 2 character portrait/scroll/zoom UI task on versus/select screen */
#include "kk_auto.h"

int Kk_042AC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    switch (r->pc) {
    case 0x042B7Eu: goto L_042B7E;
    case 0x042C92u: goto L_042C92;
    default: return -1;
    }

L_042B7E:
    /* 0x042B7E addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x042B80 jsr $42f0a(pc) */
    push_long(m, r, 0x00042B84u);
    if (Kk_042F0A(m, r) != 0) return -1;
    /* 0x042B84 move.b #$30, ([$ffe4, a6]) */
    wr8(m, rd32(m, a6 - 0x1Cu), 0x30u);
    /* 0x042B8C tst.b $4560(a5) ; 0x042B90 bne.w $42cdc */
    if (rd8(m, a5 + 0x4560u) != 0u) goto L_042CDC;
    /* 0x042B94 jsr $42dea(pc) */
    push_long(m, r, 0x00042B98u);
    if (Kk_042DEA(m, r) != 0) return -1;
    goto L_042B98;

L_042B94:
    /* 0x042B94 jsr $42dea(pc) */
    push_long(m, r, 0x00042B98u);
    if (Kk_042DEA(m, r) != 0) return -1;
L_042B98:
    /* 0x042B98 jsr $42e4c(pc) */
    push_long(m, r, 0x00042B9Cu);
    if (Kk_042E4C(m, r) != 0) return -1;
    /* 0x042B9C move.l #$fffa0000, d0 */
    r->d[0] = 0xFFFA0000u;
    /* 0x042BA2 move.l -$8(a6), d6 */
    r->d[6] = rd32(m, a6 - 0x8u);
    /* 0x042BA6 sub.l d6, d0 */
    r->d[0] = r->d[0] - r->d[6];
    /* 0x042BA8 asr.l #$2, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    /* 0x042BAA add.l d0, d6 ; 0x042BAC bpl.b $42bb0 */
    r->d[6] = r->d[6] + r->d[0];
    if ((int32_t)r->d[6] < 0) {
        /* 0x042BAE moveq #$0, d6 */
        r->d[6] = 0u;
    }
    /* 0x042BB0 move.l d6, -$8(a6) */
    wr32(m, a6 - 0x8u, r->d[6]);
    /* 0x042BB4 tst.l -$c(a6) ; 0x042BB8 bne.b $42bc6 */
    if (rd32(m, a6 - 0xCu) == 0u) {
        /* 0x042BBA move.w -$20(a6), d0 */
        uint16_t idx = rd16(m, a6 - 0x20u);
        r->d[0] = set_word(r->d[0], idx);
        /* 0x042BBE tst.b $455a(a5, d0.w) ; 0x042BC4 beq.b $42bfa */
        if (rd8(m, a5 + 0x455Au + (uint32_t)(int16_t)idx) == 0u) goto L_042BFA;
    }
    /* 0x042BC6 move.l #$84000, d0 */
    r->d[0] = 0x00084000u;
    /* 0x042BCC move.l -$c(a6), d1 */
    r->d[1] = rd32(m, a6 - 0xCu);
    /* 0x042BD0 sub.l d1, d0 */
    r->d[0] = r->d[0] - r->d[1];
    /* 0x042BD2 asr.l #$3, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);
    /* 0x042BD4 add.l d0, d1 */
    r->d[1] = r->d[1] + r->d[0];
    /* 0x042BD6 cmpi.l #$70000, d1 ; 0x042BDC ble.b $42be4 */
    if ((int32_t)r->d[1] > 0x00070000) {
        /* 0x042BDE move.l #$70000, d1 */
        r->d[1] = 0x00070000u;
    }
    /* 0x042BE4 move.l d1, -$c(a6) */
    wr32(m, a6 - 0xCu, r->d[1]);
    /* 0x042BE8 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    /* 0x042BEA tst.w -$20(a6) ; 0x042BEE bne.b $42bf6 */
    if (rd16(m, a6 - 0x20u) == 0u) {
        /* 0x042BF0 sub.w d1, -$7edc(a5) */
        uint16_t v = (uint16_t)(rd16(m, a5 - 0x7EDCu) - (uint16_t)(r->d[1] & 0xFFFFu));
        wr16(m, a5 - 0x7EDCu, v);
    } else {
        /* 0x042BF6 sub.w d1, -$7ebc(a5) */
        uint16_t v = (uint16_t)(rd16(m, a5 - 0x7EBCu) - (uint16_t)(r->d[1] & 0xFFFFu));
        wr16(m, a5 - 0x7EBCu, v);
    }

L_042BFA:
    /* 0x042BFA tst.w $455c(a5) ; 0x042BFE beq.b $42c2a */
    if (rd16(m, a5 + 0x455Cu) != 0u) {
        /* 0x042C00..0x042C26 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x042C2A tst.b -$2(a6) ; 0x042C2E beq.b $42c78 */
    if (rd8(m, a6 - 0x2u) != 0u) {
        /* 0x042C30..0x042C70 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x042C78 tst.b $45b9(a5) ; 0x042C7C beq.b $42c8a */
    if (rd8(m, a5 + 0x45B9u) != 0u) {
        /* 0x042C7E move.b #$70, ([$ffe4, a6]) */
        wr8(m, rd32(m, a6 - 0x1Cu), 0x70u);
        /* 0x042C86 st.b -$1(a6) */
        wr8(m, a6 - 0x1u, 0xFFu);
    }
    /* 0x042C8A move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);
    /* 0x042C8E jsr $a86.w */
    push_long(m, r, 0x00042C92u);
    r->pc = 0x000A86u;
    return 0;

L_042C92:
    /* 0x042C92 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x042C94 tst.b -$1(a6) ; 0x042C98 beq.b $42ca8 */
    if (rd8(m, a6 - 0x1u) != 0u) {
        /* 0x042C9A sf.b -$1(a6) */
        wr8(m, a6 - 0x1u, 0u);
        /* 0x042C9E bclr.b #$1, -$14(a6) */
        wr8(m, a6 - 0x14u, (uint8_t)(rd8(m, a6 - 0x14u) & (uint8_t)~0x02u));
        /* 0x042CA4 jsr $42f0a(pc) */
        push_long(m, r, 0x00042CA8u);
        if (Kk_042F0A(m, r) != 0) return -1;
    }
    /* 0x042CA8 cmpi.b #$10, $4562(a5) ; 0x042CAE bne.b $42cb6 */
    if (rd8(m, a5 + 0x4562u) == 0x10u) {
        /* 0x042CB0 tst.w -$20(a6) ; 0x042CB4 beq.b $42cfc */
        if (rd16(m, a6 - 0x20u) == 0u) {
            /* 0x042CFC (no capture reaches it yet, not counted) */
            return -1;
        }
    }
    /* 0x042CB6 cmpi.b #$11, $4562(a5) ; 0x042CBC bne.b $42cc4 */
    if (rd8(m, a5 + 0x4562u) == 0x11u) {
        /* 0x042CBE tst.w -$20(a6) ; 0x042CC2 bne.b $42cfc */
        if (rd16(m, a6 - 0x20u) != 0u) {
            /* 0x042CFC (no capture reaches it yet, not counted) */
            return -1;
        }
    }
    /* 0x042CC4 tst.b $4560(a5) ; 0x042CC8 bne.b $42cdc */
    if (rd8(m, a5 + 0x4560u) != 0u) goto L_042CDC;
    /* 0x042CCA tst.b $4563(a5) ; 0x042CCE bne.b $42d08 */
    if (rd8(m, a5 + 0x4563u) != 0u) {
        /* 0x042D08 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x042CD0 jsr $42dd4(pc) */
    push_long(m, r, 0x00042CD4u);
    if (Kk_042DD4(m, r) != 0) return -1;
    /* 0x042CD4 bne.w $42b04 */
    if ((r->sr & 0x0004u) == 0u) {
        /* 0x042B04 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x042CD8 bra.w $42b94 */
    goto L_042B94;

L_042CDC:
    /* 0x042CDC jsr $42e4c(pc) */
    push_long(m, r, 0x00042CE0u);
    if (Kk_042E4C(m, r) != 0) return -1;
    /* 0x042CE0 move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);
    /* 0x042CE4 jsr $a86.w */
    push_long(m, r, 0x00042CE8u);
    r->pc = 0x000A86u;
    return 0;
}
