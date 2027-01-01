/* ROM 0x08E000: title/attract animation sequence after 0x08DFFC (expects word arg on stack); plays sounds 0x69/0x6A/0x6B via Pb_003C72, waits via Pb_08E068, uploads sprites at 0x8E308 via Pb_08ABE0, and yields via trap #$5. */
#include "pb_auto.h"

/* Run wait-loop coroutine 0x08E068 for (d7_val + 1) frames with D6.b = 0. */
static int wait_08E068(const f3mem_t *m, f3regs_t *r, uint16_t d7_val, uint32_t ret_pc)
{
    int rc;

    r->d[6] &= 0xFFFFFF00u;                         /* sf.b d6 */
    r->d[7] = set_word(r->d[7], d7_val);            /* move.w #d7_val, d7 */
    r->sr &= 0xFFE0u;                               /* move.w #imm, d7 clears N/Z/V/C (and prior add.w d1,d1 cleared X) */
    push_long(m, r, ret_pc);
    r->pc = 0x0008E068u;
    if ((rc = Pb_08E068(m, r)) < 0) return rc;
    if (r->pc != 0x0008E128u) return 0;             /* yielded at trap #$5 (0x001108) */
    r->a[7] += 4u;                                  /* 0x08E128 rts pops return address */
    return 1;
}

int Pb_08E000(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x08E000u: goto L_08E000;
    case 0x08E066u: goto L_08E066;
    default: return -1;
    }

L_08E000:
    push_long(m, r, 0x0008E006u);                   /* 0x08E000 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x08E006 lea.l $2(a7), a7 */
    rc = wait_08E068(m, r, 0x003Bu, 0x0008E014u);   /* 0x08E00A..0x08E010 sf.b d6 ; move.w #$3b, d7 ; bsr.w $8e068 */
    if (rc <= 0) return rc;

    /* 0x08E014..0x08E064 (no capture reaches it yet, not counted) */
    push_word(m, r, 0x006Au);                       /* 0x08E014 move.w #$6a, -(a7) (no capture reaches it yet, not counted) */
    push_long(m, r, 0x0008E01Eu);                   /* 0x08E018 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x08E01E lea.l $2(a7), a7 */
    rc = wait_08E068(m, r, 0x001Du, 0x0008E02Cu);   /* 0x08E022..0x08E028 sf.b d6 ; move.w #$1d, d7 ; bsr.w $8e068 */
    if (rc <= 0) return rc;

    push_word(m, r, 0x006Bu);                       /* 0x08E02C move.w #$6b, -(a7) (no capture reaches it yet, not counted) */
    push_long(m, r, 0x0008E036u);                   /* 0x08E030 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x08E036 lea.l $2(a7), a7 */
    rc = wait_08E068(m, r, 0x003Bu, 0x0008E044u);   /* 0x08E03A..0x08E040 sf.b d6 ; move.w #$3b, d7 ; bsr.w $8e068 */
    if (rc <= 0) return rc;

    rc = wait_08E068(m, r, 0x00B3u, 0x0008E04Eu);   /* 0x08E044..0x08E04A sf.b d6 ; move.w #$b3, d7 ; bsr.w $8e068 */
    if (rc <= 0) return rc;

    r->a[0] = 0x0008E308u;                          /* 0x08E04E lea.l $8e308(pc), a0 (no capture reaches it yet, not counted) */
    r->d[0] = set_word(r->d[0], 0x0006u);           /* 0x08E052 move.w #$6, d0 */
    push_long(m, r, 0x0008E05Au);                   /* 0x08E056 bsr.w $8abe0 */
    if ((rc = Pb_08ABE0(m, r)) < 0) return rc;

    rc = wait_08E068(m, r, 0x003Fu, 0x0008E064u);   /* 0x08E05A..0x08E060 sf.b d6 ; move.w #$3f, d7 ; bsr.w $8e068 */
    if (rc <= 0) return rc;

    r->pc = 0x0008E064u;                            /* 0x08E064 trap #$5 (no capture reaches it yet, not counted) */
    return 0;

L_08E066:
    /* 0x08E066 rts (no capture reaches it yet, not counted) */
    r->pc = 0x0008E066u;
    return 0;
}
