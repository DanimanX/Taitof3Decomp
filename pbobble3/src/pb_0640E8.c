/* ROM 0x0640E8: call sprite queue helper 0x0640F2 and arm object A4 tick handler 0x0640BC. */
#include "pb_auto.h"

/* partial 0x0640F2: queue sprite entry for object A4 if A4+0xB4 == 0, then jump to data at 0x004954. */
static int sub_0640F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d3w;
    uint32_t a1, a2, d2_addr;

    if (rd16(m, a4 + 0x00B4u) != 0u) {             /* 0x0640F2..0x0640F6 tst.w $b4(a4) ; bne.b $6416c */
        r->a[7] += 4u;                              /* 0x06416C rts */
        return 0;
    }

    /* 0x0640F8..0x064166: (no capture reaches it yet, not counted) */
    d0w = rd16(m, a4 + 0x0046u);                    /* 0x0640F8 (no capture reaches it yet, not counted) */
    d1w = rd16(m, a4 + 0x004Au);                    /* 0x0640FC (no capture reaches it yet, not counted) */
    d0w = (uint16_t)(d0w + rd16(m, a4 + 0x0052u));  /* 0x064100 (no capture reaches it yet, not counted) */
    d1w = (uint16_t)(d1w + rd16(m, a4 + 0x0054u));  /* 0x064104 (no capture reaches it yet, not counted) */
    d0w = (uint16_t)(d0w - rd16(m, a5 + 0x1CC8u));  /* 0x064108 (no capture reaches it yet, not counted) */
    d1w = (uint16_t)(d1w - rd16(m, a5 + 0x1CCAu));  /* 0x06410C (no capture reaches it yet, not counted) */
    a1 = rd32(m, a4 + 0x0008u);                     /* 0x064110 (no capture reaches it yet, not counted) */
    d3w = (uint16_t)((rd16(m, a1) + 1u) << 4);      /* 0x064114..0x064120 (no capture reaches it yet, not counted) */
    d2w = (uint16_t)((rd16(m, a1 + 2u) + 1u) << 3); /* 0x064116..0x06411E (no capture reaches it yet, not counted) */
    d0w = (uint16_t)(d0w - d2w);                    /* 0x064122 (no capture reaches it yet, not counted) */
    d1w = (uint16_t)(d1w - d3w);                    /* 0x064124 (no capture reaches it yet, not counted) */
    d2w = (uint16_t)(rd16(m, a4 + 0x004Eu) & 7u);   /* 0x064126..0x06412A (no capture reaches it yet, not counted) */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[1] = a1;

    a2 = a5 + 0x1DF6u + (uint32_t)d2w * 2u;         /* 0x06412E..0x064132 (no capture reaches it yet, not counted) */
    r->a[2] = a2;
    if (rd16(m, a2) != 0u) {                        /* 0x064136..0x064138 (no capture reaches it yet, not counted) */
        wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));  /* 0x06413A (no capture reaches it yet, not counted) */
        d2_addr = a5 + 0x1E06u + (uint32_t)d2w * 4u; /* 0x06413C..0x064144 (no capture reaches it yet, not counted) */
        r->d[2] = d2_addr;
        a2 = rd32(m, d2_addr);                      /* 0x064146 (no capture reaches it yet, not counted) */
        a2 -= 2u; wr16(m, a2, 0u);                  /* 0x064148 (no capture reaches it yet, not counted) */
        a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00ACu)); /* 0x06414C (no capture reaches it yet, not counted) */
        a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x0096u)); /* 0x064150 (no capture reaches it yet, not counted) */
        a2 -= 2u; wr16(m, a2, d1w);                 /* 0x064154 (no capture reaches it yet, not counted) */
        a2 -= 2u; wr16(m, a2, d0w);                 /* 0x064156 (no capture reaches it yet, not counted) */
        a2 -= 2u; wr16(m, a2, 0u);                  /* 0x064158 (no capture reaches it yet, not counted) */
        a2 -= 2u; wr16(m, a2, 0u);                  /* 0x06415C (no capture reaches it yet, not counted) */
        a2 -= 4u; wr32(m, a2, a1);                  /* 0x064160 (no capture reaches it yet, not counted) */
        r->a[2] = a2;
        wr32(m, d2_addr, a2);                       /* 0x064162 (no capture reaches it yet, not counted) */
    }
    return -1;                                      /* 0x064166 jsr $4954.l: data table / Line-A 0xA12A at 0x004966 (no capture reaches it yet, not counted) */
}

int Pb_0640E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc;

    push_long(m, r, 0x000640ECu);                   /* 0x0640E8 bsr.w $640f2 */
    rc = sub_0640F2(m, r);
    if (rc < 0) {
        return rc;
    }

    r->a[6] = 0x000640BCu;                          /* 0x0640EC bra.b $640b4 -> 0x0640B4 lea.l $640bc(pc), a6 */
    wr32(m, a4, r->a[6]);                           /* 0x0640B8 move.l a6, (a4) */
    r->a[7] += 4u;                                  /* 0x0640BA rts */
    return 0;
}
