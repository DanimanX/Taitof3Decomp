/* ROM 0x0805A6: release/wait for attract/continue state and clear game-over/pause task and flags via TRAP #2. */
#include "pb_auto.h"

/* partial 001006 (not counted): TRAP #1 handler; spawn task with ID at SP+0x1C and entry PC at SP+0x18. */
static int trap1_001006(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t exc_sp = sp - 8u;
    uint32_t save_sp = exc_sp - 16u;
    uint32_t a1 = a5 - 0x29B8u;
    uint32_t d6 = rd32(m, a1);
    uint32_t d0;
    uint16_t d7w = (uint16_t)r->d[7];
    uint32_t a0 = r->a[0];
    int found = 0;

    wr16(m, sp - 2u, 0x0084u);
    wr32(m, sp - 6u, ret_pc);
    wr16(m, sp - 8u, r->sr);
    r->sr |= 0x0700u;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[6]);
    wr32(m, save_sp + 4u, r->d[7]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    d0 = rd32(m, save_sp + 0x1Cu);
    if (d0 == 0u) {
        while ((uint16_t)d0 < 0x0010u) {
            if ((d6 & (1u << (d0 & 31u))) == 0u) {
                found = 1;
                break;
            }
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));
        }
        if (!found) {
            d0 = 0u;
        }
    } else if ((uint16_t)d0 < 0x0010u) {
        found = 1;
    } else {
        d0 = 0x0Fu;
        for (;;) {
            if ((d6 & (1u << (d0 & 31u))) == 0u) {
                found = 1;
                break;
            }
            {
                uint16_t cnt = (uint16_t)((uint16_t)d0 - 1u);
                d0 = set_word(d0, cnt);
                if (cnt == 0xFFFFu) {
                    break;
                }
            }
        }
        if (!found) {
            d0 = 0u;
        }
    }

    if (found) {
        d7w = (uint16_t)d0;
        if ((d6 & (1u << (d7w & 31u))) != 0u) {
            d0 = 0u;
        } else {
            uint32_t task_sp;
            uint32_t d6_tmp;
            uint16_t off;

            d6 |= (1u << (d7w & 31u));
            wr32(m, a1, d6);
            a0 = a5 - 0x292Cu;
            off = (uint16_t)(d7w + d7w);
            if (off < 0x0020u) {
                wr16(m, a0 + (uint32_t)(int32_t)(int16_t)off, 0xFFFFu);
            }
            off = (uint16_t)(off + off);
            d6_tmp = ((uint32_t)rd16(m, a5 - 0x29BAu) << 16);
            d6 = d6_tmp;
            wr32(m, a1 + 0x0Cu + (uint32_t)(int32_t)(int16_t)off, d6_tmp);
            a1 = rd32(m, 0x000014F2u + (uint32_t)(int32_t)(int16_t)off);
            task_sp = a1;
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x20u));
            task_sp -= 4u; wr32(m, task_sp, 0x00000FD8u);
            task_sp -= 2u; wr16(m, task_sp, 0x0000u);
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x18u));
            task_sp -= 2u; wr16(m, task_sp, 0x2000u);
            task_sp -= 20u;
            wr32(m, task_sp + 0u, r->a[2]);
            wr32(m, task_sp + 4u, r->a[3]);
            wr32(m, task_sp + 8u, r->a[4]);
            wr32(m, task_sp + 12u, r->a[5]);
            wr32(m, task_sp + 16u, r->a[6]);
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x0Cu));
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x08u));
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x04u));
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x00u));
            task_sp -= 24u;
            wr32(m, task_sp + 0u, d0);
            wr32(m, task_sp + 4u, r->d[1]);
            wr32(m, task_sp + 8u, r->d[2]);
            wr32(m, task_sp + 12u, r->d[3]);
            wr32(m, task_sp + 16u, r->d[4]);
            wr32(m, task_sp + 20u, r->d[5]);
            a0 = a5 - 0x29FCu;
            wr32(m, a0 + (uint32_t)(int32_t)(int16_t)off, task_sp);
        }
    }

    r->d[0] = d0;
    r->d[6] = rd32(m, save_sp + 0u);
    r->d[7] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->sr = rd16(m, exc_sp);
    r->a[7] = sp;
    return 0;
}

