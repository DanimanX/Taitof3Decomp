/* ROM 0x090224: start palette fade-out for stage sprite/BG palettes pointed to by table A4. */
#include "pb_auto.h"

/* partial 0x090340: queue four consecutive 16-color palette fade-out slots starting at palette index D1 over 2^D2 steps from A0. */
static int sub_090340(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_pcs[4] = {
        0x00090350u, 0x0009036Au, 0x00090384u, 0x0009039Eu
    };
    int i;

    for (i = 0; i < 4; i++) {
        push_word(m, r, 0x0010u);                       /* 0x090340/5A/74/8E move.w #$10, -(a7) */
        push_word(m, r, (uint16_t)r->d[2]);             /* 0x090344/5E/78/92 move.w d2, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);             /* 0x090346/60/7A/94 move.w d1, -(a7) */
        push_long(m, r, r->a[0]);                       /* 0x090348/62/7C/96 move.l a0, -(a7) */
        push_long(m, r, ret_pcs[i]);                    /* 0x09034A/64/7E/98 jsr $3020.l */
        Pb_003020(m, r);
        r->a[7] += 0x0Au;                               /* 0x090350/6A/84/9E lea.l $a(a7), a7 */
        if (i < 3) {
            r->a[0] += 0x40u;                           /* 0x090354/6E/88 adda.w #$40, a0 */
            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u)); /* 0x090358/72/8C addq.w #$1, d1 */
        }
    }

    r->a[7] += 4u;                                      /* 0x0903A2 rts */
    return 0;
}

int Pb_090224(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_3020[3] = { 0x00090238u, 0x00090252u, 0x0009026Cu };
    static const uint16_t idx_3020[3] = { 0x01A0u, 0x01A1u, 0x01A2u };
    static const uint32_t ret_90340[4] = { 0x00090280u, 0x00090290u, 0x000902A0u, 0x000902B0u };
    static const uint16_t idx_90340[4] = { 0x0020u, 0x0024u, 0x0028u, 0x002Cu };
    uint32_t a4 = r->a[4];
    int i;

    for (i = 0; i < 3; i++) {                           /* 0x090224..0x09026C */
        push_word(m, r, 0x0010u);
        push_word(m, r, 0x0005u);
        push_word(m, r, idx_3020[i]);
        push_long(m, r, rd32(m, a4 + (uint32_t)(i * 4)));
        push_long(m, r, ret_3020[i]);
        Pb_003020(m, r);
        r->a[7] += 0x0Au;
    }

    for (i = 0; i < 4; i++) {                           /* 0x090270..0x0902AC */
        r->a[0] = rd32(m, a4 + 0x0Cu + (uint32_t)(i * 4));
        r->d[1] = set_word(r->d[1], idx_90340[i]);
        r->d[2] = set_word(r->d[2], 0x0005u);
        push_long(m, r, ret_90340[i]);
        sub_090340(m, r);
    }

    r->a[7] += 4u;                                      /* 0x0902B0 rts */
    return 0;
}
