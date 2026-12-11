/* ROM 0x057C1C: boss phase transition: clear $DC, tick $DE countdown to 0x057C74, cycle palettes, jump to 0x0571AC. */
#include "gl_auto.h"

/* ROM 0x057AAA: draw boss sprite part D6 at offset from tables 0x57AF6/0x57B16/0x57B36. */
static int sub_057AAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d4 = (uint16_t)(0x0100u - rd16(m, a4 + 0x0044u));      /* 0x057AAA..057AAE */
    uint16_t d6 = (uint16_t)(r->d[6] & 0x000Fu);                    /* 0x057AB2 andi.w #$f, d6 */
    r->d[6] = set_word(r->d[6], d6);

    int16_t tx = (int16_t)rd16(m, 0x00057AF6u + (uint32_t)d6 * 2u); /* 0x057AB6 */
    int16_t ty = (int16_t)rd16(m, 0x00057B16u + (uint32_t)d6 * 2u); /* 0x057ABC */
    int16_t px = (int16_t)(((int32_t)(int16_t)d4 * (int32_t)tx) >> 8) + (int16_t)rd16(m, a4 + 0x0024u); /* 0x057AC2..057AC6 */
    int16_t py = (int16_t)(((int32_t)(int16_t)d4 * (int32_t)ty) >> 8) + (int16_t)rd16(m, a4 + 0x0026u); /* 0x057ACA..057ACE */
    int32_t pz = (int32_t)(int16_t)rd16(m, 0x00057B36u + (uint32_t)d6 * 2u); /* 0x057AD2..057AD8 */
    r->d[0] = set_word(r->d[0], (uint16_t)px);
    r->d[1] = set_word(r->d[1], (uint16_t)py);
    r->d[2] = rd32(m, a4 + 0x0010u) + (uint32_t)pz;                 /* 0x057ADA add.l $10(a4), d2 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x0044u));             /* 0x057ADE move.w $44(a4), d4 */

    if ((uint8_t)r->d[7] == 0u) {                                   /* 0x057AE2 tst.b d7 ; bne.b $57aee */
        push_long(m, r, 0x00057AECu);                               /* 0x057AE6 jsr $29a0e.l */
        if (Gl_029A0E(m, r) < 0) return -1;
        r->a[7] += 4u;                                              /* 0x057AEC rts */
        return 0;
    } else {
        push_long(m, r, 0x00057AF4u);                               /* 0x057AEE jsr $29a60.l */
        if (Gl_029A60(m, r) < 0) return -1;
        r->a[7] += 4u;                                              /* 0x057AF4 rts */
        return 0;
    }
}

