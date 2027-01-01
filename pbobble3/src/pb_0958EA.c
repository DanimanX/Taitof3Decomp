/* ROM 0x0958EA: animate mode select scroll-out over 32 frames (A5-0x3F4 = 0x1F down to 0) with trap #5 yields. */
#include "pb_auto.h"

/* ROM 0x09609A: decrement A5-0x640 and A5-0x638 by 0x8000 each. */
static int sub_09609A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x0640u, rd32(m, a5 - 0x0640u) - 0x00008000u); /* 0x09609A subi.l #$8000, -$640(a5) */
    wr32(m, a5 - 0x0638u, rd32(m, a5 - 0x0638u) - 0x00008000u); /* 0x0960A2 subi.l #$8000, -$638(a5) */
    r->a[7] += 4u;                                  /* 0x0960AA rts */
    return 0;
}

int Pb_0958EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt;
    int rc;

    switch (r->pc) {
    case 0x000958EAu:
        wr16(m, a5 - 0x03F4u, 0x001Fu);             /* 0x0958EA move.w #$1f, -$3f4(a5) */
        r->pc = 0x000958F0u;                        /* 0x0958F0 trap #$5 */
        return 0;

    case 0x000958F2u:
        push_long(m, r, 0x000958F6u);               /* 0x0958F2 bsr.w $9609a */
        if ((rc = sub_09609A(m, r)) < 0) return rc;

        push_long(m, r, 0x000958FAu);               /* 0x0958F6 bsr.w $95ae8 */
        if ((rc = Pb_095AE8(m, r)) < 0) return rc;

        r->d[0] = 0u;                               /* 0x0958FA moveq #$0, d0 */
        push_long(m, r, 0x00095900u);               /* 0x0958FC bsr.w $959ce */
        if ((rc = Pb_0959CE(m, r)) < 0) return rc;

        r->d[0] = set_word(r->d[0], 0x0293u);       /* 0x095900 move.w #$293, d0 */
        r->d[1] = set_word(r->d[1], 0x0090u);       /* 0x095904 move.w #$90, d1 */
        r->d[2] = set_word(r->d[2], 0x00C0u);       /* 0x095908 move.w #$c0, d2 */
        push_long(m, r, 0x00095910u);               /* 0x09590C bsr.w $960ac */
        if ((rc = Pb_0960AC(m, r)) < 0) return rc;

        cnt = (uint16_t)(rd16(m, a5 - 0x03F4u) - 1u); /* 0x095910 subq.w #$1, -$3f4(a5) */
        wr16(m, a5 - 0x03F4u, cnt);
        if ((cnt & 0x8000u) == 0u) {                /* 0x095914 bpl.b $958f0 */
            r->pc = 0x000958F0u;                    /* 0x0958F0 trap #$5 */
            return 0;
        }
        r->pc = 0x00095916u;                        /* 0x095916 rts */
        return 0;

    default:
        return -1;
    }
}
