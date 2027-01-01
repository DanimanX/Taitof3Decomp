/* ROM 0x09570A: mode-select initial screen/countdown task coroutine; waits for button 4 or timer expiry, then sets 0x41F85E. */
#include "pb_auto.h"

/* ROM 0x09609A: subtract 0x8000 from scroll positions at A5-0x640 and A5-0x638. */
static int sub_09609A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x0640u, rd32(m, a5 - 0x0640u) - 0x00008000u); /* 0x09609A subi.l #$8000, -$640(a5) */
    wr32(m, a5 - 0x0638u, rd32(m, a5 - 0x0638u) - 0x00008000u); /* 0x0960A2 subi.l #$8000, -$638(a5) */
    r->a[7] += 4u;                                              /* 0x0960AA rts */
    return 0;
}

int Pb_09570A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x0009570Au: goto L_09570A;
    case 0x00095712u: goto L_095712;
    default: return -1;
    }

L_09570A:
    wr16(m, a5 - 0x03F4u, 0x0293u);                             /* 0x09570A move.w #$293, -$3f4(a5) */

L_095710:
    r->pc = 0x00095710u;                                        /* 0x095710 trap #$5 */
    return 0;

L_095712:
    push_long(m, r, 0x00095716u);                               /* 0x095712 bsr.w $9609a */
    if ((rc = sub_09609A(m, r)) < 0) return rc;

    push_long(m, r, 0x0009571Au);                               /* 0x095716 bsr.w $95988 */
    if ((rc = Pb_095988(m, r)) < 0) return rc;

    push_long(m, r, 0x0009571Eu);                               /* 0x09571A bsr.w $95ae8 */
    if ((rc = Pb_095AE8(m, r)) < 0) return rc;

    r->d[0] = 0u;                                               /* 0x09571E moveq #$0, d0 */
    push_long(m, r, 0x00095724u);                               /* 0x095720 bsr.w $959ce */
    if ((rc = Pb_0959CE(m, r)) < 0) return rc;

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x03F4u));         /* 0x095724 move.w -$3f4(a5), d0 */
    r->d[1] = set_word(r->d[1], 0x0090u);                       /* 0x095728 move.w #$90, d1 */
    r->d[2] = set_word(r->d[2], 0x00C0u);                       /* 0x09572C move.w #$c0, d2 */
    push_long(m, r, 0x00095734u);                               /* 0x095730 bsr.w $960ac */
    if ((rc = Pb_0960AC(m, r)) < 0) return rc;

    {
        uint16_t d0w = (uint16_t)(rd16(m, a5 + 0x302Cu) - 1u);  /* 0x095734..0x095738 */
        uint32_t ptr;
        uint8_t b;

        r->a[0] = 0x00080880u;                                  /* 0x09573A lea.l $80880.l, a0 */
        ptr = rd32(m, 0x00080880u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x095740 move.b ([a0, d0.w * 4]), d0 */
        b = rd8(m, ptr);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;

        if ((b & 0x10u) == 0u) {                                /* 0x095744..0x095748 btst.b #$4, d0 ; bne.b $95750 */
            uint16_t cnt = (uint16_t)(rd16(m, a5 - 0x03F4u) - 1u); /* 0x09574A subq.w #$1, -$3f4(a5) */
            wr16(m, a5 - 0x03F4u, cnt);
            if ((cnt & 0x8000u) == 0u) {                        /* 0x09574E bpl.b $95710 */
                goto L_095710;
            }
        }
    }

    push_word(m, r, 0x0016u);                                   /* 0x095750 move.w #$16, -(a7) */
    push_long(m, r, 0x0009575Au);                               /* 0x095754 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                              /* 0x09575A lea.l $2(a7), a7 */

    wr16(m, a5 + 0x305Au, rd16(m, a5 + 0x3038u));               /* 0x09575E move.w $3038(a5), $305a(a5) */
    {
        uint16_t d0w = rd16(m, a5 + 0x302Cu);                   /* 0x095764 move.w $302c(a5), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (rd16(m, a5 + 0x305Au) == 2u) {                      /* 0x095768..0x09576E cmpi.w #$2, $305a(a5) ; bne.b $95774 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | 3u;             /* 0x095770 move.b #$3, d0 */
        }
        wr8(m, 0x0041F85Eu, (uint8_t)r->d[0]);                  /* 0x095774 move.b d0, $41f85e.l */
    }

    r->pc = 0x0009577Au;                                        /* 0x09577A rts */
    return 0;
}
