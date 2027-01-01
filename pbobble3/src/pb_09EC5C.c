/* ROM 0x09EC5C: player-select cursor polling state: step selection index on every 4th tick (sound 0x21), draw cursor via Pb_09ECE6, and advance to 09ECC8 when index reaches 4 (sound 0x22). */
#include "pb_auto.h"

static int play_sound_09EC5C(const f3mem_t *m, f3regs_t *r, uint16_t cmd, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, cmd);
    push_long(m, r, ret_pc);
    rc = Pb_003C72(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 2u;
    return 0;
}

int Pb_09EC5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    int rc;

    d0w = rd16(m, a4 + 0x2Au);                     /* 0x09EC5C move.w $2a(a4), d0 */
    d0w &= 0x0003u;                                 /* 0x09EC60 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                /* 0x09EC64 bne.b $9ec8a */
        uint32_t a0 = a5 + 0x310Au;                 /* 0x09EC66 lea.l $310a(a5), a0 */
        uint32_t elem;
        uint16_t d1w;

        r->a[0] = a0;
        d0w = rd16(m, a5 + 0x30FAu);                /* 0x09EC6A move.w $30fa(a5), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        elem = a0 + (uint32_t)((int32_t)(int16_t)d0w * 2);
        d1w = rd16(m, elem);                        /* 0x09EC6E move.w (a0, d0.w * 2), d1 */
        d1w = (uint16_t)(d1w + 1u);                 /* 0x09EC72 addq.w #$1, d1 */
        d1w &= 0x0007u;                             /* 0x09EC74 andi.w #$7, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        wr16(m, elem, d1w);                         /* 0x09EC78 move.w d1, (a0, d0.w * 2) */
        if ((rc = play_sound_09EC5C(m, r, 0x0021u, 0x0009EC86u)) < 0) { /* 0x09EC7C..0x09EC86 move.w #$21, -(a7) ; jsr $3c72.l ; lea.l $2(a7), a7 */
            return rc;
        }
    }

    push_long(m, r, 0x0009EC8Eu);                   /* 0x09EC8A bsr.w $9ece6 */
    if ((rc = Pb_09ECE6(m, r)) < 0) {
        return rc;
    }

    {
        uint16_t timer = (uint16_t)(rd16(m, a4 + 0x2Au) - 1u); /* 0x09EC8E subq.w #$1, $2a(a4) */
        wr16(m, a4 + 0x2Au, timer);
        if ((int16_t)timer >= 0) {                  /* 0x09EC92 bpl.b $9ec54 */
            wr32(m, r->a[6], 0x0009EC5Cu);          /* shared tail 09EC54..09EC5A: move.l #$9ec5c, (a6) ; rts */
            r->a[7] += 4u;
            return 0;
        }
    }

    {
        uint32_t a0 = a5 + 0x310Au;                 /* 0x09EC94 lea.l $310a(a5), a0 */
        r->a[0] = a0;
        d0w = rd16(m, a5 + 0x30FAu);                /* 0x09EC98 move.w $30fa(a5), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 2)) != 4u) { /* 0x09EC9C..0x09ECA2 cmpi.w #$4, (a0, d0.w * 2) ; bne.b $9ec54 */
            wr32(m, r->a[6], 0x0009EC5Cu);          /* shared tail 09EC54..09EC5A: move.l #$9ec5c, (a6) ; rts */
            r->a[7] += 4u;
            return 0;
        }
    }

    d0w = rd16(m, a5 + 0x30FAu);                    /* 0x09ECA4 move.w $30fa(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr8(m, a4 + 0x28u, (uint8_t)(rd8(m, a4 + 0x28u) | (uint8_t)(1u << (d0w & 7u)))); /* 0x09ECA8 bset.b d0, $28(a4) */
    if ((rc = play_sound_09EC5C(m, r, 0x0022u, 0x0009ECB6u)) < 0) { /* 0x09ECAC..0x09ECB6 move.w #$22, -(a7) ; jsr $3c72.l ; lea.l $2(a7), a7 */
        return rc;
    }

    wr16(m, a4 + 0x2Au, 0x003Bu);                   /* 0x09ECBA move.w #$3b, $2a(a4) */
    wr32(m, r->a[6], 0x0009ECC8u);                  /* 0x09ECC0 move.l #$9ecc8, (a6) */
    r->a[7] += 4u;                                  /* 0x09ECC6 rts */
    return 0;
}
