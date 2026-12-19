/* ROM 0x04E4E0: scan 16 objects (stride 0x18 from A2+4) for a negative word flag,
 * then initialize the found object's animation/physics fields from A5 globals. */
#include "kk_auto.h"

int Kk_04E4E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    int i;
    uint32_t d0, d1;
    int32_t v;

    /* 0x04E4E0: moveq #$f, d0 */
    /* 0x04E4E2: lea.l $4(a2), a0 */
    a0 = a2 + 4u;

    /* 0x04E4E6..0x04E4F2: loop 16 times (dbra d0, label) */
    for (i = 15; ; i--) {
        /* 0x04E4E6: tst.w (a0) */
        v = (int16_t)rd16(m, a0);
        if (v < 0) {
            goto found;
        }
        /* 0x04E4EA: lea.l $18(a0), a0 */
        a0 += 0x18u;
        if (i == 0) {
            /* 0x04E4F2: rts */
            r->a[7] = r->a[7] + 4u;
            return 0;
        }
    }

found:
    /* 0x04E4F4: clr.w (a0) */
    wr16(m, a0, 0u);

    /* 0x04E4F6: move.w #$f42, $e(a0) */
    wr16(m, a0 + 0x0Eu, 0x0F42u);

    /* 0x04E4FC: btst.b #$1, $3(a2) */
    if (rd8(m, a2 + 3u) & 0x02u) {
        goto bit1_set;
    }

    /* 0x04E504: sf.b $16(a0) */
    wr8(m, a0 + 0x16u, 0u);

    /* 0x04E508: move.b $5e9a(a5), d0 */
    d0 = rd8(m, a5 + 0x5E9Au);

    /* 0x04E50C: andi.w #$1f, d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | (d0 & 0x001Fu);

    /* 0x04E510: btst.b #$0, $3(a2) */
    if (rd8(m, a2 + 3u) & 0x01u) {
        /* 0x04E518: addi.w #$60, d0 */
        d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)((d0 + 0x0060u) & 0xFFFFu);
    }
    goto after_branch;

bit1_set:
    /* 0x04E51E: st.b $16(a0) */
    wr8(m, a0 + 0x16u, 0xFFu);

    /* 0x04E522: moveq #$0, d0 */
    d0 = 0u;

    /* 0x04E524: move.b $5e9a(a5), d0 */
    d0 = rd8(m, a5 + 0x5E9Au);

    /* 0x04E528: addi.w #$100, d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)((d0 + 0x0100u) & 0xFFFFu);

after_branch:
    /* 0x04E52C: addi.w #$100, d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)((d0 + 0x0100u) & 0xFFFFu);

    /* 0x04E530: move.w d0, $2(a0) */
    wr16(m, a0 + 0x02u, (uint16_t)d0);

    /* 0x04E534: move.l #$10000, d1 */
    d1 = 0x00010000u;

    /* 0x04E53A: divs.w d0, d1 */
    {
        int32_t dividend = (int32_t)d1;
        int16_t divisor = (int16_t)d0;
        if (divisor != 0) {
            int32_t quotient = dividend / divisor;
            if (quotient >= -32768 && quotient <= 32767) {
                d1 = ((uint32_t)(dividend % divisor) << 16) | ((uint32_t)quotient & 0xFFFFu);
            }
        }
    }

    /* 0x04E53C: neg.w d1 */
    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)(-(int16_t)d1);

    /* 0x04E53E: addi.w #$100, d1 */
    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)((d1 + 0x0100u) & 0xFFFFu);

    /* 0x04E542: move.b d1, $c(a0) */
    wr8(m, a0 + 0x0Cu, (uint8_t)d1);

    /* 0x04E546: move.b d1, $d(a0) */
    wr8(m, a0 + 0x0Du, (uint8_t)d1);

    /* 0x04E54A: move.l #$ffffc000, $8(a0) */
    wr32(m, a0 + 0x08u, 0xFFFFC000u);

    /* 0x04E552: clr.l $10(a0) */
    wr32(m, a0 + 0x10u, 0u);

    /* 0x04E556: move.w #$f600, d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | 0xF600u;

    /* 0x04E55A: move.w $5e9c(a5), d1 */
    d1 = rd16(m, a5 + 0x5E9Cu);

    /* 0x04E55E: andi.w #$1ff, d1 */
    d1 = (r->d[1] & 0xFFFF0000u) | (d1 & 0x01FFu);

    /* 0x04E562: subi.w #$80, d1 */
    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)((d1 - 0x0080u) & 0xFFFFu);

    /* 0x04E566: tst.b $2(a2) */
    if (rd8(m, a2 + 2u) == 0) {
        /* 0x04E56C: neg.w d0 */
        d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)(-(int16_t)d0);
        /* 0x04E56E: neg.w d1 */
        d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)(-(int16_t)d1);
    }

    /* 0x04E570: move.w d0, $14(a0) */
    wr16(m, a0 + 0x14u, (uint16_t)d0);

    /* 0x04E574: ext.l d1 */
    d1 = (uint32_t)(int32_t)(int16_t)d1;

    /* 0x04E576: asl.l #$8, d1 */
    d1 = d1 << 8;

    /* 0x04E578: move.l d1, $4(a0) */
    wr32(m, a0 + 0x04u, d1);

    /* 0x04E57C: rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = 0x34u;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
