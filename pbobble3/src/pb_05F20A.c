/* ROM 0x05F20A: load 0x413610/0x413410 into A4/A0, save A0+0x34/0x36 to 0x41F7B8/0x41F7BA, and call ROM data table 0x14E38A. */
#include "pb_auto.h"

/* partial 0x05F218: shared tail at 0x05F224..0x05F234; 0x05F234 jsr $14e38a.l enters ROM data table (F3_EXIT=14E38A F3_INJECT_ABORT=1). */
static int sub_05F224(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    wr16(m, 0x0041F7B8u, rd16(m, a0 + 0x34u));       /* 0x05F224 move.w $34(a0), $41f7b8.l */
    wr16(m, 0x0041F7BAu, rd16(m, a0 + 0x36u));       /* 0x05F22C move.w $36(a0), $41f7ba.l */
    push_long(m, r, 0x0005F23Au);                   /* 0x05F234 jsr $14e38a.l (ROM data table, not code) */
    r->pc = 0x0014E38Au;
    return 0;

    /* 0x05F23A..0x05F24A (no capture reaches it yet, not counted) */
    wr16(m, a0 + 0x36u, rd16(m, 0x0041F7BAu));       /* 0x05F23A move.w $41f7ba.l, $36(a0) */
    wr16(m, a0 + 0x34u, rd16(m, 0x0041F7B8u));       /* 0x05F242 move.w $41f7b8.l, $34(a0) */
    r->a[7] += 4u;                                  /* 0x05F24A rts */
    return 0;
}

int Pb_05F20A(const f3mem_t *m, f3regs_t *r)
{
    r->a[4] = 0x00413610u;                          /* 0x05F20A lea.l $413610.l, a4 */
    r->a[0] = 0x00413410u;                          /* 0x05F210 lea.l $413410.l, a0 */
    return sub_05F224(m, r);                        /* 0x05F216 bra.b $5f224 */
}