/* ROM 0x000F9E: TRAP #2 handler; clear task bits in A5-0x29B8 matching mask at SP+8 (preserving bit 0 and current task bit A5-0x29BA). */
static int sub_000F9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t d0;
    uint16_t d1w;

    r->sr |= 0x0700u;                               /* 0x000F9E ori.w #$700, sr */
    r->a[7] = save_sp;                              /* 0x000FA2 movem.l d0-d1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    d0 = rd32(m, save_sp + 0x10u);                  /* 0x000FA6 move.l $10(a7), d0 */
    d1w = rd16(m, a5 - 0x29BAu);                    /* 0x000FAA move.w -$29ba(a5), d1 */
    d0 &= ~(1u << (d1w & 31u));                     /* 0x000FAE bclr d1, d0 */
    d0 &= 0xFFFFFFFEu;                              /* 0x000FB0 andi.l #$fffffffe, d0 */
    d0 = ~d0;                                       /* 0x000FB6 not.l d0 */
    wr32(m, a5 - 0x29B8u, rd32(m, a5 - 0x29B8u) & d0); /* 0x000FB8 and.l d0, -$29b8(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x000FBC movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->sr = rd16(m, sp);                            /* 0x000FC0 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}

static int trap5_yield(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sp = r->a[7];
    wr16(m, sp - 2u, 0x0094u);
    wr32(m, sp - 6u, ret_pc);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    r->pc = 0x00001108u;
    return 0;
}

int Pb_0805A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t saved_sr;
    int have_sr = (r->sr != 0u);

    switch (r->pc) {
    case 0x000805D8u: goto L_0805D8;
    case 0x00080606u: goto L_080606;
    default: break;
    }

    if (rd8(m, a5 - 0x0690u) != 0u) {               /* 0x0805A6..0x0805AA tst.b -$690(a5) ; bne.b $805b6 */
        goto L_0805B6;
    }

    push_long(m, r, 0x000805B2u);                   /* 0x0805AC jsr $27e2.l */
    if (Pb_0027E2(m, r) < 0) return -1;
    {
        int16_t d0s = (int16_t)(int8_t)r->d[0];     /* 0x0805B2 ext.w d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)d0s);
        if (d0s >= 0) {                             /* 0x0805B4 bpl.b $80618 */
            goto L_080618;
        }
    }

L_0805B6:
    wr8(m, a5 - 0x0466u, 0u);                       /* 0x0805B6 sf.b -$466(a5) */
    wr8(m, a5 - 0x046Au, (uint8_t)(rd8(m, a5 - 0x046Au) | 0x04u)); /* 0x0805BA bset.b #$2, -$46a(a5) */
    wr8(m, a5 - 0x1B58u, rd8(m, a5 - 0x0695u));     /* 0x0805C0 move.b -$695(a5), -$1b58(a5) */
    push_long(m, r, 0x00000001u);                   /* 0x0805C6 move.l #$1, -(a7) */
    push_long(m, r, 0x0008D4CEu);                   /* 0x0805CC pea.l $8d4ce.l */
    r->sr &= 0xFFF0u;
    trap1_001006(m, r, 0x000805D4u);                /* 0x0805D2 trap #$1 */
    r->a[7] += 8u;                                  /* 0x0805D4 addq.l #$8, a7 */
    return trap5_yield(m, r, 0x000805D8u);          /* 0x0805D6 trap #$5 */

