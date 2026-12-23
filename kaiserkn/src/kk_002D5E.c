/* ROM 0x002D5E: queue a rotate task (0x002E18 left by one word, 0x002E28 right) into the 16-slot queue at A5-0x28C. Nothing known calls them.
 * Entries: 0x002D5E, 0x002D6C */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x002C92: save A0-A1 below the return address and find a free slot in A5-0x28C (1 = found). */
static int find_slot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                                 /* 0x002C92 move.l (a7)+, d1 */
    int found = 0;

    r->a[7] += 4u;
    push_long(m, r, r->a[1]);                                        /* 0x002C94 movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, ret);                                            /* 0x002C98 move.l d1, -(a7) */
    r->a[0] = r->a[5] - 0x28Cu;                                      /* 0x002C9A lea.l -$28c(a5), a0 */
    r->d[1] = 0xFu;                                                  /* 0x002C9E moveq #$f, d1 */
    do {
        if (rd32(m, r->a[0]) == 0u) { found = 1; break; }            /* 0x002CA0 tst.l (a0) ; 0x002CA2 beq.b $2cac */
        r->a[0] += 0x12u;                                            /* 0x002CA4 lea.l $12(a0), a0 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));       /* 0x002CA8 dbra d1, $2ca0 */
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    r->a[7] += 4u;                                                   /* 0x002CAC rts */
    return found;
}

int Kk_002D5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int found, right = r->pc == 0x002D6Cu;

    if (right) {
        push_long(m, r, 0x002D70u);                                  /* 0x002D6C jsr $2c92(pc) */
        found = find_slot(m, r);                                     /* 0x002D70 bne.w $2c8c */
    } else {
        push_long(m, r, 0x002D62u);                                  /* 0x002D5E jsr $2c92(pc) */
        found = find_slot(m, r);                                     /* 0x002D62 bne.w $2c8c */
    }
    if (!found) {
        r->a[0] = rd32(m, r->a[7]);                                  /* 0x002C8C movem.l (a7)+, a0-a1 ; 0x002C90 rts */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] = sp;
        return rts(m, r);
    }
    if (right)
        r->a[1] = 0x002E28u;                                         /* 0x002D74 lea.l $2e28(pc), a1 ; 0x002D78 bra.b $2d38 */
    else
        r->a[1] = 0x002E18u;                                         /* 0x002D66 lea.l $2e18(pc), a1 ; 0x002D6A bra.b $2d38 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                  /* 0x002D38 move.l d0, $6(a0) */
    wr32(m, r->a[0] + 0xEu, rd32(m, r->a[7] + 4u));                  /* 0x002D3C move.l $4(a7), $e(a0) */
    push_long(m, r, 0x002D46u);                                      /* 0x002D42 jsr $2cae(pc) */
    r->a[0] += 4u;                                                   /* 0x002CAE addq.l #$4, a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, r->a[5] - 0x16Cu) + 1u)); /* 0x002CB0 move.w -$16c(a5), d1 ; 0x002CB4 addq.w #$1, d1 */
    if ((uint16_t)r->d[1] == 0u) r->d[1] = 1u;                       /* 0x002CB6 bne.b $2cba ; 0x002CB8 moveq #$1, d1 */
    wr16(m, r->a[5] - 0x16Cu, (uint16_t)r->d[1]);                    /* 0x002CBA move.w d1, -$16c(a5) */
    wr16(m, r->a[0], (uint16_t)r->d[1]);                             /* 0x002CBE move.w d1, (a0) */
    r->a[7] += 4u;                                                   /* 0x002CC0 rts */
    wr32(m, r->a[0] - 4u, r->a[1]);                                  /* 0x002D46 move.l a1, -$4(a0) */
    r->d[1] = 0u;                                                    /* 0x002D4A moveq #$0, d1 */
    r->a[1] = rd32(m, r->a[7] + 4u);                                 /* 0x002C86 addq.w #$4, a7 ; 0x002C88 movea.l (a7)+, a1 */
    r->a[7] = sp;
    return rts(m, r);                                                /* 0x002C8A rts */
}
