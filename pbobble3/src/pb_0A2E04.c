/* ROM 0x0A2E04: save/restore player state around drawing two sprites via Pb_002A70. */
#include "pb_auto.h"

/* ROM 0x0A81DC: dispatch to P1 (Pb_0A81E8) or P2 (Pb_0A829E) state save based on 0x41F85E. */
static int sub_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) != 1u) {                /* 0x0A81DC..0x0A81E4 cmpi.b #$1,$41f85e.l ; bne.w $a829e */
        return Pb_0A829E(m, r);
    }
    return Pb_0A81E8(m, r);
}

/* ROM 0x0A842A: dispatch to P1 (Pb_0A8436) or P2 (Pb_0A8474) state restore based on 0x41F85E. */
static int sub_0A842A(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) != 1u) {                /* 0x0A842A..0x0A8432 cmpi.b #$1,$41f85e.l ; bne.w $a8474 */
        return Pb_0A8474(m, r);
    }
    return Pb_0A8436(m, r);
}

int Pb_0A2E04(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w, d2w;
    uint32_t a1;
    int rc;

    push_long(m, r, 0x000A2E0Au);                   /* 0x0A2E04 jsr $a81dc.l */
    rc = sub_0A81DC(m, r);
    if (rc < 0) return rc;

    d2w = 0x018Fu;                                  /* 0x0A2E0A move.w #$18f,d2 */
    d0w = 0x0060u;                                  /* 0x0A2E0E move.w #$60,d0 */
    d1w = rd16(m, r->a[0] + 0xB6u);                 /* 0x0A2E12 move.w $b6(a0),d1 */
    a1 = 0x0001C9B6u;                               /* 0x0A2E16 movea.l #$1c9b6,a1 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = a1;

    push_word(m, r, 0u);                            /* 0x0A2E1C move.w #$0,-(a7) */
    push_word(m, r, d2w);                           /* 0x0A2E20 move.w d2,-(a7) */
    push_word(m, r, d1w);                           /* 0x0A2E22 move.w d1,-(a7) */
    push_word(m, r, d0w);                           /* 0x0A2E24 move.w d0,-(a7) */
    push_word(m, r, 0u);                            /* 0x0A2E26 move.w #$0,-(a7) */
    push_long(m, r, a1);                            /* 0x0A2E2A move.l a1,-(a7) */
    push_long(m, r, 0x000A2E32u);                   /* 0x0A2E2C jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) return rc;
    r->a[7] += 0x0Eu;                               /* 0x0A2E32 lea.l $e(a7),a7 */

    d2w = 0x0126u;                                  /* 0x0A2E36 move.w #$126,d2 */
    d0w = 0x0070u;                                  /* 0x0A2E3A move.w #$70,d0 */
    d1w = rd16(m, r->a[0] + 0xB6u);                 /* 0x0A2E3E move.w $b6(a0),d1 */
    d1w = (uint16_t)(d1w + 0x0020u);                /* 0x0A2E42 addi.w #$20,d1 */
    a1 = 0x0001C9F8u;                               /* 0x0A2E46 movea.l #$1c9f8,a1 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = a1;

    push_word(m, r, 0u);                            /* 0x0A2E4C move.w #$0,-(a7) */
    push_word(m, r, d2w);                           /* 0x0A2E50 move.w d2,-(a7) */
    push_word(m, r, d1w);                           /* 0x0A2E52 move.w d1,-(a7) */
    push_word(m, r, d0w);                           /* 0x0A2E54 move.w d0,-(a7) */
    push_word(m, r, 0u);                            /* 0x0A2E56 move.w #$0,-(a7) */
    push_long(m, r, a1);                            /* 0x0A2E5A move.l a1,-(a7) */
    push_long(m, r, 0x000A2E62u);                   /* 0x0A2E5C jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) return rc;
    r->a[7] += 0x0Eu;                               /* 0x0A2E62 lea.l $e(a7),a7 */

    push_long(m, r, 0x000A2E6Cu);                   /* 0x0A2E66 jsr $a842a.l */
    rc = sub_0A842A(m, r);
    if (rc < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0A2E6C rts */
    return 0;
}
