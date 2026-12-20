/* ROM 0x024780: conditionally call Kk_003E34 twice on an object (A2), using
 * fields from A2 and A4 to set up D0-D5 each time. */
#include "kk_auto.h"

int Kk_024780(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    int16_t  v;

    /* 0x024780: move.w $2(a4),d0 */
    v = (int16_t)rd16(m, a4 + 2u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)v;

    /* 0x024784: bmi.w $24802 */
    if ((int16_t)(r->d[0] & 0xFFFFu) < 0)
        goto rts;

    /* 0x024788: add.w $16(a2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)(r->d[0] & 0xFFFFu) + (uint16_t)rd16(m, a2 + 0x16u));

    /* 0x02478C: move.w d0,$18(a2) */
    wr16(m, a2 + 0x18u, (uint16_t)r->d[0]);

    /* 0x024790: move.w $4(a2),d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)(int16_t)rd16(m, a2 + 4u);

    /* 0x024794: move.w $8(a2),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)(int16_t)rd16(m, a2 + 8u);

    /* 0x024798: add.w $4c(a2),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)(r->d[3] & 0xFFFFu) + (uint16_t)rd16(m, a2 + 0x4Cu));

    /* 0x02479C: moveq #$0,d4 */
    r->d[4] = 0u;

    /* 0x02479E: move.w $10(a2),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint32_t)(int16_t)rd16(m, a2 + 0x10u);

    /* 0x0247A2: move.w $12(a2),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)(int16_t)rd16(m, a2 + 0x12u);

    /* 0x0247A6: or.w $c(a2),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)(r->d[5] & 0xFFFFu) | (uint16_t)rd16(m, a2 + 0x0Cu));

    /* 0x0247AA: move.w $4(a4),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)(int16_t)rd16(m, a4 + 4u);

    /* 0x0247AE: eor.w d1,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)(r->d[5] & 0xFFFFu) ^ (uint16_t)(r->d[1] & 0xFFFFu));

    /* 0x0247B0: jsr $3e34.w */
    push_long(m, r, 0x0247B4u);
    Kk_003E34(m, r);

    /* 0x0247B4: cmpi.w #$1d,$14(a2) */
    if ((int16_t)rd16(m, a2 + 0x14u) != 0x001D)
        goto rts;

    /* 0x0247BC: cmpi.w #$3,$58(a2) */
    if ((int16_t)rd16(m, a2 + 0x58u) <= 3)
        goto rts;

    /* 0x0247C4: tst.b $1(a2) */
    if (rd8(m, a2 + 1u) == 0)
        goto rts;

    /* 0x0247CA: move.w $46(a2),d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)(int16_t)rd16(m, a2 + 0x46u);

    /* 0x0247CE: move.w $26(a2),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)(int16_t)rd16(m, a2 + 0x26u);

    /* 0x0247D2: btst.b #$0,$63(a2) */
    if (rd8(m, a2 + 0x63u) & 1u) {
        /* 0x0247DA: move.w $4a(a2),d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)(int16_t)rd16(m, a2 + 0x4Au);
        /* 0x0247DE: move.w $2a(a2),d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)(int16_t)rd16(m, a2 + 0x2Au);
    }

    /* 0x0247E2: move.w $18(a2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)(int16_t)rd16(m, a2 + 0x18u);

    /* 0x0247E6: add.w $4c(a2),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)(r->d[3] & 0xFFFFu) + (uint16_t)rd16(m, a2 + 0x4Cu));

    /* 0x0247EA: moveq #$0,d4 */
    r->d[4] = 0u;

    /* 0x0247EC: move.w $10(a2),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint32_t)(int16_t)rd16(m, a2 + 0x10u);

    /* 0x0247F0: move.w $12(a2),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)(int16_t)rd16(m, a2 + 0x12u);

    /* 0x0247F4: or.w $c(a2),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)(r->d[5] & 0xFFFFu) | (uint16_t)rd16(m, a2 + 0x0Cu));

    /* 0x0247F8: move.w $4(a4),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)(int16_t)rd16(m, a4 + 4u);

    /* 0x0247FC: eor.w d1,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)(r->d[5] & 0xFFFFu) ^ (uint16_t)(r->d[1] & 0xFFFFu));

    /* 0x0247FE: jsr $3e34.w */
    push_long(m, r, 0x024802u);
    Kk_003E34(m, r);

rts:
    /* 0x024802: rts */
    r->a[7] = sp + 4u;
    return 0;
}
