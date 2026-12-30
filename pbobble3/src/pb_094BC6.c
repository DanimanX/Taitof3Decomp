/* ROM 0x094BC6: advance step counter A5-0x3F2 mod 4 and dispatch state A5-0x3F8 via jump table 0x094BEA when A5+0x303D == 0. */
#include "pb_auto.h"

/* ROM 0x00593C: clear all five tilemap/GFX layers via Pb_00580C..Pb_0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005940u);                       /* 0x00593C jsr $580c.w */
    if (Pb_00580C(m, r) < 0) return -1;
    push_long(m, r, 0x00005944u);                       /* 0x005940 jsr $585c.w */
    if (Pb_00585C(m, r) < 0) return -1;
    push_long(m, r, 0x00005948u);                       /* 0x005944 jsr $5886.w */
    if (Pb_005886(m, r) < 0) return -1;
    push_long(m, r, 0x0000594Cu);                       /* 0x005948 jsr $58b0.w */
    if (Pb_0058B0(m, r) < 0) return -1;
    push_long(m, r, 0x00005950u);                       /* 0x00594C jsr $58da.w */
    if (Pb_0058DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                      /* 0x005950 rts */
    return 0;
}

/* ROM 0x094C12: clear GFX layers and advance state A5-0x3F8. */
static int sub_094C12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x00094C18u);                       /* 0x094C12 jsr $593c.l */
    if (sub_00593C(m, r) < 0) return -1;
    wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x094C18 addq.w #$1, -$3f8(a5) */
    r->a[7] += 4u;                                      /* 0x094C1C rts */
    return 0;
}

/* ROM 0x08BCB4: clear tilemap rows 0..0xE7 across layers 0..3 via Pb_08BD66 and Pb_08BDB8. */
static int sub_08BCB4(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_d66[4] = { 0x0008BCC6u, 0x0008BCDCu, 0x0008BCF2u, 0x0008BD08u };
    static const uint32_t ret_db8[4] = { 0x0008BD1Eu, 0x0008BD34u, 0x0008BD4Au, 0x0008BD60u };
    uint16_t i;

    for (i = 0u; i < 4u; i++) {                         /* 0x08BCB4..0x08BD08 */
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0x0000u);
        push_word(m, r, i);
        push_long(m, r, ret_d66[i]);
        if (Pb_08BD66(m, r) < 0) return -1;
        r->a[7] += 6u;
    }
    for (i = 0u; i < 4u; i++) {                         /* 0x08BD0C..0x08BD60 */
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0x0000u);
        push_word(m, r, i);
        push_long(m, r, ret_db8[i]);
        if (Pb_08BDB8(m, r) < 0) return -1;
        r->a[7] += 6u;
    }
    r->a[7] += 4u;                                      /* 0x08BD64 rts */
    return 0;
}

/* ROM 0x094C1E: clear tilemaps, reset scroll variables, and advance state A5-0x3F8. */
static int sub_094C1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x00094C24u);                       /* 0x094C1E jsr $8bcb4.l */
    if (sub_08BCB4(m, r) < 0) return -1;
    wr16(m, a5 - 0x0640u, 0u);                          /* 0x094C24 clr.w -$640(a5) */
    wr16(m, a5 - 0x0638u, 0u);                          /* 0x094C28 clr.w -$638(a5) */
    wr16(m, a5 - 0x0650u, 0u);                          /* 0x094C2C clr.w -$650(a5) */
    wr16(m, a5 - 0x0648u, 0u);                          /* 0x094C30 clr.w -$648(a5) */
    wr16(m, a5 - 0x0660u, 0xFFF8u);                     /* 0x094C34 move.w #$fff8, -$660(a5) */
    wr16(m, a5 - 0x0658u, 0xFFF8u);                     /* 0x094C3A move.w #$fff8, -$658(a5) */
    wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x094C40 addq.w #$1, -$3f8(a5) */
    r->a[7] += 4u;                                      /* 0x094C44 rts */
    return 0;
}

int Pb_094BC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t state;
    uint32_t target;

    if (rd8(m, a5 + 0x303Du) != 0u) {                   /* 0x094BC6..0x094BCA tst.b $303d(a5) ; bne.b $94be8 */
        r->a[7] += 4u;                                  /* 0x094BE8 rts */
        return 0;
    }

    wr16(m, a5 - 0x03F2u, (uint16_t)((rd16(m, a5 - 0x03F2u) + 1u) & 3u)); /* 0x094BCC..0x094BD0 */
    state = (int16_t)rd16(m, a5 - 0x03F8u);             /* 0x094BD6 move.w -$3f8(a5), d0 */
    target = rd32(m, (uint32_t)(0x00094BEAu + (int32_t)state * 4)); /* 0x094BDA move.l $94bea(pc, d0.w * 4), d0 */
    r->d[0] = target;
    if (target == 0u) {                                 /* 0x094BE2 beq.b $94be8 */
        r->a[7] += 4u;                                  /* 0x094BE8 rts */
        return 0;
    }

    r->a[0] = target;                                   /* 0x094BE4 movea.l d0, a0 */
    push_long(m, r, 0x00094BE8u);                       /* 0x094BE6 jsr (a0) */
    switch (target) {
    case 0x00094C12u:
        if (sub_094C12(m, r) < 0) return -1;
        break;
    case 0x00094C1Eu:
        if (sub_094C1E(m, r) < 0) return -1;
        break;
    case 0x00094C46u: /* 0x094C46 (no capture reaches it yet, not counted) */
    case 0x00094C68u: /* 0x094C68 (no capture reaches it yet, not counted) */
    case 0x00094D1Cu: /* 0x094D1C (no capture reaches it yet, not counted) */
    case 0x00094D26u: /* 0x094D26 (no capture reaches it yet, not counted) */
    case 0x00094D6Cu: /* 0x094D6C (no capture reaches it yet, not counted) */
    case 0x00094D7Au: /* 0x094D7A (no capture reaches it yet, not counted) */
    case 0x00094D8Eu: /* 0x094D8E (no capture reaches it yet, not counted) */
    default:
        return -1;
    }

    r->a[7] += 4u;                                      /* 0x094BE8 rts */
    return 0;
}
