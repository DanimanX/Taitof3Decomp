/* ROM 0x03F3B0: task-body segment that spawns two tasks (0x03D5E0/0x03D45E), kills/respawns task 0x0B (and 0x65 if A5+0x3161 bit 2 set), yields via 0x000A86, then clears both fighter structs, initializes their positions from Kk_080BAC (+/-0x50), and runs Kk_00C90C on each. */
#include "kk_auto.h"

/* ROM 0x000CBA: kill existing task matching word arg via Kk_000B56, then fall through into Kk_000CC4 to respawn it. */
static int kk_03f3b0_cba(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);                           /* 0x000CBA move.w $4(a7), -(a7) */
    push_word(m, r, id);
    push_long(m, r, 0x00000CC2u);                                  /* 0x000CBE jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x00000A86u;                                       /* 0x000B94 bra.w $a86 (not run in this copy, not counted here: validated in another file) */
        return 1;
    }
    r->a[7] += 2u;                                                 /* 0x000CC2 addq.l #$2, a7 */
    if (Kk_000CC4(m, r) < 0) {                                     /* fall through to 0x000CC4 */
        return -1;
    }
    return 0;
}

int Kk_03F3B0(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x03F44Au) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x03F44A rts */
        r->a[7] += 4u;
        return 0;
    }

    uint32_t a5 = r->a[5];
    uint16_t i;
    uint16_t d1w;

    switch (r->pc) {
    case 0x0003F3B0u: goto L_03F3B0;
    case 0x0003F3F4u: goto L_03F3F4;
    default: return -1;
    }

L_03F3B0:
    push_long(m, r, 0x0003D5E0u);                                  /* 0x03F3B0 move.l #$3d5e0, -(a7) */
    push_word(m, r, 0x0003u);                                      /* 0x03F3B6 move.w #$3, -(a7) */
    push_long(m, r, 0x0003F3BEu);                                  /* 0x03F3BA jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x03F3BE addq.l #$6, a7 */

    push_long(m, r, 0x0003D45Eu);                                  /* 0x03F3C0 move.l #$3d45e, -(a7) */
    push_word(m, r, 0x0003u);                                      /* 0x03F3C6 move.w #$3, -(a7) */
    push_long(m, r, 0x0003F3CEu);                                  /* 0x03F3CA jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x03F3CE addq.l #$6, a7 */

    push_word(m, r, 0x000Bu);                                      /* 0x03F3D0 move.w #$b, -(a7) */
    push_long(m, r, 0x0003F3D8u);                                  /* 0x03F3D4 jsr $cba.w */
    {
        int rc = kk_03f3b0_cba(m, r);
        if (rc != 0) return rc > 0 ? 0 : -1;
    }
    r->a[7] += 2u;                                                 /* 0x03F3D8 addq.l #$2, a7 */

    if ((rd8(m, a5 + 0x3161u) & 0x04u) != 0u) {                    /* 0x03F3DA..0x03F3E0 btst.b #$2, $3161(a5) ; beq.b $3f3ec */
        push_word(m, r, 0x0065u);                                  /* 0x03F3E2 move.w #$65, -(a7) */
        push_long(m, r, 0x0003F3EAu);                              /* 0x03F3E6 jsr $cba.w */
        {
            int rc = kk_03f3b0_cba(m, r);
            if (rc != 0) return rc > 0 ? 0 : -1;
        }
        r->a[7] += 2u;                                             /* 0x03F3EA addq.l #$2, a7 */
    }

    push_word(m, r, 0x0001u);                                      /* 0x03F3EC move.w #$1, -(a7) */
    push_long(m, r, 0x0003F3F4u);                                  /* 0x03F3F0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_03F3F4:
    r->a[7] += 2u;                                                 /* 0x03F3F4 addq.l #$2, a7 */

    r->a[0] = a5 + 0x31CCu;                                        /* 0x03F3F6 lea.l $31cc(a5), a0 */
    for (i = 0; i <= 0x00DFu; i++) {                               /* 0x03F3FA..0x03F400 */
        wr8(m, r->a[0]++, 0u);
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);

    r->a[0] = a5 + 0x33CCu;                                        /* 0x03F404 lea.l $33cc(a5), a0 */
    for (i = 0; i <= 0x00DFu; i++) {                               /* 0x03F408..0x03F40E */
        wr8(m, r->a[0]++, 0u);
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);

    wr16(m, a5 + 0x3948u, 0u);                                     /* 0x03F412 clr.w $3948(a5) */
    wr16(m, a5 + 0x39B4u, 0u);                                     /* 0x03F416 clr.w $39b4(a5) */

    push_long(m, r, 0x0003F420u);                                  /* 0x03F41A jsr $80bac.l */
    if (Kk_080BAC(m, r) < 0) return -1;
    d1w = (uint16_t)r->d[0];                                       /* 0x03F420 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], d1w);

    r->a[2] = a5 + 0x31CCu;                                        /* 0x03F422 lea.l $31cc(a5), a2 */
    wr16(m, r->a[2] + 4u, d1w);                                    /* 0x03F426 move.w d1, $4(a2) */
    wr16(m, r->a[2] + 4u, (uint16_t)(rd16(m, r->a[2] + 4u) + 0x0050u)); /* 0x03F42A addi.w #$50, $4(a2) */
    push_long(m, r, 0x0003F436u);                                  /* 0x03F430 jsr $c90c.l */
    if (Kk_00C90C(m, r) < 0) return -1;

    r->a[2] = a5 + 0x33CCu;                                        /* 0x03F436 lea.l $33cc(a5), a2 */
    wr16(m, r->a[2] + 4u, d1w);                                    /* 0x03F43A move.w d1, $4(a2) */
    wr16(m, r->a[2] + 4u, (uint16_t)(rd16(m, r->a[2] + 4u) - 0x0050u)); /* 0x03F43E subi.w #$50, $4(a2) */
    push_long(m, r, 0x0003F44Au);                                  /* 0x03F444 jsr $c90c.l */
    if (Kk_00C90C(m, r) < 0) return -1;

    r->pc = 0x0003F44Au;                                           /* Stop before the return instruction. */
    return 0;
}
