/* ROM 0x040838: dead task coroutine (spawns task 3 at unrelocated 0x12ED24 via trap #1, jumps to unrelocated 0x12DCB6, waits via trap #5 for start/flag clear, kills task 3 via trap #2, clears A5+0x2F5A, and yields via trap #5 before rts). */
#include "pb_auto.h"

/* Local helper for TRAP #2 handler at 0x000F9E (not counted here). */
static int trap2_040838(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t exc_sp = sp - 8u;
    uint32_t save_sp = exc_sp - 8u;
    uint32_t d0, d1;

    wr16(m, sp - 2u, 0x0088u);
    wr32(m, sp - 6u, ret_pc);
    wr16(m, sp - 8u, (uint16_t)r->sr);
    r->sr |= 0x0700u;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    d0 = rd32(m, save_sp + 0x10u);
    d1 = set_word(r->d[1], rd16(m, a5 - 0x29BAu));
    d0 &= ~(1u << (d1 & 31u));
    d0 &= 0xFFFFFFFEu;
    d0 = ~d0;
    wr32(m, a5 - 0x29B8u, rd32(m, a5 - 0x29B8u) & d0);

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->sr = rd16(m, exc_sp);
    r->a[7] = sp;
    return 0;
}

static void trap5_040838(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint16_t sr = (uint16_t)r->sr;

    push_word(m, r, 0x0094u);
    push_long(m, r, ret_pc);
    push_word(m, r, sr);
    r->sr = (uint16_t)((sr & 0x3FFFu) | 0x2000u);
    r->pc = 0x00001108u;
}

int Pb_040838(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x00040854u: goto L_040854;
    case 0x00040856u: goto L_040856;
    case 0x00040876u: goto L_040876;
    case 0x00040886u: goto L_040886;
    default: break;
    }

    wr8(m, a5 - 0x04E6u, (uint8_t)(rd8(m, a5 - 0x04E6u) | 0x01u)); /* 0x040838 bset.b #$0, -$4e6(a5) */
    push_long(m, r, 0x00000003u);                   /* 0x04083E move.l #$3, -(a7) */
    r->sr &= 0xFFF0u;
    push_long(m, r, 0x0012ED24u);                   /* 0x040844 pea.l $12ed24.l */
    push_word(m, r, 0x0084u);                       /* 0x04084A trap #$1 */
    push_long(m, r, 0x0004084Cu);
    push_word(m, r, (uint16_t)r->sr);
    if ((rc = Pb_001006(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x04084C addq.l #$8, a7 */

    push_long(m, r, 0x00040854u);                   /* 0x04084E jsr $12dcb6.l (unrelocated target) */
    r->pc = 0x0012DCB6u;
    return 0;

L_040854:
    trap5_040838(m, r, 0x00040856u);                /* 0x040854 trap #$5 */
    return 0;

L_040856:
    if ((rd8(m, a5 - 0x06ACu) & 0x80u) != 0u) {     /* 0x040856..0x04085C btst.b #$7, -$6ac(a5) ; beq.b $4086c */
        if ((rd8(m, a5 - 0x06A7u) & 0x80u) != 0u) { /* 0x04085E..0x040864 btst.b #$7, -$6a7(a5) ; beq.b $4086c */
            wr8(m, a5 - 0x04E6u, (uint8_t)(rd8(m, a5 - 0x04E6u) & (uint8_t)~0x01u)); /* 0x040866 bclr.b #$0, -$4e6(a5) */
        }
    }
    if ((rd8(m, a5 - 0x04E6u) & 0x01u) != 0u) {     /* 0x04086C..0x040872 btst.b #$0, -$4e6(a5) ; bne.b $40854 */
        r->sr &= ~0x0004u;
        goto L_040854;
    }
    r->sr |= 0x0004u;
    trap5_040838(m, r, 0x00040876u);                /* 0x040874 trap #$5 */
    return 0;

L_040876:
    push_long(m, r, 0x00000008u);                   /* 0x040876 move.l #$8, -(a7) */
    r->sr &= 0xFFF0u;
    trap2_040838(m, r, 0x0004087Eu);                /* 0x04087C trap #$2 */
    r->a[7] += 4u;                                  /* 0x04087E addq.l #$4, a7 */
    wr8(m, a5 + 0x2F5Au, 0x00u);                    /* 0x040880 sf.b $2f5a(a5) */
    trap5_040838(m, r, 0x00040886u);                /* 0x040884 trap #$5 */
    return 0;

L_040886:
    r->pc = rd32(m, r->a[7]);                       /* 0x040886 rts */
    r->a[7] += 4u;
    return 0;
}
