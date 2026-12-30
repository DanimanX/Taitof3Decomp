/* ROM 0x0013BE: VBlank task-scheduler entry; save interrupted task context, run per-frame kernel tick 0x001536, and dispatch next task via Pb_001404. */
#include "pb_auto.h"

/* ROM 0x0015A0: copy previous input states, poll 0x4A0000..0x4A0017 ports into A5-0x6B4..-0x6A0, and compute edges via Pb_0016C2. */
static int sub_0015A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0b, d1b;
    int rc;

    /* 0x0015A0..0x0015B0 moveq #0, d0 ; write-only control latches $4a0000/$4a0004/$4a0014 */

    wr8(m, a5 - 0x06B2u, rd8(m, a5 - 0x06B4u));    /* 0x0015B8 move.b -$6b4(a5), -$6b2(a5) */
    wr8(m, a5 - 0x06AEu, rd8(m, a5 - 0x06B0u));    /* 0x0015BE move.b -$6b0(a5), -$6ae(a5) */
    wr8(m, a5 - 0x06AAu, rd8(m, a5 - 0x06ACu));    /* 0x0015C4 move.b -$6ac(a5), -$6aa(a5) */
    wr8(m, a5 - 0x06A6u, rd8(m, a5 - 0x06A8u));    /* 0x0015CA move.b -$6a8(a5), -$6a6(a5) */
    wr8(m, a5 - 0x06A2u, rd8(m, a5 - 0x06A4u));    /* 0x0015D0 move.b -$6a4(a5), -$6a2(a5) */
    wr8(m, a5 - 0x069Eu, rd8(m, a5 - 0x06A0u));    /* 0x0015D6 move.b -$6a0(a5), -$69e(a5) */

    d0b = (uint8_t)(rd8(m, 0x004A0012u) & 0x70u);   /* 0x0015DC..0x0015E2 */
    d1b = (uint8_t)(rd8(m, 0x004A0017u) >> 4);      /* 0x0015E6..0x0015EC */
    d0b |= d1b;                                     /* 0x0015EE or.b d1, d0 */
    d1b = (uint8_t)(rd8(m, 0x004A0002u) & 0x80u);   /* 0x0015F0..0x0015F6 */
    d0b = (uint8_t)~(d0b | d1b);                    /* 0x0015FA..0x0015FC */
    wr8(m, a5 - 0x06A0u, d0b);                      /* 0x0015FE move.b d0, -$6a0(a5) */

    d0b = (uint8_t)((rd8(m, 0x004A0012u) << 4) & 0x70u); /* 0x001602..0x00160A */
    d1b = (uint8_t)(rd8(m, 0x004A0017u) & 0x0Fu);   /* 0x00160E..0x001614 */
    d0b |= d1b;                                     /* 0x001618 or.b d1, d0 */
    d1b = (uint8_t)((rd8(m, 0x004A0002u) & 0x40u) << 1); /* 0x00161A..0x001624 */
    d0b = (uint8_t)~(d0b | d1b);                    /* 0x001626..0x001628 */
    wr8(m, a5 - 0x06A4u, d0b);                      /* 0x00162A move.b d0, -$6a4(a5) */

    d0b = (uint8_t)(rd8(m, 0x004A0003u) & 0x70u);   /* 0x00162E..0x001634 */
    d1b = (uint8_t)(rd8(m, 0x004A0007u) >> 4);      /* 0x001638..0x00163E */
    d0b |= d1b;                                     /* 0x001640 or.b d1, d0 */
    d1b = (uint8_t)((rd8(m, 0x004A0002u) & 0x20u) << 2); /* 0x001642..0x00164C */
    d0b = (uint8_t)~(d0b | d1b);                    /* 0x00164E..0x001650 */
    wr8(m, a5 - 0x06A8u, d0b);                      /* 0x001652 move.b d0, -$6a8(a5) */

    d0b = (uint8_t)((rd8(m, 0x004A0003u) << 4) & 0x70u); /* 0x001656..0x00165E */
    d1b = (uint8_t)(rd8(m, 0x004A0007u) & 0x0Fu);   /* 0x001662..0x001668 */
    d0b |= d1b;                                     /* 0x00166C or.b d1, d0 */
    d1b = (uint8_t)((rd8(m, 0x004A0002u) & 0x10u) << 3); /* 0x00166E..0x001678 */
    d0b = (uint8_t)~(d0b | d1b);                    /* 0x00167A..0x00167C */
    wr8(m, a5 - 0x06ACu, d0b);                      /* 0x00167E move.b d0, -$6ac(a5) */

    d0b = (uint8_t)(rd8(m, 0x004A0001u) & 0xF0u);   /* 0x001682..0x001688 */
    d1b = (uint8_t)(rd8(m, 0x004A0002u) & 0x0Fu);   /* 0x00168C..0x001692 */
    d0b = (uint8_t)~(d0b | d1b);                    /* 0x001696..0x001698 */
    wr8(m, a5 - 0x06B0u, d0b);                      /* 0x00169A move.b d0, -$6b0(a5) */

    d0b = (uint8_t)(rd8(m, 0x004A0000u) & 0x0Fu);   /* 0x00169E..0x0016A4 */
    d1b = (uint8_t)((rd8(m, 0x004A0001u) & 0x02u) << 3); /* 0x0016A8..0x0016B2 */
    d0b = (uint8_t)~(d0b | d1b);                    /* 0x0016B4..0x0016B6 */
    wr8(m, a5 - 0x06B4u, d0b);                      /* 0x0016B8 move.b d0, -$6b4(a5) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;

    push_long(m, r, 0x000016C0u);                   /* 0x0016BC jsr $16c2.w */
    if ((rc = Pb_0016C2(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 4u;                                  /* 0x0016C0 rts */
    return 0;
}

/* ROM 0x001536: VBlank kernel tick; flush scroll/sprites, poll inputs, run coins/palette/serial, and increment frame counter A5-0x622. */
static int sub_001536(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 60u;
    uint32_t i;
    uint16_t frame;
    int rc;

    r->a[7] = save_sp;                              /* 0x001536 movem.l d0-d7/a0-a6, -(a7) */
    for (i = 0u; i < 8u; i++) {
        wr32(m, save_sp + i * 4u, r->d[i]);
    }
    for (i = 0u; i < 7u; i++) {
        wr32(m, save_sp + 32u + i * 4u, r->a[i]);
    }

    push_long(m, r, 0x0000153Eu);                   /* 0x00153A jsr $17c4.w */
    if ((rc = Pb_0017C4(m, r)) < 0) return rc;

    push_long(m, r, 0x00001542u);                   /* 0x00153E jsr $15a0.w */
    if ((rc = sub_0015A0(m, r)) < 0) return rc;

    push_long(m, r, 0x00001546u);                   /* 0x001542 jsr $25ee.w */
    if ((rc = Pb_0025EE(m, r)) < 0) return rc;

    push_long(m, r, 0x0000154Au);                   /* 0x001546 jsr $2d7e.w */
    if ((rc = Pb_002D7E(m, r)) < 0) return rc;

    push_long(m, r, 0x0000154Eu);                   /* 0x00154A jsr $23f4.w */
    if ((rc = Pb_0023F4(m, r)) < 0) return rc;

    frame = rd16(m, a5 - 0x0622u);                  /* 0x00154E move.w -$622(a5), d0 */
    wr16(m, a5 - 0x0622u, (uint16_t)(frame + 1u));  /* 0x001552 addq.w #$1, -$622(a5) */

    for (i = 0u; i < 8u; i++) {                     /* 0x001556 movem.l (a7)+, d0-d7/a0-a6 */
        r->d[i] = rd32(m, save_sp + i * 4u);
    }
    for (i = 0u; i < 7u; i++) {
        r->a[i] = rd32(m, save_sp + 32u + i * 4u);
    }
    r->a[7] = sp + 4u;                              /* 0x00155A rts */
    return 0;
}

int Pb_0013BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 60u;
    uint32_t a6, a4;
    uint8_t idle_flag;
    uint16_t slot;
    uint32_t i;
    int rc;

    r->sr |= 0x0700u;                               /* 0x0013BE ori.w #$700, sr */

    r->a[7] = save_sp;                              /* 0x0013C2 movem.l d0-d7/a0-a6, -(a7) */
    for (i = 0u; i < 8u; i++) {
        wr32(m, save_sp + i * 4u, r->d[i]);
    }
    for (i = 0u; i < 7u; i++) {
        wr32(m, save_sp + 32u + i * 4u, r->a[i]);
    }

    a6 = rd32(m, a5 - 0x29B4u);                     /* 0x0013C6 movea.l -$29b4(a5), a6 */
    r->a[6] = a6;
    wr32(m, a6, save_sp);                           /* 0x0013CA move.l a7, (a6) */

    idle_flag = rd8(m, a5 - 0x29BCu);               /* 0x0013CC move.b -$29bc(a5), -$29bb(a5) */
    wr8(m, a5 - 0x29BBu, idle_flag);

    if (idle_flag == 0u) {                          /* 0x0013D2 bne.b $13f2 */
        uint16_t d0w;
        a4 = rd32(m, a5 - 0x29B0u);                 /* 0x0013D4 movea.l -$29b0(a5), a4 */
        d0w = rd16(m, a4) & 0x3FFFu;                /* 0x0013D8..0x0013DA move.w (a4), d0 ; andi.w #$3fff, d0 */
        wr16(m, a4, d0w);                           /* 0x0013DE move.w d0, (a4) */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[4] = a4;
        r->a[7] = a5 - 0x2D00u;                     /* 0x0013E0 lea.l -$2d00(a5), a7 */

        push_long(m, r, 0x000013EAu);               /* 0x0013E4 jsr $1536.l */
        if ((rc = sub_001536(m, r)) < 0) return rc;

        a4 = a5 - 0x29BAu;                          /* 0x0013EA lea.l -$29ba(a5), a4 */
        slot = rd16(m, a4);                         /* 0x0013EE move.w (a4), d0 */
    } else {
        wr8(m, a5 - 0x29BCu, 0u);                   /* 0x0013F2 clr.b -$29bc(a5) */

        push_long(m, r, 0x000013FCu);               /* 0x0013F6 jsr $1536.l */
        if ((rc = sub_001536(m, r)) < 0) return rc;

        a4 = a5 - 0x29BAu;                          /* 0x0013FC lea.l -$29ba(a5), a4 */
        slot = 0u;                                  /* 0x001400 clr.w d0 */
    }

    /* 0x0013F0 / 0x001402 bra.b $1414: enter Pb_001404 at 0x001414 by pre-decrementing slot. */
    wr16(m, a4, (uint16_t)(slot - 1u));
    r->a[4] = a4;
    r->d[0] = set_word(r->d[0], slot);
    return Pb_001404(m, r);
}