/* Shared boss tick tail at 0x0571AC..0x057AA8. */
static int sub_0571AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a4 + 0x02F0u) >= 0) {                      /* 0x0571AC tst.w $2f0(a4) ; bmi.b $571b6 */
        /* 0x0571B2 (no capture reaches it yet, not counted) */
        wr16(m, a4 + 0x02F0u, (uint16_t)(rd16(m, a4 + 0x02F0u) - 1u));
    }
    if (rd8(m, a4 + 0x0122u) == 0u && rd8(m, a4 + 0x0062u) == 0u
        && rd8(m, a5 - 0x34EFu) != 0u && (int16_t)rd16(m, a4 + 0x02F0u) < 0) {
        wr16(m, a5 - 0x5CE4u, 1u);                                  /* 0x0571CE move.w #$1, -$5ce4(a5) */
        wr16(m, a4 + 0x00DEu, 0x0040u);                             /* 0x0571D4 move.w #$40, $de(a4) */
        wr32(m, a4 + 0x0004u, 0x00057C08u);                         /* 0x0571DA move.l #$57c08, $4(a4) */
        push_word(m, r, 0x004Fu);                                   /* 0x0571E2 move.w #$4f, -(a7) */
        push_long(m, r, 0x000571ECu);                               /* 0x0571E6 jsr $b57d2.l */
        if (Gl_0B57D2(m, r) < 0) return -1;
        r->a[7] += 2u;                                              /* 0x0571EC addq.l #$2, a7 */

        r->a[0] = a4 + 0x00C0u;                                     /* 0x0571EE lea.l $c0(a4), a0 */
        push_long(m, r, 0x000571F8u);                               /* 0x0571F2 jsr $30884.l */
        if (Gl_030884(m, r) < 0) return -1;

        r->a[0] = a4 + 0x00B8u;                                     /* 0x0571F8 lea.l $b8(a4), a0 */
        push_long(m, r, 0x00057202u);                               /* 0x0571FC jsr $30884.l */
        if (Gl_030884(m, r) < 0) return -1;

        r->a[0] = a4 + 0x00B4u;                                     /* 0x057202 lea.l $b4(a4), a0 */
        push_long(m, r, 0x0005720Cu);                               /* 0x057206 jsr $30884.l */
        if (Gl_030884(m, r) < 0) return -1;
    }

    /* 0x05720C */
    uint8_t b274 = (uint8_t)(rd8(m, a4 + 0x0274u) + 1u);
    wr8(m, a4 + 0x0274u, b274);
    uint16_t d0 = ((b274 & 1u) != 0u) ? 0x00A2u : 0x009Eu;
    wr16(m, a4 + 0x0276u, d0);
    r->d[0] = set_word(r->d[0], d0);

    if (rd8(m, a4 + 0x010Cu) != 0u) {
        /* 0x05722A (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x057282 */
    int16_t z10 = (int16_t)(((int32_t)rd32(m, a4 + 0x0010u) >> 8) + 0x0100);
    int32_t d1s = 0x00012000 / z10;
    int16_t d4 = (int16_t)(0x0100 - (int16_t)d1s);
    if (d4 < 0) d4 = 0;
    wr16(m, a4 + 0x0044u, (uint16_t)d4);
    r->d[4] = set_word(r->d[4], (uint16_t)d4);

    int32_t px = (int32_t)(rd32(m, a4 + 0x0008u) - rd32(m, a5 - 0x2968u));
    int32_t py = (int32_t)rd32(m, a4 + 0x000Cu);
    int16_t z2 = (int16_t)(((int32_t)rd32(m, a4 + 0x0010u) >> 8) + 0x0100);
    int16_t sx = (int16_t)(px / z2);
    int16_t sy = (int16_t)(py / z2);
    wr16(m, a4 + 0x0024u, (uint16_t)sx);
    wr16(m, a4 + 0x0026u, (uint16_t)sy);

    r->d[0] = ((uint32_t)(uint16_t)(px % z2) << 16) | (uint16_t)sx;
    r->d[1] = ((uint32_t)(uint16_t)(py % z2) << 16) | (uint16_t)sy;
    r->d[2] = rd32(m, a4 + 0x0010u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[5] = 0u;
    r->a[0] = 0x000C1CCEu;
    push_long(m, r, 0x000572E0u);                                   /* 0x0572DA jsr $29a60.l */
    if (Gl_029A60(m, r) < 0) return -1;

    if (rd8(m, a4 + 0x0062u) != 0u) {
        /* 0x0572E8 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a4 + 0x00C7u) == 0u || rd8(m, a4 + 0x00C6u) == 0u) {
        /* 0x057374 / 0x057466 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a4 + 0x0062u) != 0u) {
        /* 0x057556 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a4 + 0x00C5u) != 2u || rd8(m, a4 + 0x00C4u) != 2u) {
        /* 0x057686 / 0x0576DC (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x057728 */
    uint16_t d3 = rd16(m, a4 + 0x02BAu);
    r->d[3] = set_word(r->d[3], d3);
    if (rd8(m, a4 + 0x0118u) == 0u) {
        r->a[0] = a4 + 0x00C0u;
        push_long(m, r, 0x0005773Cu);                               /* 0x057736 jsr $307f8.l */
        if (Gl_0307F8(m, r) < 0) return -1;
        uint16_t hit = (uint16_t)r->d[1] & 0x3FFFu;
        r->d[0] = set_word(r->d[0], hit);
        if (hit != 0u) {
            /* 0x057744 (no capture reaches it yet, not counted) */
            if ((int16_t)rd16(m, a4 + 0x0066u) > 0 && rd8(m, a4 + 0x0122u) == 0u) {
                wr16(m, a4 + 0x0066u, (uint16_t)(rd16(m, a4 + 0x0066u) - hit));
            }
            if ((int16_t)rd16(m, a4 + 0x0064u) < 0) {
                wr16(m, a4 + 0x0064u, 1u);
            }
        }
        d3 = rd16(m, a4 + 0x02BAu);
        int16_t w64 = (int16_t)rd16(m, a4 + 0x0064u);
        if (w64 >= 0) {
            /* 0x05776A (no capture reaches it yet, not counted) */
            w64--;
            wr16(m, a4 + 0x0064u, (uint16_t)w64);
            if (w64 >= 0) d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);
    }

    /* 0x057772 */
    int16_t d5 = (int16_t)(((int16_t)rd16(m, a4 + 0x00B2u) >> 7) + 2) & 3;
    r->d[5] = set_word(r->d[5], (uint16_t)d5);
    r->d[7] = 1u;
    r->d[6] = 0x0Au;
    r->a[0] = 0x000C230Au;
    push_long(m, r, 0x0005778Cu);                                   /* 0x057788 jsr $57aaa(pc) */
    if (sub_057AAA(m, r) < 0) return -1;

    if (rd8(m, a4 + 0x0118u) == 0u && rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x00AEu) == 0u) {
        /* 0x05779E (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a4 + 0x006Au) == 0u) {
        /* 0x0577D4 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x057A78 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);
    r->d[5] = 0u;
    r->d[7] = 1u;
    r->d[6] = 0x0Bu;
    r->a[0] = 0x000C1CD4u;
    push_long(m, r, 0x00057A90u);                                   /* 0x057A8C jsr $57b56(pc) */
    if (Gl_057B56(m, r) < 0) return -1;

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);
    r->d[5] = 0u;
    r->d[7] = 1u;
    r->d[6] = 0x0Bu;
    r->a[0] = 0x000C1CDAu;
    push_long(m, r, 0x00057AA8u);                                   /* 0x057AA4 jsr $57b56(pc) */
    if (Gl_057B56(m, r) < 0) return -1;

    r->a[7] += 4u;                                                  /* 0x057AA8 rts */
    return 0;
}

int Gl_057C1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x00DCu, 0u);                                      /* 0x057C1C clr.w $dc(a4) */
    uint16_t orig = rd16(m, a4 + 0x00DEu);                          /* 0x057C20 subq.w #$1, $de(a4) */
    uint16_t next = (uint16_t)(orig - 1u);
    wr16(m, a4 + 0x00DEu, next);
    if (orig <= 1u) {                                               /* 0x057C24 bhi.b $57c2e */
        wr32(m, a4 + 0x0004u, 0x00057C74u);                         /* 0x057C26 move.l #$57c74, $4(a4) */
    }

    r->d[2] = set_word(r->d[2], 4u);                                /* 0x057C2E move.w #$4, d2 */
    r->a[0] = 0x00055C8Au;                                          /* 0x057C32 lea.l $55c8a(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x5684u);                           /* 0x057C36 move.w #$5684, d0 */
    r->d[1] = set_word(r->d[1], 0x000Eu);                           /* 0x057C3A move.w #$e, d1 */
    push_long(m, r, 0x00057C44u);                                   /* 0x057C3E jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0) return -1;

    r->d[2] = set_word(r->d[2], 4u);                                /* 0x057C44 move.w #$4, d2 */
    r->a[0] = 0x00055CA8u;                                          /* 0x057C48 lea.l $55ca8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x56C4u);                           /* 0x057C4C move.w #$56c4, d0 */
    r->d[1] = set_word(r->d[1], 0x000Eu);                           /* 0x057C50 move.w #$e, d1 */
    push_long(m, r, 0x00057C5Au);                                   /* 0x057C54 jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0) return -1;

    r->d[2] = set_word(r->d[2], 4u);                                /* 0x057C5A move.w #$4, d2 */
    r->a[0] = 0x00055666u;                                          /* 0x057C5E lea.l $55666(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x5984u);                           /* 0x057C62 move.w #$5984, d0 */
    r->d[1] = set_word(r->d[1], 0x000Eu);                           /* 0x057C66 move.w #$e, d1 */
    push_long(m, r, 0x00057C70u);                                   /* 0x057C6A jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0) return -1;

    return sub_0571AC(m, r);                                        /* 0x057C70 jmp $571ac(pc) */
}
