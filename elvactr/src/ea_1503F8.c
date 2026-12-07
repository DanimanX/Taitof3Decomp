/* ROM 0x1503F8: initialize object fields from A4 and update A5-based state */
#include "ea_auto.h"

static int ea_1503f8_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t v;

    /* 0x1503F8 tst.w $ac(a4) */
    v = rd16(m, a4 + 0xACu);
    if (v != 0) {
        /* 0x150404 move.w $72(a4), d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x72u);
    } else {
        /* 0x1503FE move.w $70(a4), d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x70u);
    }

    /* 0x150408 move.w d0, -$ae4(a5) */
    wr16(m, a5 - 0xAE4u, (uint16_t)r->d[0]);

    /* 0x15040C add.w $76(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + rd16(m, a4 + 0x76u));
    /* 0x150410 move.w d0, -$ae2(a5) */
    wr16(m, a5 - 0xAE2u, (uint16_t)r->d[0]);

    /* 0x150414 move.w $74(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x74u);
    /* 0x150418 move.w d0, -$ae0(a5) */
    wr16(m, a5 - 0xAE0u, (uint16_t)r->d[0]);

    /* 0x15041C add.w $78(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + rd16(m, a4 + 0x78u));
    /* 0x150420 move.w d0, -$ade(a5) */
    wr16(m, a5 - 0xADEu, (uint16_t)r->d[0]);

    /* 0x150424 move.w $46(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    /* 0x150428 move.w $4a(a4), d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);

    /* 0x15042C add.w $52(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + rd16(m, a4 + 0x52u));
    /* 0x150430 add.w $54(a4), d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x54u));

    /* 0x150434 move.w d0, -$adc(a5) */
    wr16(m, a5 - 0xADCu, (uint16_t)r->d[0]);

    /* 0x150438 add.w d0, -$ae4(a5) */
    wr16(m, a5 - 0xAE4u, (uint16_t)((uint16_t)rd16(m, a5 - 0xAE4u) + (uint16_t)r->d[0]));
    /* 0x15043C add.w d0, -$ae2(a5) */
    wr16(m, a5 - 0xAE2u, (uint16_t)((uint16_t)rd16(m, a5 - 0xAE2u) + (uint16_t)r->d[0]));
    /* 0x150440 add.w d1, -$ae0(a5) */
    wr16(m, a5 - 0xAE0u, (uint16_t)((uint16_t)rd16(m, a5 - 0xAE0u) + (uint16_t)r->d[1]));
    /* 0x150444 add.w d1, -$ade(a5) */
    wr16(m, a5 - 0xADEu, (uint16_t)((uint16_t)rd16(m, a5 - 0xADEu) + (uint16_t)r->d[1]));

    /* 0x150448 move.w #$0, -$ad8(a5) */
    wr16(m, a5 - 0xAD8u, 0u);

    /* 0x15044E tst.w $cc(a4) */
    v = rd16(m, a4 + 0xCCu);
    if (v != 0) {
        /* 0x150456 bset.b #$2, -$ad8(a5) */
        uint8_t b = rd8(m, a5 - 0xAD8u);
        wr8(m, a5 - 0xAD8u, b | 4u);
    }

    /* 0x15045C rts */
    r->a[7] += 4u;                              /* the rts pops the caller's PC */
    return 0;
}

/* 0x1503F8 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_1503F8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_1503f8_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
