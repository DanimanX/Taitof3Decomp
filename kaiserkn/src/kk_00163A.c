/* ROM 0x00163A: coin-slot 1 credit pulse and coin-to-credit award into (a2). */
#include "kk_auto.h"

/* 0x097786 (no capture reaches it yet, not counted) */
static int sub_097786(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w = rd16(m, a5 + 0x30B0u);

    r->a[0] = a5 + 0x302Eu;
    wr8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0_w,
        rd8(m, r->a[7] + 4u));
    d0_w = (uint16_t)(d0_w + 1u);
    if (d0_w == 0x0080u)
        d0_w = 0u;
    if (d0_w == rd16(m, a5 + 0x30B2u)) {
        r->d[0] = 0u;
    } else {
        wr16(m, a5 + 0x30B0u, d0_w);
        r->d[0] = 1u;
    }
    r->a[7] += 4u;
    return 0;
}

/* 0x097672 (no capture reaches it yet, not counted) */
static int sub_097672(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;
    wr8(m, r->a[7], 0xE4u);
    push_long(m, r, 0x0009767Au);
    if (sub_097786(m, r) < 0)
        return -1;
    r->a[7] += 2u;

    r->a[7] -= 2u;
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00097684u);
    if (sub_097786(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x001A3C: coin-1 stuck-switch timer at A5-0x1E60. */
static int sub_001A3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x1E76u) == 2u) {                             /* 0x001A3C cmpi.w #$2,-$1e76(a5) ; 0x001A42 bne.b $1a54 */
        uint8_t t = (uint8_t)(rd8(m, a5 - 0x1E60u) + 1u);          /* 0x001A44 addq.b #$1,-$1e60(a5) */
        wr8(m, a5 - 0x1E60u, t);
        if (t == 0x1Eu) {                                            /* 0x001A48 cmpi.b #$1e,-$1e60(a5) ; 0x001A4E beq.w $1abc */
            r->pc = 0x001ABCu;                                     /* coin 1 jammed: never comes back */
            return Kk_001ABC(m, r) < 0 ? -1 : 1;
        }
    } else {
        wr8(m, a5 - 0x1E60u, 0u);                                  /* 0x001A54 clr.b -$1e60(a5) */
    }
    r->a[7] += 4u;                                                 /* 0x001A52 / 0x001A58 rts */
    return 0;
}

int Kk_00163A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0000163Eu);                                  /* 0x00163A jsr $1a3c(pc) */
    {
        int rc = sub_001A3C(m, r);
        if (rc != 0) return rc < 0 ? -1 : 0;
    }

    if (rd16(m, a5 - 0x1E76u) == 0u) {                             /* 0x00163E cmpi.w #$0,-$1e76(a5) ; 0x001644 bne.b $1670 */
        wr8(m, a5 - 0x1E5Cu, (uint8_t)(rd8(m, a5 - 0x1E5Cu) + 1u)); /* 0x001646 addq.b #$1,-$1e5c(a5) */
        wr8(m, a5 - 0x1E50u, (uint8_t)(rd8(m, a5 - 0x1E50u) + 1u)); /* 0x00164A addq.b #$1,-$1e50(a5) */
        push_long(m, r, 0x00001654u);                              /* 0x00164E jsr $97672.l */
        if (sub_097672(m, r) < 0)
            return -1;

        wr16(m, r->a[3], (uint16_t)(rd16(m, r->a[3]) + 1u));       /* 0x001654 addq.w #$1,(a3) */
        uint16_t d0_w = rd16(m, r->a[4]);                          /* 0x001656 move.w (a4),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
        if (rd16(m, r->a[3]) == d0_w) {                            /* 0x001658 cmp.w (a3),d0 ; 0x00165A bne.b $1670 */
            wr16(m, r->a[3], 0u);                                  /* 0x00165C clr.w (a3) */
            int16_t sum = (int16_t)(rd16(m, r->a[2]) + rd16(m, r->a[4] + 2u)); /* 0x00165E move.w (a2),d0 ; 0x001660 add.w $2(a4),d0 */
            if (sum > 9)                                           /* 0x001664 cmpi.w #$9,d0 ; 0x001668 ble.b $166e */
                sum = 9;                                           /* 0x00166A move.w #$9,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)sum;
            wr16(m, r->a[2], (uint16_t)sum);                       /* 0x00166E move.w d0,(a2) */
        }
    }
    r->a[7] += 4u;                                                 /* 0x001670 rts */
    return 0;
}
