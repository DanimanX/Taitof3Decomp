/* ROM 0x04DB6C: multiply sprite parameters from A4-relative fields and store
 * scaled position/attribute bytes into A1-relative output fields. */
#include "kk_auto.h"

int Kk_04DB6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a1 = r->a[1];
    uint32_t d0, d1;

    /* 0x04DB6C: movem.l d0-d1,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    /* 0x04DB70: jsr $1FFA */
    push_long(m, r, 0x04DB74u);
    Kk_001FFA(m, r);

    /* 0x04DB74: move.w $4(a4),d1 */
    d1 = rd16(m, a4 + 4u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (d1 & 0xFFFFu);

    /* 0x04DB78: mulu.w d1,d0 */
    d0 = r->d[0];
    d1 = r->d[1];
    r->d[0] = (uint32_t)((uint16_t)d0) * (uint16_t)d1;

    /* 0x04DB7A: swap d0 */
    d0 = r->d[0];
    r->d[0] = (d0 << 16) | (d0 >> 16);

    /* 0x04DB7C: move.w $6(a4),d1 */
    d1 = rd16(m, a4 + 6u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (d1 & 0xFFFFu);

    /* 0x04DB80: add.w d1,d0 */
    r->d[0] = (uint16_t)(r->d[0] + (uint16_t)r->d[1]);

    /* 0x04DB82: move.w d0,$2(a1) */
    wr16(m, a1 + 2u, (uint16_t)r->d[0]);

    /* 0x04DB86: jsr $1FFA */
    push_long(m, r, 0x04DB8Au);
    Kk_001FFA(m, r);

    /* 0x04DB8A: moveq #$0,d1 */
    r->d[1] = 0u;

    /* 0x04DB8C: move.b $8(a4),d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 8u);

    /* 0x04DB90: mulu.w d1,d0 */
    d0 = r->d[0];
    d1 = r->d[1];
    r->d[0] = (uint32_t)((uint16_t)d0) * (uint16_t)d1;

    /* 0x04DB92: swap d0 */
    d0 = r->d[0];
    r->d[0] = (d0 << 16) | (d0 >> 16);

    /* 0x04DB94: move.b $9(a4),d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 9u);

    /* 0x04DB98: add.w d1,d0 */
    r->d[0] = (uint16_t)(r->d[0] + (uint16_t)r->d[1]);

    /* 0x04DB9A: move.b d0,$5(a1) */
    wr8(m, a1 + 5u, (uint8_t)r->d[0]);

    /* 0x04DB9E: movem.l (a7)+,d0-d1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;  /* rts pops return address */
    return 0;
}