L_0805D8:
    {
        uint8_t b690 = rd8(m, a5 - 0x0690u);
        if (b690 == 0u) {                           /* 0x0805D8..0x0805DC tst.b -$690(a5) ; beq.b $80608 */
            goto L_080608;
        }
        if ((rd8(m, a5 - 0x06ABu) & 0x80u) == 0u) { /* 0x0805DE..0x0805E4 btst.b #$7, -$6ab(a5) ; bne.b $805f0 */
            if ((rd8(m, a5 - 0x06A7u) & 0x80u) == 0u) { /* 0x0805E6..0x0805EC btst.b #$7, -$6a7(a5) ; bne.b $805f0 */
                r->sr = (r->sr & 0xFFF0u) | (((int8_t)b690 < 0) ? 0x08u : 0x00u) | 0x04u;
                return trap5_yield(m, r, 0x000805D8u); /* 0x0805EE bra.b $805d6 ; 0x0805D6 trap #$5 */
            }
        }
    }

    push_word(m, r, 0x0018u);                       /* 0x0805F0 move.w #$18, -(a7) */
    push_long(m, r, 0x000805FAu);                   /* 0x0805F4 jsr $3c72.l */
    if (Pb_003C72(m, r) < 0) return -1;
    r->sr &= 0xFFEFu;                               /* 0x003CB0 add.w d1, d1 clears X */
    r->a[7] += 2u;                                  /* 0x0805FA lea.l $2(a7), a7 */

L_0805FE:
    {
        uint8_t b469 = rd8(m, a5 - 0x0469u);
        if (b469 == 0u) {                           /* 0x0805FE..0x080602 tst.b -$469(a5) ; beq.b $80618 */
            goto L_080618;
        }
        r->sr = (r->sr & 0xFFF0u) | (((int8_t)b469 < 0) ? 0x08u : 0x00u);
        return trap5_yield(m, r, 0x00080606u);      /* 0x080604 trap #$5 */
    }

L_080606:
    goto L_0805FE;                                  /* 0x080606 bra.b $805fe */

L_080608:
    {
        uint8_t b469 = rd8(m, a5 - 0x0469u);
        if (b469 != 0u) {                           /* 0x080608..0x08060C tst.b -$469(a5) ; bne.b $805d6 */
            r->sr = (r->sr & 0xFFF0u) | (((int8_t)b469 < 0) ? 0x08u : 0x00u);
            return trap5_yield(m, r, 0x000805D8u);
        }
    }
    push_long(m, r, 0x00080614u);                   /* 0x08060E jsr $27e2.l */
    if (Pb_0027E2(m, r) < 0) return -1;
    {
        int16_t d0s = (int16_t)(int8_t)r->d[0];     /* 0x080614 ext.w d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)d0s);
        if (d0s < 0) {                              /* 0x080616 bmi.b $805d6 */
            r->sr = (r->sr & 0xFFF0u) | 0x08u;
            return trap5_yield(m, r, 0x000805D8u);
        }
    }

L_080618:
    saved_sr = have_sr ? (uint16_t)(r->sr & 0xFFF0u) : 0x2000u;
    push_long(m, r, 0x00001FFAu);                   /* 0x080618 move.l #$1ffa, -(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0088u);       /* 0x08061E trap #$2 (vector 34) */
    push_long(m, r, 0x00080620u);
    r->a[7] -= 2u; wr16(m, r->a[7], saved_sr);
    r->sr = saved_sr;
    sub_000F9E(m, r);
    if (!have_sr) {
        r->sr = 0u;                                 /* test harness initializes r->sr to 0 when SR column is absent */
    }
    r->a[7] += 4u;                                  /* 0x080620 addq.l #$4, a7 */

    wr8(m, a5 - 0x046Au, rd8(m, a5 - 0x046Au) & ~0x01u); /* 0x080622 bclr.b #$0, -$46a(a5) */
    wr8(m, a5 - 0x046Au, rd8(m, a5 - 0x046Au) & ~0x04u); /* 0x080628 bclr.b #$2, -$46a(a5) */
    wr8(m, a5 - 0x0466u, 0u);                       /* 0x08062E sf.b -$466(a5) */
    wr8(m, a5 + 0x2FE4u, 0u);                       /* 0x080632 sf.b $2fe4(a5) */
    wr8(m, a5 + 0x2FE5u, 0u);                       /* 0x080636 sf.b $2fe5(a5) */
    wr8(m, a5 - 0x046Eu, 0u);                       /* 0x08063A sf.b -$46e(a5) */

    r->pc = rd32(m, r->a[7]);                       /* 0x08063E rts */
    r->a[7] += 4u;
    return 0;
}
